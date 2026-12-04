#!/bin/bash

# @NOTE: pokeapi must run localy
POKEAPI_URL=http://localhost/api/v2

# Stage from the pokeapi evolution chain (animation::animation_pkmn_evolution_stage_t):
#   baby pokemon (is_baby, e.g. pichu)   -> Baby
#   1st non-baby stage (e.g. pikachu)     -> StageI
#   2nd non-baby stage (e.g. raichu)      -> StageII
#   3rd non-baby stage (e.g. venusaur)    -> StageIII
#   not found                             -> Unknown
# (Mega is a form, not a species: no mega sprites in the sets)
STAGE_ENUMS=(Baby StageI StageII StageIII Mega Gmax Unknown)

# === Usage Check ===
if [[ $# -lt 3 ]]; then
    echo "Usage: $0 <input-dir> <og-input-dir> <output-source> <meta-json>"
    echo "Example: $0 assets/pmd assets/input/pmd src/embedded_assets/pmd_evol_data.c"
    exit 1
fi

# === Arguments ===
INPUT_DIR="$1"
OG_INPUT_DIR="$2"
CPP_SOURCE_GET_EVOL_OUT="$3"
JSON_META="${4}"
START_INDEX="${5:-0}"

LAYOUT="Custom"
SET=""

# === Parse args ===
POSITIONAL_ARGS=()
while [[ $# -gt 0 ]]; do
    case $1 in
        --set) SET="$2"; shift 2 ;;
        --layout) LAYOUT="$2"; shift 2 ;;
        --json) JSON_META="$2"; shift 2 ;;
        -*|--*)
            echo "Unknown option $1"; exit 1 ;;
        *) POSITIONAL_ARGS+=("$1"); shift ;;
    esac
done
set -- "${POSITIONAL_ARGS[@]}"

INPUT_DIR="${POSITIONAL_ARGS[0]}"
OG_INPUT_DIR="${POSITIONAL_ARGS[1]}"
CPP_SOURCE_GET_EVOL_OUT="${POSITIONAL_ARGS[2]}"
JSON_META="${POSITIONAL_ARGS[3]}"
START_INDEX="${POSITIONAL_ARGS[4]:-0}"

# === Dependency check ===
if ! command -v magick &>/dev/null; then
    echo "ImageMagick v7+ (magick command) is required."
    exit 1
fi

#echo $INPUT_DIR
#echo $OG_INPUT_DIR
#echo CPP_SOURCE_GET_EVOL_OUT
#echo $JSON_META
#echo $SET
#echo $LAYOUT
#exit 1

if [[ -z "$INPUT_DIR" || -z "$OG_INPUT_DIR" || -z "$CPP_SOURCE_GET_EVOL_OUT" || -z "$LAYOUT" ]]; then
    echo "Usage: $0 <input-dir> <og-input-dir> <output-header> <output-source>"
    exit 1
fi

# === Derived prefix from directory (after 'assets/') ===
ASSETS_PREFIX=${INPUT_DIR#assets/}
ASSETS_PREFIX_CLEAN=$(echo "$ASSETS_PREFIX" | sed "s/['().:]//g")
ASSETS_PREFIX_CLEAN=$(echo "$ASSETS_PREFIX_CLEAN" | sed "s/.png$//g")
ASSETS_PREFIX_CLEAN=$(echo "$ASSETS_PREFIX_CLEAN" | sed 's/[^a-zA-Z0-9]/_/g')
ASSETS_PREFIX_CLEAN=$(echo "$ASSETS_PREFIX_CLEAN" | sed 's/_\+/_/g')
ASSETS_PREFIX_LOWER=$(echo "$ASSETS_PREFIX_CLEAN" | tr '[:upper:]' '[:lower:]')
ASSETS_PREFIX_UPPER=$(echo "$ASSETS_PREFIX_CLEAN" | tr '[:lower:]' '[:upper:]')

# Clean output files at the start
> "$CPP_SOURCE_GET_EVOL_OUT"

GET_EVOL_DATA_FUNC_NAME="get_${ASSETS_PREFIX_LOWER}_evolution_data"
UNLOAD_GET_EVOL_DATA_FUNC_NAME="unload_evolution_data_${ASSETS_PREFIX_LOWER}"

# === Start animation index counter ===
INDEX=$START_INDEX

# Build Evol Map
declare -A NEXT_INDEX_MAP
for FILE in "$INPUT_DIR"/*.png; do
    BASENAME=$(basename "$FILE")

    NAME_NO_EXT="${BASENAME%.png}"
    NAME_NO_EXT="${NAME_NO_EXT#[0-9]*_}"
    NAME_NO_EXT="${NAME_NO_EXT^}"
    NAME_CLEAN=$(echo "$NAME_NO_EXT" | sed "s/['().:]//g")
    NAME_CLEAN=$(echo "$NAME_CLEAN" | sed 's/[^a-zA-Z0-9]/_/g')
    NAME_CLEAN=$(echo "$NAME_CLEAN" | sed 's/_\+/_/g')
    IDENTIFIER=$(echo "$NAME_CLEAN" | tr '[:upper:]' '[:lower:]')
    MACRO_PREFIX=$(echo "${ASSETS_PREFIX_UPPER}_${IDENTIFIER}" | tr '[:lower:]' '[:upper:]')

    RELATIVE_PATH="../../../$INPUT_DIR/$BASENAME"

    FQID="${ASSETS_PREFIX_LOWER}:${IDENTIFIER}"
    FQNAME="${ASSETS_PREFIX_LOWER}:${NAME_NO_EXT}"

    NAME_NO_EXT_2="${BASENAME%.png}"
    NUMBER="${NAME_NO_EXT_2%%_*}"
    PKMN_NAME="${NAME_NO_EXT_2#*_}"

    NEXT_INDEX_MAP["$PKMN_NAME"]=${MACRO_PREFIX}_ANIM_INDEX

    ((INDEX++))
done

# === Start animation index counter ===
INDEX=$START_INDEX

CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT=""
declare -A STAGE_INDICES

MAX_COLS=0
# === Process all PNGs ===
for FILE in "$INPUT_DIR"/*.png; do
    BASENAME=$(basename "$FILE")

    NAME_NO_EXT="${BASENAME%.png}"
    NAME_NO_EXT="${NAME_NO_EXT#[0-9]*_}"
    NAME_NO_EXT="${NAME_NO_EXT^}"

    NAME_CLEAN=$(echo "$NAME_NO_EXT" | sed "s/['().:]//g")
    NAME_CLEAN=$(echo "$NAME_CLEAN" | sed 's/[^a-zA-Z0-9]/_/g')
    NAME_CLEAN=$(echo "$NAME_CLEAN" | sed 's/_\+/_/g')
    IDENTIFIER=$(echo "$NAME_CLEAN" | tr '[:upper:]' '[:lower:]')
    MACRO_PREFIX=$(echo "${ASSETS_PREFIX_UPPER}_${IDENTIFIER}" | tr '[:lower:]' '[:upper:]')

    KEY="${BASENAME%.png}"

    COLS=$(jq -r --arg k "$KEY" '.[$k].cols // 0' "$JSON_META")
    ROWS=$(jq -r --arg k "$KEY" '.[$k].rows // 0' "$JSON_META")

    idle_frames=$(jq -r --arg k "$KEY" '.[$k].frames_idle // -1' "$JSON_META")
    boring_frames=$(jq -r --arg k "$KEY" '.[$k].frames_boring // -1' "$JSON_META")
    start_writing_frames=$(jq -r --arg k "$KEY" '.[$k].frames_start_writing // -1' "$JSON_META")
    writing_frames=$(jq -r --arg k "$KEY" '.[$k].frames_writing // -1' "$JSON_META")
    end_writing_frames=$(jq -r --arg k "$KEY" '.[$k].frames_end_writing // -1' "$JSON_META")

    happy_frames=$(jq -r --arg k "$KEY" '.[$k].frames_happy // -1' "$JSON_META")
    asleep_frames=$(jq -r --arg k "$KEY" '.[$k].frames_asleep // -1' "$JSON_META")
    sleep_frames=$(jq -r --arg k "$KEY" '.[$k].frames_sleep // -1' "$JSON_META")
    wake_up_frames=$(jq -r --arg k "$KEY" '.[$k].frames_wake_up // -1' "$JSON_META")

    start_working_frames=$(jq -r --arg k "$KEY" '.[$k].frames_start_working // -1' "$JSON_META")
    working_frames=$(jq -r --arg k "$KEY" '.[$k].frames_working // -1' "$JSON_META")
    end_working_frames=$(jq -r --arg k "$KEY" '.[$k].frames_end_working // -1' "$JSON_META")

    start_moving_frames=$(jq -r --arg k "$KEY" '.[$k].frames_start_moving // -1' "$JSON_META")
    moving_frames=$(jq -r --arg k "$KEY" '.[$k].frames_moving // -1' "$JSON_META")
    end_moving_frames=$(jq -r --arg k "$KEY" '.[$k].frames_end_moving // -1' "$JSON_META")

    start_running_frames=$(jq -r --arg k "$KEY" '.[$k].frames_start_running // -1' "$JSON_META")
    running_frames=$(jq -r --arg k "$KEY" '.[$k].frames_running // -1' "$JSON_META")
    end_running_frames=$(jq -r --arg k "$KEY" '.[$k].frames_end_running // -1' "$JSON_META")

    FRAMES_COUNT=$((COLS * ROWS))
    (( COLS > MAX_COLS )) && MAX_COLS=$COLS

    RELATIVE_PATH="../../../$INPUT_DIR/$BASENAME"

    FQID="${ASSETS_PREFIX_LOWER}:${IDENTIFIER}"
    FQNAME="${ASSETS_PREFIX_LOWER}:${NAME_NO_EXT}"

    NAME_NO_EXT_2="${BASENAME%.png}"
    NUMBER="${NAME_NO_EXT_2%%_*}"
    PKMN_NAME="${NAME_NO_EXT_2#*_}"

    num_animation_indices=0
    animation_indices=()
    MAX_ANIMATION_INDICES=15  # Enforce the fixed-array max capacity


    SPECIES_URL="$POKEAPI_URL/pokemon-species/$PKMN_NAME/"
    #echo $SPECIES_URL

    SPECIES_JSON=$(curl -s "$SPECIES_URL")
    if ! echo "$SPECIES_JSON" | jq empty 2>/dev/null; then
        echo "⚠️ Invalid species JSON for $PKMN_NAME" >&2
        continue
    fi
    #sleep $((30 + RANDOM % 15))

    CHAIN_URL=$(echo "$SPECIES_JSON" | jq -r '.evolution_chain.url // empty')
    if [ -z "$CHAIN_URL" ]; then
        echo "⚠️ No evolution chain for $PKMN_NAME" >&2
        continue
    fi
    CHAIN_JSON=$(curl -fsS "$CHAIN_URL")
    STAGE=$(echo "$CHAIN_JSON" | jq -r --arg name "$PKMN_NAME" '
      # depth = number of non-baby stages up to (and including) $n
      def find($n; $d):
        ($d + (if .is_baby then 0 else 1 end)) as $nd
        | if .species.name == $n then { baby: .is_baby, depth: $nd }
          else (.evolves_to[]? | find($n; $nd)) end;

      (first(.chain | find($name; 0)) // null)
      | if . == null then "Unknown"
        elif .baby then "Baby"
        elif .depth == 1 then "StageI"
        elif .depth == 2 then "StageII"
        elif .depth == 3 then "StageIII"
        else "Unknown" end
    ')
    [ -z "$STAGE" ] && STAGE="Unknown"
    [ "$STAGE" == "Unknown" ] && echo "⚠️ No stage found for $PKMN_NAME" >&2
    STAGE_INDICES["$STAGE"]+="${MACRO_PREFIX}_ANIM_INDEX, "

    NEXT_NAMES=$(echo "$CHAIN_JSON" | jq -r --arg name "$PKMN_NAME" '
      def walk($from):
        if .species.name == $from then
          .evolves_to[]? | .species.name
        else
          .evolves_to[]? | walk($from)
        end;

      .chain | walk($name)
    ')
    #sleep $((30 + RANDOM % 15))

    EVOL_DATA=$(echo "$CHAIN_JSON" | jq -c --arg name "$PKMN_NAME" '
      def walk($from):
        if .species.name == $from then
          .evolves_to[]? |
          {
            next: .species.name,
            details: .evolution_details[]
          }
        else
          .evolves_to[]? | walk($from)
        end;

      .chain | walk($name)
    ')
    #sleep $((30 + RANDOM % 15))
    REQ_LEVEL=$(echo "$EVOL_DATA" | jq -s '
      map(
        .details as $d
        | (
            if $d.min_level? != null then $d.min_level
            elif $d.held_item? != null then 32
            elif $d.item? != null then 32
            elif $d.trigger?.name == "trade" then 28
            elif (
              $d.trigger?.name == "friendship"
              or $d.trigger?.name == "affection"
            ) then 8
            else 24
            end
          )
      )
      | if length == 0 then -1 else min end
    ')

    #echo $EVOL_DATA

    while IFS= read -r NEXT_NAME; do
        [ -z "$NEXT_NAME" ] && continue

        # limit size
        if [ "$num_animation_indices" -ge "$MAX_ANIMATION_INDICES" ]; then
            echo "⚠️ Too many evolutions for $PKMN_NAME (truncating $NEXT_NAME)" >&2
            continue
        fi

        # lookup index
        TARGET_INDEX="${NEXT_INDEX_MAP["$NEXT_NAME"]}"

        if [ -n "$TARGET_INDEX" ]; then
            animation_indices+=("$TARGET_INDEX")
            ((num_animation_indices++))
        else
            echo "⚠️ Missing index mapping for evolution '$NEXT_NAME'" >&2
        fi
    done <<< "$NEXT_NAMES"

    ANIMATION_INDICES_STR=$(IFS=,; echo "${animation_indices[*]}")
    ANIMATION_INDICES_STR="${ANIMATION_INDICES_STR//,/ ,}"

    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}        // Name: $NAME_NO_EXT\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}        {\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}            // Stage: ${STAGE}\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}            .conditions = { .next_evolution_time_sec = -1, .min_lvl = ${REQ_LEVEL} },\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}            .stage = animation::animation_pkmn_evolution_stage_t::${STAGE},\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}            .num_animation_indices = ${num_animation_indices},\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}            .animation_indices = {\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}                ${ANIMATION_INDICES_STR}\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}            },\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}        },\n"

    echo "Add $NUMBER $PKMN_NAME ($STAGE) with $num_animation_indices evols; lvl: $REQ_LEVEL"

    ((INDEX++))
done

echo "#include \"embedded_assets/embedded_image.h\"" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "#include \"embedded_assets/${ASSETS_PREFIX_LOWER}/${ASSETS_PREFIX_LOWER}.hpp\"" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "#include \"embedded_assets/${ASSETS_PREFIX_LOWER}/${ASSETS_PREFIX_LOWER}_evol.h\"" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "#include \"graphics/animation_shared_memory.h\"" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "/// @NOTE: Generated evolution data $ASSETS_PREFIX" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "namespace bongocat::assets {" >> "$CPP_SOURCE_GET_EVOL_OUT"
# compact storage with the same field names as animation::animation_evolution_data_t,
# out-of-range values are a narrowing error at compile time
cat >> "$CPP_SOURCE_GET_EVOL_OUT" <<'EOF'
      struct compact_evolution_conditions_t {
          platform::time_sec_t next_evolution_time_sec{-1};  // max. 273600 (see vpets.db)
          int16_t min_lvl{-1};                               // max. MAX_ANIMATION_EVOLUTION_LEVEL
      };
      static_assert(animation::MAX_ANIMATION_EVOLUTION_LEVEL < INT16_MAX);
      struct compact_evolution_data_t {
          compact_evolution_conditions_t conditions;
          animation::animation_pkmn_evolution_stage_t stage{animation::animation_pkmn_evolution_stage_t::Unknown};
          uint8_t num_animation_indices{0};                                       // max. MAX_ANIMATION_EVOLUTION_INDICIES
          animation::animation_evolution_stage_indices_type_t animation_indices[animation::MAX_ANIMATION_EVOLUTION_INDICIES]{};  // max. *_ANIM_COUNT-1
      };
      static_assert(animation::MAX_ANIMATION_EVOLUTION_INDICIES < UINT8_MAX);
      static animation::animation_evolution_data_t expand_evolution_data(const compact_evolution_data_t& data) {
          animation::animation_evolution_data_t ret;
          ret.conditions.next_evolution_time_sec = data.conditions.next_evolution_time_sec;
          ret.conditions.min_lvl = data.conditions.min_lvl;
          ret.current_stage = data.stage;
          assert(data.num_animation_indices <= animation::MAX_ANIMATION_EVOLUTION_INDICIES);
          ret.num_animation_indices = data.num_animation_indices;
          for (size_t i = 0; i < animation::MAX_ANIMATION_EVOLUTION_INDICIES; ++i) {
              ret.animation_indices[i] = data.animation_indices[i];
          }
          return ret;
      }
EOF
echo "    static constexpr compact_evolution_data_t ${ASSETS_PREFIX_LOWER}_evol_data_table[] ASSETS_${ASSETS_PREFIX_UPPER}_EVOL_DATA_SECTION = {" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo -e "${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "    };" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "    static_assert(${ASSETS_PREFIX_UPPER}_ANIM_COUNT < UINT16_MAX, \"anim index does not fit in compact uint16_t\");" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "    animation::animation_evolution_data_t ${GET_EVOL_DATA_FUNC_NAME}(size_t index) {" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "        using namespace assets;" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "        assert(LEN_ARRAY(${ASSETS_PREFIX_LOWER}_evol_data_table) == ${ASSETS_PREFIX_UPPER}_ANIM_COUNT);" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "        assert(index < ${ASSETS_PREFIX_UPPER}_ANIM_COUNT);" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "        auto result = expand_evolution_data(${ASSETS_PREFIX_LOWER}_evol_data_table[index]);" >> "$CPP_SOURCE_GET_EVOL_OUT"
#echo "        platform::details::asset_unload(${ASSETS_PREFIX_LOWER}_evol_data_table, sizeof(animation::animation_evolution_data_t)*${ASSETS_PREFIX_UPPER}_ANIM_COUNT);" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "        return result;" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo '    }' >> "$CPP_SOURCE_GET_EVOL_OUT"
echo >> "$CPP_SOURCE_GET_EVOL_OUT"

# === Per-stage index tables ===
GET_EVOL_STAGE_INDICES_FUNC_NAME="get_${ASSETS_PREFIX_LOWER}_evolution_stage_indices"
CPP_SOURCE_GET_EVOL_STAGE_CASES_OUT=""
for STAGE_ENUM in "${STAGE_ENUMS[@]}"; do
    STAGE_LIST="${STAGE_INDICES[$STAGE_ENUM]}"
    [ -z "$STAGE_LIST" ] && continue
    STAGE_LIST="${STAGE_LIST%, }"
    STAGE_ENUM_LOWER=$(echo "$STAGE_ENUM" | tr '[:upper:]' '[:lower:]')
    STAGE_TABLE_NAME="${ASSETS_PREFIX_LOWER}_evol_stage_${STAGE_ENUM_LOWER}_indices"
    echo "    static constexpr animation::animation_evolution_stage_indices_type_t ${STAGE_TABLE_NAME}[] ASSETS_${ASSETS_PREFIX_UPPER}_EVOL_DATA_SECTION = {" >> "$CPP_SOURCE_GET_EVOL_OUT"
    echo "        ${STAGE_LIST//, /,$'\n'        }" >> "$CPP_SOURCE_GET_EVOL_OUT"
    echo "    };" >> "$CPP_SOURCE_GET_EVOL_OUT"
    CPP_SOURCE_GET_EVOL_STAGE_CASES_OUT="${CPP_SOURCE_GET_EVOL_STAGE_CASES_OUT}            case animation::animation_pkmn_evolution_stage_t::${STAGE_ENUM}:\n"
    CPP_SOURCE_GET_EVOL_STAGE_CASES_OUT="${CPP_SOURCE_GET_EVOL_STAGE_CASES_OUT}                return { ${STAGE_TABLE_NAME}, LEN_ARRAY(${STAGE_TABLE_NAME}) };\n"
done
echo "    animation::animation_evolution_stage_indices_t ${GET_EVOL_STAGE_INDICES_FUNC_NAME}(animation::animation_pkmn_evolution_stage_t stage) {" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "        switch (stage) {" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo -ne "${CPP_SOURCE_GET_EVOL_STAGE_CASES_OUT}" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "            default:" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "                break;" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "        }" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "        return {};" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo '    }' >> "$CPP_SOURCE_GET_EVOL_OUT"
echo '}' >> "$CPP_SOURCE_GET_EVOL_OUT"
echo >> "$CPP_SOURCE_GET_EVOL_OUT"
