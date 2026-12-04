#include "embedded_assets/embedded_image.h"
#include "embedded_assets/pen/pen.hpp"
#include "embedded_assets/pen/pen_evol.h"
#include "graphics/animation_shared_memory.h"

/// @NOTE: Generated evolution data pen

namespace bongocat::assets {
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
    static constexpr compact_evolution_data_t pen_evol_data_table[] ASSETS_PEN_EVOL_DATA_SECTION = {
        // Name: Aero V-dramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_HOUOUMON_ANIM_INDEX
            },
        },
        // Name: Agumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_GREYMON_ANIM_INDEX ,PEN_LEOMON_ANIM_INDEX ,PEN_GARURUMON_ANIM_INDEX ,PEN_ANGEMON_ANIM_INDEX
            },
        },
        // Name: Andromon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Angemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_WERE_GARURUMON_ANIM_INDEX ,PEN_METAL_MAMEMON_ANIM_INDEX ,PEN_ASURAMON_ANIM_INDEX ,PEN_ANGEWOMON_ANIM_INDEX
            },
        },
        // Name: Angewomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_OMEGAMON_ANIM_INDEX
            },
        },
        // Name: Anomalocarimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_METAL_SEADRAMON_ANIM_INDEX
            },
        },
        // Name: Asuramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_WAR_GREYMON_ANIM_INDEX
            },
        },
        // Name: Atlur Kabuterimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN_HERAKLE_KABUTERIMON_ANIM_INDEX ,PEN_HOLYDRAMON_ANIM_INDEX
            },
        },
        // Name: Bakemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_VAMDEMON_ANIM_INDEX ,PEN_FANTOMON_ANIM_INDEX ,PEN_PUMPMON_ANIM_INDEX
            },
        },
        // Name: Bakumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN_PICO_DEVIMON_ANIM_INDEX ,PEN_HANUMON_ANIM_INDEX ,PEN_GARURUMON_ANIM_INDEX ,PEN_MERAMON_ANIM_INDEX ,PEN_WIZARMON_ANIM_INDEX
            },
        },
        // Name: Big Mamemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_METAL_GARURUMON_ANIM_INDEX
            },
        },
        // Name: Birdramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_AERO_V_DRAMON_ANIM_INDEX ,PEN_GARUDAMON_ANIM_INDEX ,PEN_DELUMON_ANIM_INDEX
            },
        },
        // Name: Blossomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_GRIFFOMON_ANIM_INDEX
            },
        },
        // Name: Boltmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Bubbmon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 3600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_MOCHIMON_ANIM_INDEX
            },
        },
        // Name: Candmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_MERAMON_ANIM_INDEX ,PEN_WIZARMON_ANIM_INDEX ,PEN_DEVIMON_ANIM_INDEX ,PEN_BAKEMON_ANIM_INDEX
            },
        },
        // Name: Caprimon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 21600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_TOY_AGUMON_ANIM_INDEX ,PEN_KOKUWAMON_ANIM_INDEX ,PEN_HAGURUMON_ANIM_INDEX
            },
        },
        // Name: Choromon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 3600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_CAPRIMON_ANIM_INDEX
            },
        },
        // Name: Clockmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN_KNIGHTMON_ANIM_INDEX ,PEN_BIG_MAMEMON_ANIM_INDEX ,PEN_ANDROMON_ANIM_INDEX ,PEN_CYBERDRAMON_ANIM_INDEX ,PEN_WARU_MONZAEMON_ANIM_INDEX
            },
        },
        // Name: Coelamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_MEGA_SEADRAMON_ANIM_INDEX ,PEN_ANOMALOCARIMON_ANIM_INDEX ,PEN_WHAMON_ANIM_INDEX ,PEN_DAGOMON_ANIM_INDEX
            },
        },
        // Name: Cyberdramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Dagomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_PUKUMON_ANIM_INDEX
            },
        },
        // Name: Death Meramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_BOLTMON_ANIM_INDEX
            },
        },
        // Name: Delumon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_HOUOUMON_ANIM_INDEX ,PEN_GRIFFOMON_ANIM_INDEX ,PEN_ROSEMON_ANIM_INDEX
            },
        },
        // Name: Devimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_VAMDEMON_ANIM_INDEX ,PEN_LADY_DEVIMON_ANIM_INDEX ,PEN_FANTOMON_ANIM_INDEX ,PEN_PUMPMON_ANIM_INDEX
            },
        },
        // Name: Dokugumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_WERE_GARURUMON_ANIM_INDEX ,PEN_DEATH_MERAMON_ANIM_INDEX ,PEN_VAMDEMON_ANIM_INDEX
            },
        },
        // Name: Ebidramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_MEGA_SEADRAMON_ANIM_INDEX ,PEN_HANGYOMON_ANIM_INDEX ,PEN_WHAMON_ANIM_INDEX ,PEN_DAGOMON_ANIM_INDEX
            },
        },
        // Name: Fantomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_PIEMON_ANIM_INDEX
            },
        },
        // Name: Floramon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_TOGEMON_ANIM_INDEX ,PEN_KIWIMON_ANIM_INDEX ,PEN_WOODMON_ANIM_INDEX ,PEN_RED_VEGIMON_ANIM_INDEX
            },
        },
        // Name: Gabumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_LEOMON_ANIM_INDEX ,PEN_GARURUMON_ANIM_INDEX ,PEN_IGAMON_ANIM_INDEX ,PEN_TAILMON_ANIM_INDEX
            },
        },
        // Name: Ganimon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN_RUKAMON_ANIM_INDEX ,PEN_SEADRAMON_ANIM_INDEX ,PEN_COELAMON_ANIM_INDEX ,PEN_EBIDRAMON_ANIM_INDEX ,PEN_GESOMON_ANIM_INDEX
            },
        },
        // Name: Garudamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Garurumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_MAMMON_ANIM_INDEX ,PEN_WERE_GARURUMON_ANIM_INDEX ,PEN_PUMPMON_ANIM_INDEX
            },
        },
        // Name: Gekomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_OKUWAMON_ANIM_INDEX ,PEN_TONOSAMA_GEKOMON_ANIM_INDEX ,PEN_PICCOLOMON_ANIM_INDEX
            },
        },
        // Name: Gerbemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_PINOCHIMON_ANIM_INDEX
            },
        },
        // Name: Gesomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_MARIN_DEVIMON_ANIM_INDEX ,PEN_DAGOMON_ANIM_INDEX ,PEN_ANOMALOCARIMON_ANIM_INDEX ,PEN_HANGYOMON_ANIM_INDEX
            },
        },
        // Name: Gomamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN_IKKAKUMON_ANIM_INDEX ,PEN_RUKAMON_ANIM_INDEX ,PEN_COELAMON_ANIM_INDEX ,PEN_EBIDRAMON_ANIM_INDEX ,PEN_OCTMON_ANIM_INDEX
            },
        },
        // Name: Gottsumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN_TORTAMON_ANIM_INDEX ,PEN_TAILMON_ANIM_INDEX ,PEN_MONOCHROMON_ANIM_INDEX ,PEN_STARMON_ANIM_INDEX ,PEN_GEKOMON_ANIM_INDEX
            },
        },
        // Name: Greymon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 6,
            .animation_indices = {
                PEN_METAL_GREYMON_ANIM_INDEX ,PEN_ANDROMON_ANIM_INDEX ,PEN_CYBERDRAMON_ANIM_INDEX ,PEN_BIG_MAMEMON_ANIM_INDEX ,PEN_ASURAMON_ANIM_INDEX ,PEN_METAL_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Griffomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Guardromon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_MEGADRAMON_ANIM_INDEX ,PEN_WARU_MONZAEMON_ANIM_INDEX ,PEN_BIG_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Hagurumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN_GREYMON_ANIM_INDEX ,PEN_TANKMON_ANIM_INDEX ,PEN_THUNDERBALLMON_ANIM_INDEX ,PEN_GUARDROMON_ANIM_INDEX ,PEN_MECHANORIMON_ANIM_INDEX
            },
        },
        // Name: Hangyomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Hanumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_MAMMON_ANIM_INDEX
            },
        },
        // Name: Herakle Kabuterimon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Holy Angemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_OMEGAMON_ANIM_INDEX
            },
        },
        // Name: Holydramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Hououmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Igamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_METAL_GREYMON_ANIM_INDEX ,PEN_ASURAMON_ANIM_INDEX ,PEN_WERE_GARURUMON_ANIM_INDEX ,PEN_METAL_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Ikkakumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_ZUDOMON_ANIM_INDEX ,PEN_WHAMON_ANIM_INDEX ,PEN_ANOMALOCARIMON_ANIM_INDEX ,PEN_HANGYOMON_ANIM_INDEX
            },
        },
        // Name: Jyagamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Jyureimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_PINOCHIMON_ANIM_INDEX
            },
        },
        // Name: Kabuterimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_ATLUR_KABUTERIMON_ANIM_INDEX ,PEN_JYAGAMON_ANIM_INDEX ,PEN_ANGEWOMON_ANIM_INDEX ,PEN_PICCOLOMON_ANIM_INDEX
            },
        },
        // Name: Kiwimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN_BLOSSOMON_ANIM_INDEX ,PEN_LILIMON_ANIM_INDEX ,PEN_DELUMON_ANIM_INDEX ,PEN_GARUDAMON_ANIM_INDEX ,PEN_GERBEMON_ANIM_INDEX
            },
        },
        // Name: Knightmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Kokuwamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN_REVOLMON_ANIM_INDEX ,PEN_TANKMON_ANIM_INDEX ,PEN_THUNDERBALLMON_ANIM_INDEX ,PEN_CLOCKMON_ANIM_INDEX ,PEN_GUARDROMON_ANIM_INDEX
            },
        },
        // Name: Kuwagamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_OKUWAMON_ANIM_INDEX ,PEN_TONOSAMA_GEKOMON_ANIM_INDEX ,PEN_PICCOLOMON_ANIM_INDEX
            },
        },
        // Name: Lady Devimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Leomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_METAL_GREYMON_ANIM_INDEX ,PEN_ASURAMON_ANIM_INDEX ,PEN_METAL_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Lilimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN_ROSEMON_ANIM_INDEX ,PEN_GRIFFOMON_ANIM_INDEX
            },
        },
        // Name: Mammon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_SKULL_MAMMON_ANIM_INDEX
            },
        },
        // Name: Marin Angemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Marin Devimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_PUKUMON_ANIM_INDEX
            },
        },
        // Name: Mechanorimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_MEGADRAMON_ANIM_INDEX ,PEN_WARU_MONZAEMON_ANIM_INDEX ,PEN_BIG_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Megadramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN_MUGENDRAMON_ANIM_INDEX ,PEN_VENOM_VAMDEMON_ANIM_INDEX
            },
        },
        // Name: Mega Seadramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_METAL_SEADRAMON_ANIM_INDEX ,PEN_PLESIOMON_ANIM_INDEX ,PEN_MARIN_ANGEMON_ANIM_INDEX
            },
        },
        // Name: Meramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_DEATH_MERAMON_ANIM_INDEX ,PEN_PUMPMON_ANIM_INDEX ,PEN_WERE_GARURUMON_ANIM_INDEX ,PEN_FANTOMON_ANIM_INDEX
            },
        },
        // Name: Metal Etemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Metal Garurumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Metal Greymon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_WAR_GREYMON_ANIM_INDEX
            },
        },
        // Name: Metal Mamemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_METAL_GARURUMON_ANIM_INDEX
            },
        },
        // Name: Metal Seadramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mochimon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 21600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_TENTOMON_ANIM_INDEX ,PEN_GOTTSUMON_ANIM_INDEX ,PEN_OTAMAMON_ANIM_INDEX
            },
        },
        // Name: Mokumon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 3600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_PETI_MERAMON_ANIM_INDEX
            },
        },
        // Name: Monochromon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN_TRICERAMON_ANIM_INDEX ,PEN_PICCOLOMON_ANIM_INDEX ,PEN_JYAGAMON_ANIM_INDEX ,PEN_ANGEWOMON_ANIM_INDEX ,PEN_TONOSAMA_GEKOMON_ANIM_INDEX
            },
        },
        // Name: Mugendramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mushmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_V_DRAMON_ANIM_INDEX ,PEN_BIRDRAMON_ANIM_INDEX ,PEN_WOODMON_ANIM_INDEX ,PEN_RED_VEGIMON_ANIM_INDEX
            },
        },
        // Name: Nyaromon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 21600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_AGUMON_ANIM_INDEX ,PEN_GABUMON_ANIM_INDEX ,PEN_PLOTMON_ANIM_INDEX
            },
        },
        // Name: Nyokimon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 3600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_PYOCOMON_ANIM_INDEX
            },
        },
        // Name: Octmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_MARIN_DEVIMON_ANIM_INDEX ,PEN_DAGOMON_ANIM_INDEX ,PEN_ANOMALOCARIMON_ANIM_INDEX ,PEN_HANGYOMON_ANIM_INDEX
            },
        },
        // Name: Okuwamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_HERAKLE_KABUTERIMON_ANIM_INDEX ,PEN_HOLYDRAMON_ANIM_INDEX ,PEN_METAL_ETEMON_ANIM_INDEX
            },
        },
        // Name: Omegamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Otamamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN_TORTAMON_ANIM_INDEX ,PEN_TAILMON_ANIM_INDEX ,PEN_STARMON_ANIM_INDEX ,PEN_KUWAGAMON_ANIM_INDEX ,PEN_GEKOMON_ANIM_INDEX
            },
        },
        // Name: Palmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Peti Meramon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 21600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_BAKUMON_ANIM_INDEX ,PEN_CANDMON_ANIM_INDEX ,PEN_PICO_DEVIMON_ANIM_INDEX
            },
        },
        // Name: Piccolomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_SABER_LEOMON_ANIM_INDEX
            },
        },
        // Name: Pico Devimon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN_GARURUMON_ANIM_INDEX ,PEN_MERAMON_ANIM_INDEX ,PEN_WIZARMON_ANIM_INDEX ,PEN_DEVIMON_ANIM_INDEX ,PEN_BAKEMON_ANIM_INDEX
            },
        },
        // Name: Piemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pinochimon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pitchmon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 3600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_PUKAMON_ANIM_INDEX
            },
        },
        // Name: Piyomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_V_DRAMON_ANIM_INDEX ,PEN_BIRDRAMON_ANIM_INDEX ,PEN_TOGEMON_ANIM_INDEX ,PEN_WOODMON_ANIM_INDEX
            },
        },
        // Name: Plesiomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Plotmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_GREYMON_ANIM_INDEX ,PEN_IGAMON_ANIM_INDEX ,PEN_ANGEMON_ANIM_INDEX ,PEN_TAILMON_ANIM_INDEX
            },
        },
        // Name: Pukamon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 21600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_GOMAMON_ANIM_INDEX ,PEN_GANIMON_ANIM_INDEX ,PEN_SHAKOMON_ANIM_INDEX
            },
        },
        // Name: Pukumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pumpmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_BOLTMON_ANIM_INDEX
            },
        },
        // Name: Pyocomon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 21600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_PIYOMON_ANIM_INDEX ,PEN_FLORAMON_ANIM_INDEX ,PEN_PALMON_ANIM_INDEX ,PEN_MUSHMON_ANIM_INDEX
            },
        },
        // Name: Red Vegimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_JYUREIMON_ANIM_INDEX ,PEN_GERBEMON_ANIM_INDEX ,PEN_DELUMON_ANIM_INDEX
            },
        },
        // Name: Revolmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_METAL_GREYMON_ANIM_INDEX ,PEN_ANDROMON_ANIM_INDEX ,PEN_CYBERDRAMON_ANIM_INDEX ,PEN_BIG_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Rosemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Rukamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_ZUDOMON_ANIM_INDEX ,PEN_WHAMON_ANIM_INDEX ,PEN_ANOMALOCARIMON_ANIM_INDEX ,PEN_HANGYOMON_ANIM_INDEX
            },
        },
        // Name: Saber Leomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Seadramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN_MEGA_SEADRAMON_ANIM_INDEX ,PEN_ANOMALOCARIMON_ANIM_INDEX ,PEN_HANGYOMON_ANIM_INDEX ,PEN_WHAMON_ANIM_INDEX ,PEN_DAGOMON_ANIM_INDEX
            },
        },
        // Name: Shakomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_IKKAKUMON_ANIM_INDEX ,PEN_SEADRAMON_ANIM_INDEX ,PEN_GESOMON_ANIM_INDEX ,PEN_OCTMON_ANIM_INDEX
            },
        },
        // Name: Skull Mammon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Starmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN_TRICERAMON_ANIM_INDEX ,PEN_PICCOLOMON_ANIM_INDEX ,PEN_JYAGAMON_ANIM_INDEX ,PEN_ANGEWOMON_ANIM_INDEX ,PEN_TONOSAMA_GEKOMON_ANIM_INDEX
            },
        },
        // Name: Tailmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_HOLY_ANGEMON_ANIM_INDEX ,PEN_ANGEWOMON_ANIM_INDEX ,PEN_METAL_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Tankmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_KNIGHTMON_ANIM_INDEX ,PEN_BIG_MAMEMON_ANIM_INDEX ,PEN_ANDROMON_ANIM_INDEX ,PEN_WARU_MONZAEMON_ANIM_INDEX
            },
        },
        // Name: Tentomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN_KABUTERIMON_ANIM_INDEX ,PEN_TORTAMON_ANIM_INDEX ,PEN_TAILMON_ANIM_INDEX ,PEN_KUWAGAMON_ANIM_INDEX ,PEN_GEKOMON_ANIM_INDEX
            },
        },
        // Name: Thunderballmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Togemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN_BLOSSOMON_ANIM_INDEX ,PEN_LILIMON_ANIM_INDEX ,PEN_DELUMON_ANIM_INDEX ,PEN_GARUDAMON_ANIM_INDEX ,PEN_GERBEMON_ANIM_INDEX
            },
        },
        // Name: Tonosama Gekomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_METAL_ETEMON_ANIM_INDEX
            },
        },
        // Name: Tortamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_ATLUR_KABUTERIMON_ANIM_INDEX ,PEN_JYAGAMON_ANIM_INDEX ,PEN_PICCOLOMON_ANIM_INDEX
            },
        },
        // Name: Toy Agumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 72000 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN_GREYMON_ANIM_INDEX ,PEN_REVOLMON_ANIM_INDEX ,PEN_TANKMON_ANIM_INDEX ,PEN_THUNDERBALLMON_ANIM_INDEX ,PEN_CLOCKMON_ANIM_INDEX
            },
        },
        // Name: Triceramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_SABER_LEOMON_ANIM_INDEX
            },
        },
        // Name: Vamdemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN_PIEMON_ANIM_INDEX ,PEN_SKULL_MAMMON_ANIM_INDEX
            },
        },
        // Name: V-dramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_AERO_V_DRAMON_ANIM_INDEX ,PEN_GARUDAMON_ANIM_INDEX ,PEN_DELUMON_ANIM_INDEX
            },
        },
        // Name: Venom Vamdemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: War Greymon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Waru Monzaemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN_MUGENDRAMON_ANIM_INDEX ,PEN_VENOM_VAMDEMON_ANIM_INDEX
            },
        },
        // Name: Were Garurumon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Whamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Wizarmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN_DEATH_MERAMON_ANIM_INDEX ,PEN_PUMPMON_ANIM_INDEX ,PEN_WERE_GARURUMON_ANIM_INDEX ,PEN_FANTOMON_ANIM_INDEX
            },
        },
        // Name: Woodmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 216000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN_JYUREIMON_ANIM_INDEX ,PEN_GERBEMON_ANIM_INDEX ,PEN_DELUMON_ANIM_INDEX
            },
        },
        // Name: Yukimi Botamon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 3600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_NYAROMON_ANIM_INDEX
            },
        },
        // Name: Zudomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 244800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN_MARIN_ANGEMON_ANIM_INDEX
            },
        },

    };
    static_assert(PEN_ANIM_COUNT < UINT16_MAX, "anim index does not fit in compact uint16_t");
    animation::animation_evolution_data_t get_pen_evolution_data(size_t index) {
        using namespace assets;
        assert(LEN_ARRAY(pen_evol_data_table) == PEN_ANIM_COUNT);
        assert(index < PEN_ANIM_COUNT);
        auto result = expand_evolution_data(pen_evol_data_table[index]);
        return result;
    }

    static constexpr animation::animation_evolution_stage_indices_type_t pen_evol_stage_babyi_indices[] ASSETS_PEN_EVOL_DATA_SECTION = {
        PEN_BUBBMON_ANIM_INDEX,
        PEN_CHOROMON_ANIM_INDEX,
        PEN_MOKUMON_ANIM_INDEX,
        PEN_NYOKIMON_ANIM_INDEX,
        PEN_PITCHMON_ANIM_INDEX,
        PEN_YUKIMI_BOTAMON_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t pen_evol_stage_babyii_indices[] ASSETS_PEN_EVOL_DATA_SECTION = {
        PEN_CAPRIMON_ANIM_INDEX,
        PEN_MOCHIMON_ANIM_INDEX,
        PEN_NYAROMON_ANIM_INDEX,
        PEN_PETI_MERAMON_ANIM_INDEX,
        PEN_PUKAMON_ANIM_INDEX,
        PEN_PYOCOMON_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t pen_evol_stage_child_indices[] ASSETS_PEN_EVOL_DATA_SECTION = {
        PEN_AGUMON_ANIM_INDEX,
        PEN_BAKUMON_ANIM_INDEX,
        PEN_CANDMON_ANIM_INDEX,
        PEN_FLORAMON_ANIM_INDEX,
        PEN_GABUMON_ANIM_INDEX,
        PEN_GANIMON_ANIM_INDEX,
        PEN_GOMAMON_ANIM_INDEX,
        PEN_GOTTSUMON_ANIM_INDEX,
        PEN_HAGURUMON_ANIM_INDEX,
        PEN_KOKUWAMON_ANIM_INDEX,
        PEN_MUSHMON_ANIM_INDEX,
        PEN_OTAMAMON_ANIM_INDEX,
        PEN_PALMON_ANIM_INDEX,
        PEN_PICO_DEVIMON_ANIM_INDEX,
        PEN_PIYOMON_ANIM_INDEX,
        PEN_PLOTMON_ANIM_INDEX,
        PEN_SHAKOMON_ANIM_INDEX,
        PEN_TENTOMON_ANIM_INDEX,
        PEN_TOY_AGUMON_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t pen_evol_stage_adult_indices[] ASSETS_PEN_EVOL_DATA_SECTION = {
        PEN_ANGEMON_ANIM_INDEX,
        PEN_BAKEMON_ANIM_INDEX,
        PEN_BIRDRAMON_ANIM_INDEX,
        PEN_CLOCKMON_ANIM_INDEX,
        PEN_COELAMON_ANIM_INDEX,
        PEN_DEVIMON_ANIM_INDEX,
        PEN_DOKUGUMON_ANIM_INDEX,
        PEN_EBIDRAMON_ANIM_INDEX,
        PEN_GARURUMON_ANIM_INDEX,
        PEN_GEKOMON_ANIM_INDEX,
        PEN_GESOMON_ANIM_INDEX,
        PEN_GREYMON_ANIM_INDEX,
        PEN_GUARDROMON_ANIM_INDEX,
        PEN_HANUMON_ANIM_INDEX,
        PEN_IGAMON_ANIM_INDEX,
        PEN_IKKAKUMON_ANIM_INDEX,
        PEN_KABUTERIMON_ANIM_INDEX,
        PEN_KIWIMON_ANIM_INDEX,
        PEN_KUWAGAMON_ANIM_INDEX,
        PEN_LEOMON_ANIM_INDEX,
        PEN_MECHANORIMON_ANIM_INDEX,
        PEN_MERAMON_ANIM_INDEX,
        PEN_MONOCHROMON_ANIM_INDEX,
        PEN_OCTMON_ANIM_INDEX,
        PEN_RED_VEGIMON_ANIM_INDEX,
        PEN_REVOLMON_ANIM_INDEX,
        PEN_RUKAMON_ANIM_INDEX,
        PEN_SEADRAMON_ANIM_INDEX,
        PEN_STARMON_ANIM_INDEX,
        PEN_TAILMON_ANIM_INDEX,
        PEN_TANKMON_ANIM_INDEX,
        PEN_THUNDERBALLMON_ANIM_INDEX,
        PEN_TOGEMON_ANIM_INDEX,
        PEN_TORTAMON_ANIM_INDEX,
        PEN_V_DRAMON_ANIM_INDEX,
        PEN_WHAMON_ANIM_INDEX,
        PEN_WIZARMON_ANIM_INDEX,
        PEN_WOODMON_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t pen_evol_stage_perfect_indices[] ASSETS_PEN_EVOL_DATA_SECTION = {
        PEN_AERO_V_DRAMON_ANIM_INDEX,
        PEN_ANDROMON_ANIM_INDEX,
        PEN_ANGEWOMON_ANIM_INDEX,
        PEN_ANOMALOCARIMON_ANIM_INDEX,
        PEN_ASURAMON_ANIM_INDEX,
        PEN_ATLUR_KABUTERIMON_ANIM_INDEX,
        PEN_BIG_MAMEMON_ANIM_INDEX,
        PEN_BLOSSOMON_ANIM_INDEX,
        PEN_CYBERDRAMON_ANIM_INDEX,
        PEN_DAGOMON_ANIM_INDEX,
        PEN_DEATH_MERAMON_ANIM_INDEX,
        PEN_DELUMON_ANIM_INDEX,
        PEN_FANTOMON_ANIM_INDEX,
        PEN_GARUDAMON_ANIM_INDEX,
        PEN_GERBEMON_ANIM_INDEX,
        PEN_HANGYOMON_ANIM_INDEX,
        PEN_HOLY_ANGEMON_ANIM_INDEX,
        PEN_JYAGAMON_ANIM_INDEX,
        PEN_JYUREIMON_ANIM_INDEX,
        PEN_KNIGHTMON_ANIM_INDEX,
        PEN_LADY_DEVIMON_ANIM_INDEX,
        PEN_LILIMON_ANIM_INDEX,
        PEN_MAMMON_ANIM_INDEX,
        PEN_MARIN_DEVIMON_ANIM_INDEX,
        PEN_MEGADRAMON_ANIM_INDEX,
        PEN_MEGA_SEADRAMON_ANIM_INDEX,
        PEN_METAL_GREYMON_ANIM_INDEX,
        PEN_METAL_MAMEMON_ANIM_INDEX,
        PEN_OKUWAMON_ANIM_INDEX,
        PEN_PICCOLOMON_ANIM_INDEX,
        PEN_PUMPMON_ANIM_INDEX,
        PEN_TONOSAMA_GEKOMON_ANIM_INDEX,
        PEN_TRICERAMON_ANIM_INDEX,
        PEN_VAMDEMON_ANIM_INDEX,
        PEN_WARU_MONZAEMON_ANIM_INDEX,
        PEN_WERE_GARURUMON_ANIM_INDEX,
        PEN_ZUDOMON_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t pen_evol_stage_ultimate_indices[] ASSETS_PEN_EVOL_DATA_SECTION = {
        PEN_BOLTMON_ANIM_INDEX,
        PEN_GRIFFOMON_ANIM_INDEX,
        PEN_HERAKLE_KABUTERIMON_ANIM_INDEX,
        PEN_HOLYDRAMON_ANIM_INDEX,
        PEN_HOUOUMON_ANIM_INDEX,
        PEN_MARIN_ANGEMON_ANIM_INDEX,
        PEN_METAL_ETEMON_ANIM_INDEX,
        PEN_METAL_GARURUMON_ANIM_INDEX,
        PEN_METAL_SEADRAMON_ANIM_INDEX,
        PEN_MUGENDRAMON_ANIM_INDEX,
        PEN_OMEGAMON_ANIM_INDEX,
        PEN_PIEMON_ANIM_INDEX,
        PEN_PINOCHIMON_ANIM_INDEX,
        PEN_PLESIOMON_ANIM_INDEX,
        PEN_PUKUMON_ANIM_INDEX,
        PEN_ROSEMON_ANIM_INDEX,
        PEN_SABER_LEOMON_ANIM_INDEX,
        PEN_SKULL_MAMMON_ANIM_INDEX,
        PEN_VENOM_VAMDEMON_ANIM_INDEX,
        PEN_WAR_GREYMON_ANIM_INDEX
    };
    animation::animation_evolution_stage_indices_t get_pen_evolution_stage_indices(animation::animation_dm_evolution_stage_t stage) {
        switch (stage) {
            case animation::animation_dm_evolution_stage_t::BabyI:
                return { pen_evol_stage_babyi_indices, LEN_ARRAY(pen_evol_stage_babyi_indices) };
            case animation::animation_dm_evolution_stage_t::BabyII:
                return { pen_evol_stage_babyii_indices, LEN_ARRAY(pen_evol_stage_babyii_indices) };
            case animation::animation_dm_evolution_stage_t::Child:
                return { pen_evol_stage_child_indices, LEN_ARRAY(pen_evol_stage_child_indices) };
            case animation::animation_dm_evolution_stage_t::Adult:
                return { pen_evol_stage_adult_indices, LEN_ARRAY(pen_evol_stage_adult_indices) };
            case animation::animation_dm_evolution_stage_t::Perfect:
                return { pen_evol_stage_perfect_indices, LEN_ARRAY(pen_evol_stage_perfect_indices) };
            case animation::animation_dm_evolution_stage_t::Ultimate:
                return { pen_evol_stage_ultimate_indices, LEN_ARRAY(pen_evol_stage_ultimate_indices) };
            default:
                break;
        }
        return {};
    }
}

