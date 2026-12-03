#!/bin/bash

# .level (digimon.db.pretty.json) -> animation::animation_dm_evolution_stage_t
get_stage_enum() {
    case "$1" in
        "Digitama") echo "Egg" ;;
        "Baby I") echo "BabyI" ;;
        "Baby II") echo "BabyII" ;;
        "Child") echo "Child" ;;
        "Adult") echo "Adult" ;;
        "Perfect") echo "Perfect" ;;
        "Ultimate") echo "Ultimate" ;;
        "Super Ultimate") echo "SuperUltimate" ;;
        *) echo "Unknown" ;;
    esac
}
STAGE_ENUMS=(Egg BabyI BabyII Child Adult Perfect Ultimate SuperUltimate Unknown)

get_stage_rank() {
    case "$1" in
        "Digitama") echo 0 ;;
        "Baby I") echo 1 ;;
        "Baby II") echo 2 ;;
        "Child") echo 3 ;;
        "Adult") echo 4 ;;
        "Perfect") echo 5 ;;
        "Ultimate") echo 6 ;;
        "Super Ultimate") echo 7 ;;
        *) echo -1 ;;
    esac
}

# === Usage Check ===
if [[ $# -lt 3 ]]; then
    echo "Usage: $0 <input-dir> <og-input-dir> <output-source>"
    echo "Example: $0 assets/dm assets/input/dm src/embedded_assets/dm/dm_get_evolution_data.cpp"
    exit 1
fi

# === Arguments ===
INPUT_DIR="$1"
OG_INPUT_DIR="$2"
CPP_SOURCE_GET_EVOL_OUT="$3"
START_INDEX="$4"

FRAME_SIZE=""
COLS=""
ROWS=""
LAYOUT="Dm"
SET=""

# === Parse args ===
POSITIONAL_ARGS=()
while [[ $# -gt 0 ]]; do
    case $1 in
        --frame-size) FRAME_SIZE="$2"; shift 2 ;;
        --cols) COLS="$2"; shift 2 ;;
        --rows) ROWS="$2"; shift 2 ;;
        --set) SET="$2"; shift 2 ;;
        --layout) LAYOUT="$2"; shift 2 ;;
        -*|--*)
            echo "Unknown option $1"; exit 1 ;;
        *) POSITIONAL_ARGS+=("$1"); shift ;;
    esac
done
set -- "${POSITIONAL_ARGS[@]}"

INPUT_DIR="${POSITIONAL_ARGS[0]}"
OG_INPUT_DIR="${POSITIONAL_ARGS[1]}"
CPP_SOURCE_GET_EVOL_OUT="${POSITIONAL_ARGS[2]}"
START_INDEX="${POSITIONAL_ARGS[3]:-0}"

# === Dependency check ===
if ! command -v magick &>/dev/null; then
    echo "ImageMagick v7+ (magick command) is required."
    exit 1
fi

#echo $INPUT_DIR
#echo $OG_INPUT_DIR
#echo $CPP_SOURCE_GET_EVOL_OUT
#exit 1

if [[ -z "$INPUT_DIR" || -z "$OG_INPUT_DIR" || -z "$CPP_SOURCE_GET_EVOL_OUT" ]]; then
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

CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT=""
declare -A STAGE_INDICES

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

    DIGIMON_NAME=$NAME_NO_EXT
    NEXT_INDEX_MAP["$DIGIMON_NAME"]=${MACRO_PREFIX}_ANIM_INDEX

    ((INDEX++))
done

# === Start animation index counter ===
INDEX=$START_INDEX

# === Process all PNGs ===
for FILE in "$INPUT_DIR"/*.png; do
    BASENAME=$(basename "$FILE")

    # Handle optional frame size or COLS/ROWS
    if [[ -n "$FRAME_SIZE" ]]; then
        OG_FILE="$OG_INPUT_DIR/$BASENAME"
        if [ -f "$OG_FILE" ]; then
          SHEET_WIDTH=$(magick identify -format "%w" "$OG_FILE")
          SHEET_HEIGHT=$(magick identify -format "%h" "$OG_FILE")

          # Compute cols/rows based on fixed frame size
          if [[ -n "$FRAME_SIZE" ]]; then
              COLS=$(( SHEET_WIDTH / FRAME_SIZE ))
              ROWS=$(( SHEET_HEIGHT / FRAME_SIZE ))
          else
              # fallback if frame size not specified
              COLS=1
              ROWS=$(( SHEET_HEIGHT / SHEET_WIDTH ))
          fi

          # Frames count is always original width*height / (frame_size^2)
          FRAMES_COUNT=$(( (SHEET_WIDTH / FRAME_SIZE) * (SHEET_HEIGHT / FRAME_SIZE) ))
        else
            COLS=0
            ROWS=0
            echo "$OG_FILE not found"
            continue
        fi
    else
      FRAMES_COUNT=$((COLS * ROWS))
    fi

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

    DIGIMON_NAME=$NAME_NO_EXT
    STAGE=$(jq -r --arg name "$DIGIMON_NAME" --arg id "$NAME_CLEAN" '
      (
        first(
          .digimons[] |
          select(
            .id == $id or
            .name == $name or
            ((.altNames // []) | index($name))
          )
        ) // {}
      ) | .level
    ' assets/digimon.db.pretty.json)

    STAGE_ENUM=$(get_stage_enum "$STAGE")
    STAGE_INDICES["$STAGE_ENUM"]+="${MACRO_PREFIX}_ANIM_INDEX, "

    EVO_TIME=-1
    if [ -z "$STAGE" ] || [ "$STAGE" == "null" ]; then
        echo "⚠️  WARNING: Digimon '$DIGIMON_NAME' was not found in the database!" >&2
    else
        EVO_TIME=$(jq -r --arg prefix "$ASSETS_PREFIX_CLEAN" --arg stage "$STAGE" '
          ._next_evolution_time_secs[$prefix][$stage]
        ' assets/digimon-vpets.db.json)

        if [ -z "$EVO_TIME" ] || [ "$EVO_TIME" == "null" ]; then
            echo "⚠️  WARNING: No evolution time found for Prefix: '$PREFIX' at Stage: '$STAGE'" >&2
            EVO_TIME=-1
        fi
    fi

    num_animation_indices=0
    animation_indices=()
    MAX_ANIMATION_INDICES=15  # Enforce the fixed-array max capacity

    canon_name=$(jq -r --arg name "$DIGIMON_NAME" --arg id "$NAME_CLEAN" '
      (
        first(
          .digimons[] |
          select(
            .id == $id or
            .name == $name or
            ((.altNames // []) | index($name))
          )
        ) // {}
      ) | .name
    ' assets/digimon.db.pretty.json)

    CANON_NEXT_NAMES=$(
      jq -r --arg name "$DIGIMON_NAME" --arg id "$NAME_CLEAN" '
        (
          first(
            .digimons[]
            | select(
                .id == $id or
                .name == $name or
                ((.altNames // []) | index($name))
              )
          ) // {}
        )
        | (.evolvesTo // [])
        | .[]
        | select(.canon == true)
        | .name
      ' assets/digimon.db.pretty.json
    )
    if [ -n "$CANON_NEXT_NAMES" ] && [ "$CANON_NEXT_NAMES" != "null" ]; then
      while IFS= read -r NEXT_NAME; do
          # Ensure the name is not empty
          [ -z "$NEXT_NAME" ] && continue

          # Check if we have already reached the maximum allowed elements
          if [ "$num_animation_indices" -ge "$MAX_ANIMATION_INDICES" ]; then
              #echo "⚠️  WARNING: Digimon '$DIGIMON_NAME' has more than $MAX_ANIMATION_INDICES evolutions! Truncating excess target: '$NEXT_NAME'" >&2
              continue # Skip adding further items but continue loop if you want to log all truncated targets
          fi

          # Look up the index from your previously built map
          TARGET_INDEX="${NEXT_INDEX_MAP["$NEXT_NAME"]}"

          if [ -n "$TARGET_INDEX" ]; then
              NEXT_STAGE=$(jq -r --arg name "$NEXT_NAME" '
                first(
                   .digimons[] |
                   select(.name == $name or (.altNames? and any(.altNames[]; . == $name)))
                ) | .level
              ' assets/digimon.db.pretty.json)

              if [ -z "$NEXT_STAGE" ] || [ "$NEXT_STAGE" == "null" ]; then
                  echo "⚠️  WARNING: Digimon '$NEXT_NAME' was not found in the database!" >&2
              else
                  if [[ "$JOGRESS" != "true" &&
                        "$MAX_STAGE" != "true" &&
                        "$STAGE" == "$NEXT_STAGE" &&
                        "$STAGE" == "Ultimate" &&
                        "$NEXT_STAGE" == "Ultimate" ]]; then
                    NEXT_EVO_TIME=$(jq -r --arg prefix "$ASSETS_PREFIX_CLEAN" --arg stage "Jogress" '
                      ._next_evolution_time_secs[$prefix][$stage]
                    ' assets/digimon-vpets.db.json)

                    if [ -z "$EVO_TIME" ] || [ "$EVO_TIME" == "null" ]; then
                        #echo "⚠️  WARNING: No evolution time found for Prefix: '$PREFIX' at Stage: 'Jogress'" >&2
                        NEXT_EVO_TIME=-1
                    else
                      EVO_TIME=$NEXT_EVO_TIME
                    fi
                  fi
              fi

              current_rank=$(get_stage_rank "$STAGE")
              next_rank=$(get_stage_rank "$NEXT_STAGE")

              if [[ "$JOGRESS" == "true" || "$MAX_STAGE" == "true" ]] ||
                 (( next_rank == current_rank + 1 )); then
                  animation_indices+=("$TARGET_INDEX")
                  ((num_animation_indices++))
              fi
          fi
      done <<< "$CANON_NEXT_NAMES"
    else
      echo "⚠️  WARNING: No Canon Next evolution found for $DIGIMON_NAME" >&2
    fi

    # Fallback from device
    if (( ${#animation_indices[@]} == 0 )); then
      # dmc
      DMC_NEXT_NAMES=$(jq -r --arg name "$DIGIMON_NAME" --arg id "$IDENTIFIER" --arg prefix "dmc" '
          first(
             .[$prefix][] |
             select(.id == $id or .name == $name or (.altNames? and any(.altNames[]; . == $name)))
          ) | .next[]?
        ' assets/digimon-vpets.db.json)
      if [ -n "$DMC_NEXT_NAMES" ] && [ "$DMC_NEXT_NAMES" != "null" ]; then
        while IFS= read -r NEXT_NAME; do
            # Ensure the name is not empty
            [ -z "$NEXT_NAME" ] && continue

            # Check if we have already reached the maximum allowed elements
            if [ "$num_animation_indices" -ge "$MAX_ANIMATION_INDICES" ]; then
                echo "⚠️  WARNING: Digimon '$DIGIMON_NAME' has more than $MAX_ANIMATION_INDICES evolutions! Truncating excess target: '$NEXT_NAME'" >&2
                continue # Skip adding further items but continue loop if you want to log all truncated targets
            fi

            # Look up the index from your previously built map
            TARGET_INDEX="${NEXT_INDEX_MAP["$NEXT_NAME"]}"

            if [ -n "$TARGET_INDEX" ]; then
                NEXT_STAGE=$(jq -r --arg name "$NEXT_NAME" '
                  first(
                     .digimons[] |
                     select(.name == $name or (.altNames? and any(.altNames[]; . == $name)))
                  ) | .level
                ' assets/digimon.db.pretty.json)

                if [ -z "$NEXT_STAGE" ] || [ "$NEXT_STAGE" == "null" ]; then
                    echo "⚠️  WARNING: Digimon '$NEXT_NAME' was not found in the database!" >&2
                else
                    if [[ "$JOGRESS" != "true" &&
                          "$MAX_STAGE" != "true" &&
                          "$STAGE" == "$NEXT_STAGE" &&
                          "$STAGE" == "Ultimate" &&
                          "$NEXT_STAGE" == "Ultimate" ]]; then
                      NEXT_EVO_TIME=$(jq -r --arg prefix "$ASSETS_PREFIX_CLEAN" --arg stage "Jogress" '
                        ._next_evolution_time_secs[$prefix][$stage]
                      ' assets/digimon-vpets.db.json)

                      if [ -z "$EVO_TIME" ] || [ "$EVO_TIME" == "null" ]; then
                          #echo "⚠️  WARNING: No evolution time found for Prefix: '$PREFIX' at Stage: 'Jogress'" >&2
                          NEXT_EVO_TIME=-1
                      else
                        EVO_TIME=$NEXT_EVO_TIME
                      fi
                    fi
                fi

                animation_indices+=("$TARGET_INDEX")
                ((num_animation_indices++))
            fi
        done <<< "$DMC_NEXT_NAMES"
      fi
    fi

    is_x_anti_body=false
    if [[ "$canon_name" == *"(X-Antibody)"* ]]; then
        is_x_anti_body=true
    fi
    # Fallback from device
    if (( ${#animation_indices[@]} == 0 || "$is_x_anti_body" == "true" )); then
      # dmx
      DMX_NEXT_NAMES=$(jq -r --arg name "$DIGIMON_NAME" --arg id "$IDENTIFIER" --arg prefix "dmx" '
          first(
             .[$prefix][] |
             select(.id == $id or .name == $name or (.altNames? and any(.altNames[]; . == $name)))
          ) | .next[]?
        ' assets/digimon-vpets.db.json)
      if [ -n "$DMX_NEXT_NAMES" ] && [ "$DMX_NEXT_NAMES" != "null" ]; then
        while IFS= read -r NEXT_NAME; do
            # Ensure the name is not empty
            [ -z "$NEXT_NAME" ] && continue

            # Check if we have already reached the maximum allowed elements
            if [ "$num_animation_indices" -ge "$MAX_ANIMATION_INDICES" ]; then
                echo "⚠️  WARNING: Digimon '$DIGIMON_NAME' has more than $MAX_ANIMATION_INDICES evolutions! Truncating excess target: '$NEXT_NAME'" >&2
                continue # Skip adding further items but continue loop if you want to log all truncated targets
            fi

            # Look up the index from your previously built map
            TARGET_INDEX="${NEXT_INDEX_MAP["$NEXT_NAME"]}"

            if [ -n "$TARGET_INDEX" ]; then
                NEXT_STAGE=$(jq -r --arg name "$NEXT_NAME" '
                  first(
                     .digimons[] |
                     select(.name == $name or (.altNames? and any(.altNames[]; . == $name)))
                  ) | .level
                ' assets/digimon.db.pretty.json)

                if [ -z "$NEXT_STAGE" ] || [ "$NEXT_STAGE" == "null" ]; then
                    echo "⚠️  WARNING: Digimon '$NEXT_NAME' was not found in the database!" >&2
                else
                    if [[ "$JOGRESS" != "true" &&
                          "$MAX_STAGE" != "true" &&
                          "$STAGE" == "$NEXT_STAGE" &&
                          "$STAGE" == "Ultimate" &&
                          "$NEXT_STAGE" == "Ultimate" ]]; then
                      NEXT_EVO_TIME=$(jq -r --arg prefix "$ASSETS_PREFIX_CLEAN" --arg stage "Jogress" '
                        ._next_evolution_time_secs[$prefix][$stage]
                      ' assets/digimon-vpets.db.json)

                      if [ -z "$EVO_TIME" ] || [ "$EVO_TIME" == "null" ]; then
                          #echo "⚠️  WARNING: No evolution time found for Prefix: '$PREFIX' at Stage: 'Jogress'" >&2
                          NEXT_EVO_TIME=-1
                      else
                        EVO_TIME=$NEXT_EVO_TIME
                      fi
                    fi
                fi

                animation_indices+=("$TARGET_INDEX")
                ((num_animation_indices++))
            fi
        done <<< "$DMX_NEXT_NAMES"
      fi
    fi

    # Fallback
    if (( ${#animation_indices[@]} == 0 )); then
      NEXT_NAMES=$(
        jq -r --arg name "$DIGIMON_NAME" --arg id "$NAME_CLEAN" '
          (
            first(
              .digimons[]
              | select(
                  .id == $id or
                  .name == $name or
                  ((.altNames // []) | index($name))
                )
            ) // {}
          )
          | (.evolvesTo // [])
          | .[]
          | .name
        ' assets/digimon.db.pretty.json
      )
      if [ -n "$NEXT_NAMES" ] && [ "$NEXT_NAMES" != "null" ]; then
        while IFS= read -r NEXT_NAME; do
            # Ensure the name is not empty
            [ -z "$NEXT_NAME" ] && continue

            # Check if we have already reached the maximum allowed elements
            if [ "$num_animation_indices" -ge "$MAX_ANIMATION_INDICES" ]; then
                #echo "⚠️  WARNING: Digimon '$DIGIMON_NAME' has more than $MAX_ANIMATION_INDICES evolutions! Truncating excess target: '$NEXT_NAME'" >&2
                continue # Skip adding further items but continue loop if you want to log all truncated targets
            fi

            # Look up the index from your previously built map
            TARGET_INDEX="${NEXT_INDEX_MAP["$NEXT_NAME"]}"

            if [ -n "$TARGET_INDEX" ]; then
                NEXT_STAGE=$(jq -r --arg name "$NEXT_NAME" '
                  first(
                     .digimons[] |
                     select(.name == $name or (.altNames? and any(.altNames[]; . == $name)))
                  ) | .level
                ' assets/digimon.db.pretty.json)

                if [ -z "$NEXT_STAGE" ] || [ "$NEXT_STAGE" == "null" ]; then
                    echo "⚠️  WARNING: Digimon '$NEXT_NAME' was not found in the database!" >&2
                else
                    if [[ "$JOGRESS" != "true" &&
                          "$MAX_STAGE" != "true" &&
                          "$STAGE" == "$NEXT_STAGE" &&
                          "$STAGE" == "Ultimate" &&
                          "$NEXT_STAGE" == "Ultimate" ]]; then
                      NEXT_EVO_TIME=$(jq -r --arg prefix "$ASSETS_PREFIX_CLEAN" --arg stage "Jogress" '
                        ._next_evolution_time_secs[$prefix][$stage]
                      ' assets/digimon-vpets.db.json)

                      if [ -z "$EVO_TIME" ] || [ "$EVO_TIME" == "null" ]; then
                          #echo "⚠️  WARNING: No evolution time found for Prefix: '$PREFIX' at Stage: 'Jogress'" >&2
                          NEXT_EVO_TIME=-1
                      else
                        EVO_TIME=$NEXT_EVO_TIME
                      fi
                    fi
                fi

                current_rank=$(get_stage_rank "$STAGE")
                next_rank=$(get_stage_rank "$NEXT_STAGE")

                if [[ "$JOGRESS" == "true" || "$MAX_STAGE" == "true" ]] ||
                   (( next_rank == current_rank + 1 )); then
                    animation_indices+=("$TARGET_INDEX")
                    ((num_animation_indices++))
                fi
            fi
        done <<< "$NEXT_NAMES"
      fi
    fi

    ANIMATION_INDICES_STR=$(IFS=,; echo "${animation_indices[*]}")
    ANIMATION_INDICES_STR="${ANIMATION_INDICES_STR//,/ ,}"

    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}        // Name: $NAME_NO_EXT\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}        {\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}            // Stage: ${STAGE}\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}            .conditions = { .next_evolution_time_sec = ${EVO_TIME} },\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}            .stage = animation::animation_dm_evolution_stage_t::${STAGE_ENUM},\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}            .num_animation_indices = ${num_animation_indices},\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}            .animation_indices = {\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}                ${ANIMATION_INDICES_STR}\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}            },\n"
    CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT="${CPP_SOURCE_GET_EVOL_DATA_TABLE_OUT}        },\n"

    echo "Add $IDENTIFIER with $num_animation_indices evols"

    ((INDEX++))
done

echo "$INDEX done"

echo "#include \"embedded_assets/embedded_image.h\"" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "#include \"embedded_assets/${ASSETS_PREFIX_LOWER}/${ASSETS_PREFIX_LOWER}.hpp\"" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "#include \"embedded_assets/${ASSETS_PREFIX_LOWER}/${ASSETS_PREFIX_LOWER}_evol.h\"" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "#include \"graphics/animation_shared_memory.h\"" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "/// @NOTE: Generated evolution data $ASSETS_PREFIX" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "namespace bongocat::assets {" >> "$CPP_SOURCE_GET_EVOL_OUT"
cat >> "$CPP_SOURCE_GET_EVOL_OUT" <<'EOF'
      struct compact_evolution_conditions_t {
          platform::time_sec_t next_evolution_time_sec{-1};  // max. 273600 (see vpets.db)
          int16_t min_lvl{-1};                               // max. MAX_ANIMATION_EVOLUTION_LEVEL
      };
      static_assert(animation::MAX_ANIMATION_EVOLUTION_LEVEL < INT16_MAX);
      struct compact_evolution_data_t {
          compact_evolution_conditions_t conditions;
          animation::animation_dm_evolution_stage_t stage{animation::animation_dm_evolution_stage_t::Unknown};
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
    CPP_SOURCE_GET_EVOL_STAGE_CASES_OUT="${CPP_SOURCE_GET_EVOL_STAGE_CASES_OUT}            case animation::animation_dm_evolution_stage_t::${STAGE_ENUM}:\n"
    CPP_SOURCE_GET_EVOL_STAGE_CASES_OUT="${CPP_SOURCE_GET_EVOL_STAGE_CASES_OUT}                return { ${STAGE_TABLE_NAME}, LEN_ARRAY(${STAGE_TABLE_NAME}) };\n"
done
echo "    animation::animation_evolution_stage_indices_t ${GET_EVOL_STAGE_INDICES_FUNC_NAME}(animation::animation_dm_evolution_stage_t stage) {" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "        switch (stage) {" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo -ne "${CPP_SOURCE_GET_EVOL_STAGE_CASES_OUT}" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "            default:" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "                break;" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "        }" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo "        return {};" >> "$CPP_SOURCE_GET_EVOL_OUT"
echo '    }' >> "$CPP_SOURCE_GET_EVOL_OUT"
echo '}' >> "$CPP_SOURCE_GET_EVOL_OUT"
echo >> "$CPP_SOURCE_GET_EVOL_OUT"