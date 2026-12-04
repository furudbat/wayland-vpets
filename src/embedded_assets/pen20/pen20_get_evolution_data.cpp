#include "embedded_assets/embedded_image.h"
#include "embedded_assets/pen20/pen20.hpp"
#include "embedded_assets/pen20/pen20_evol.h"
#include "graphics/animation_shared_memory.h"

/// @NOTE: Generated evolution data pen20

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
    static constexpr compact_evolution_data_t pen20_evol_data_table[] ASSETS_PEN20_EVOL_DATA_SECTION = {
        // Name: Aero V-dramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_HOUOUMON_ANIM_INDEX
            },
        },
        // Name: Agumon Hakase
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_DEVIDRAMON_ANIM_INDEX ,PEN20_COREDRAMON_GREEN_ANIM_INDEX
            },
        },
        // Name: Agumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_GREYMON_ANIM_INDEX ,PEN20_LEOMON_ANIM_INDEX ,PEN20_GARURUMON_ANIM_INDEX ,PEN20_ANGEMON_ANIM_INDEX
            },
        },
        // Name: Alphamon Ouryuken
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Alphamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_ALPHAMON_OURYUKEN_ANIM_INDEX
            },
        },
        // Name: Andiramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_CHERUBIMON_ANIM_INDEX
            },
        },
        // Name: Andromon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_MUGENDRAMON_ANIM_INDEX
            },
        },
        // Name: Angemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_WERE_GARURUMON_ANIM_INDEX ,PEN20_METAL_MAMEMON_ANIM_INDEX ,PEN20_ASURAMON_ANIM_INDEX ,PEN20_ANGEWOMON_ANIM_INDEX
            },
        },
        // Name: Angewomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_HOLYDRAMON_ANIM_INDEX ,PEN20_OFANIMON_ANIM_INDEX ,PEN20_MASTEMON_ANIM_INDEX
            },
        },
        // Name: Anomalocarimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_METAL_SEADRAMON_ANIM_INDEX
            },
        },
        // Name: Arresterdramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_RIZE_GREYMON_ANIM_INDEX ,PEN20_MEGALO_GROWMON_ANIM_INDEX
            },
        },
        // Name: Astamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Asuramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_WAR_GREYMON_ANIM_INDEX
            },
        },
        // Name: Atlur Kabuterimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_HERAKLE_KABUTERIMON_ANIM_INDEX
            },
        },
        // Name: Baalmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Babydmon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_DRACOMON_ANIM_INDEX ,PEN20_AGUMON_HAKASE_ANIM_INDEX
            },
        },
        // Name: Bakemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_FANTOMON_ANIM_INDEX ,PEN20_PUMPMON_ANIM_INDEX ,PEN20_LADY_DEVIMON_ANIM_INDEX
            },
        },
        // Name: Bakumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN20_PICO_DEVIMON_ANIM_INDEX ,PEN20_HANUMON_ANIM_INDEX ,PEN20_GARURUMON_ANIM_INDEX ,PEN20_MERAMON_ANIM_INDEX ,PEN20_WIZARMON_ANIM_INDEX
            },
        },
        // Name: Bancho Leomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_CHAOSMON_ANIM_INDEX
            },
        },
        // Name: Bao Hackmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_SAVIOR_HACKMON_ANIM_INDEX ,PEN20_ETEMON_ANIM_INDEX ,PEN20_DURANDAMON_ANIM_INDEX
            },
        },
        // Name: Beelzebumon Blast Mode
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Beowolfmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Big Mamemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_METAL_GARURUMON_ANIM_INDEX
            },
        },
        // Name: Birdramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_GARUDAMON_ANIM_INDEX ,PEN20_AERO_V_DRAMON_ANIM_INDEX ,PEN20_DELUMON_ANIM_INDEX
            },
        },
        // Name: Blossomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_GRIFFOMON_ANIM_INDEX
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
        // Name: Botamon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_KOROMON_ANIM_INDEX
            },
        },
        // Name: Breakdramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_EXAMON_ANIM_INDEX
            },
        },
        // Name: Bryweludramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_RAGNA_LORDMON_ANIM_INDEX
            },
        },
        // Name: Bubbmon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_MOCHIMON_ANIM_INDEX
            },
        },
        // Name: Budmon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_LALAMON_ANIM_INDEX
            },
        },
        // Name: Bushi Agumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_REPPAMON_ANIM_INDEX ,PEN20_ARRESTERDRAMON_ANIM_INDEX ,PEN20_MANBOMON_ANIM_INDEX
            },
        },
        // Name: Candmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_MERAMON_ANIM_INDEX ,PEN20_WIZARMON_ANIM_INDEX ,PEN20_DEVIMON_ANIM_INDEX ,PEN20_BAKEMON_ANIM_INDEX
            },
        },
        // Name: Caprimon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_TOY_AGUMON_ANIM_INDEX ,PEN20_KOKUWAMON_ANIM_INDEX ,PEN20_HAGURUMON_ANIM_INDEX
            },
        },
        // Name: Chaosmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cherubimon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Chibimon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_V_MON_ANIM_INDEX
            },
        },
        // Name: Chicomon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_CHIBIMON_ANIM_INDEX
            },
        },
        // Name: Chocomon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_LOPMON_ANIM_INDEX
            },
        },
        // Name: Choromon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_CAPRIMON_ANIM_INDEX
            },
        },
        // Name: Clockmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_KNIGHTMON_ANIM_INDEX ,PEN20_BIG_MAMEMON_ANIM_INDEX ,PEN20_ANDROMON_ANIM_INDEX ,PEN20_WARU_MONZAEMON_ANIM_INDEX
            },
        },
        // Name: Cocomon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_CHOCOMON_ANIM_INDEX
            },
        },
        // Name: Coelamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_MEGA_SEADRAMON_ANIM_INDEX ,PEN20_ANOMALOCARIMON_ANIM_INDEX ,PEN20_WHAMON_ANIM_INDEX ,PEN20_DAGOMON_ANIM_INDEX
            },
        },
        // Name: Coredramon (Blue)
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_WINGDRAMON_ANIM_INDEX ,PEN20_GROUNDRAMON_ANIM_INDEX ,PEN20_MEGADRAMON_ANIM_INDEX
            },
        },
        // Name: Coredramon (Green)
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_GROUNDRAMON_ANIM_INDEX ,PEN20_WINGDRAMON_ANIM_INDEX ,PEN20_MEGADRAMON_ANIM_INDEX
            },
        },
        // Name: Cotsucomon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_KAKKINMON_ANIM_INDEX
            },
        },
        // Name: Cyberdramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_WAR_GREYMON_ANIM_INDEX
            },
        },
        // Name: Dagomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_PUKUMON_ANIM_INDEX
            },
        },
        // Name: Darkdramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_CHAOSMON_ANIM_INDEX
            },
        },
        // Name: Dark Knightmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Death Meramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_BOLTMON_ANIM_INDEX ,PEN20_SKULL_MAMMON_ANIM_INDEX
            },
        },
        // Name: Delumon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_GRIFFOMON_ANIM_INDEX ,PEN20_HOUOUMON_ANIM_INDEX
            },
        },
        // Name: Devidramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_MEGADRAMON_ANIM_INDEX ,PEN20_WINGDRAMON_ANIM_INDEX ,PEN20_GROUNDRAMON_ANIM_INDEX
            },
        },
        // Name: Devimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_VAMDEMON_ANIM_INDEX ,PEN20_LADY_DEVIMON_ANIM_INDEX ,PEN20_PUMPMON_ANIM_INDEX
            },
        },
        // Name: Dodomon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_DORIMON_ANIM_INDEX
            },
        },
        // Name: Dokugumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_LADY_DEVIMON_ANIM_INDEX ,PEN20_VAMDEMON_ANIM_INDEX ,PEN20_PUMPMON_ANIM_INDEX
            },
        },
        // Name: Dorimon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_DORUMON_ANIM_INDEX
            },
        },
        // Name: DORUgamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_DORUGUREMON_ANIM_INDEX
            },
        },
        // Name: DORUgoramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: DORUguremon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_DORUGORAMON_ANIM_INDEX ,PEN20_ALPHAMON_ANIM_INDEX
            },
        },
        // Name: DORUmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_DORUGAMON_ANIM_INDEX
            },
        },
        // Name: Dracomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_COREDRAMON_BLUE_ANIM_INDEX ,PEN20_COREDRAMON_GREEN_ANIM_INDEX
            },
        },
        // Name: Duramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_DURANDAMON_ANIM_INDEX
            },
        },
        // Name: Durandamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_RAGNA_LORDMON_ANIM_INDEX
            },
        },
        // Name: Ebidramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_MEGA_SEADRAMON_ANIM_INDEX ,PEN20_HANGYOMON_ANIM_INDEX ,PEN20_WHAMON_ANIM_INDEX ,PEN20_DAGOMON_ANIM_INDEX
            },
        },
        // Name: Etemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_BANCHO_LEOMON_ANIM_INDEX
            },
        },
        // Name: Examon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Fantomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_PIEMON_ANIM_INDEX
            },
        },
        // Name: Floramon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_KIWIMON_ANIM_INDEX ,PEN20_TOGEMON_ANIM_INDEX ,PEN20_V_DRAMON_ANIM_INDEX ,PEN20_RED_VEGIMON_ANIM_INDEX
            },
        },
        // Name: Fufumon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_KYOKYOMON_ANIM_INDEX
            },
        },
        // Name: Gabumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_GARURUMON_ANIM_INDEX ,PEN20_IGAMON_ANIM_INDEX ,PEN20_LEOMON_ANIM_INDEX ,PEN20_TAILMON_ANIM_INDEX
            },
        },
        // Name: Galgomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_RAPIDMON_ANIM_INDEX
            },
        },
        // Name: Ganimon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN20_RUKAMON_ANIM_INDEX ,PEN20_SEADRAMON_ANIM_INDEX ,PEN20_COELAMON_ANIM_INDEX ,PEN20_EBIDRAMON_ANIM_INDEX ,PEN20_GESOMON_ANIM_INDEX
            },
        },
        // Name: Garudamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_HOUOUMON_ANIM_INDEX
            },
        },
        // Name: Garurumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 6,
            .animation_indices = {
                PEN20_WERE_GARURUMON_ANIM_INDEX ,PEN20_MAMMON_ANIM_INDEX ,PEN20_WERE_GARURUMON_ANIM_INDEX ,PEN20_PUMPMON_ANIM_INDEX ,PEN20_ANGEWOMON_ANIM_INDEX ,PEN20_METAL_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Gekomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_TONOSAMA_GEKOMON_ANIM_INDEX ,PEN20_PICCOLOMON_ANIM_INDEX
            },
        },
        // Name: Gerbemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_PINOCHIMON_ANIM_INDEX
            },
        },
        // Name: Gesomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_MARIN_DEVIMON_ANIM_INDEX ,PEN20_DAGOMON_ANIM_INDEX ,PEN20_HANGYOMON_ANIM_INDEX
            },
        },
        // Name: Ginryumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_HISYARYUMON_ANIM_INDEX
            },
        },
        // Name: Gomamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN20_IKKAKUMON_ANIM_INDEX ,PEN20_RUKAMON_ANIM_INDEX ,PEN20_COELAMON_ANIM_INDEX ,PEN20_EBIDRAMON_ANIM_INDEX ,PEN20_OCTMON_ANIM_INDEX
            },
        },
        // Name: Gottsumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN20_TORTAMON_ANIM_INDEX ,PEN20_TAILMON_ANIM_INDEX ,PEN20_MONOCHROMON_ANIM_INDEX ,PEN20_STARMON_ANIM_INDEX ,PEN20_GEKOMON_ANIM_INDEX
            },
        },
        // Name: Greymon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN20_METAL_GREYMON_ANIM_INDEX ,PEN20_CYBERDRAMON_ANIM_INDEX ,PEN20_BIG_MAMEMON_ANIM_INDEX ,PEN20_ASURAMON_ANIM_INDEX ,PEN20_METAL_MAMEMON_ANIM_INDEX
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
        // Name: Groundramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_BREAKDRAMON_ANIM_INDEX
            },
        },
        // Name: Growmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_MEGALO_GROWMON_ANIM_INDEX ,PEN20_RIZE_GREYMON_ANIM_INDEX ,PEN20_BEOWOLFMON_ANIM_INDEX
            },
        },
        // Name: Guardromon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_MEGADRAMON_ANIM_INDEX ,PEN20_WARU_MONZAEMON_ANIM_INDEX ,PEN20_BIG_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Guilmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_GROWMON_ANIM_INDEX ,PEN20_ARRESTERDRAMON_ANIM_INDEX ,PEN20_MANBOMON_ANIM_INDEX
            },
        },
        // Name: Gummymon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_TERRIERMON_ANIM_INDEX
            },
        },
        // Name: Hackmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_BAO_HACKMON_ANIM_INDEX ,PEN20_TARGETMON_ANIM_INDEX
            },
        },
        // Name: Hagurumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_GUARDROMON_ANIM_INDEX ,PEN20_MECHANORIMON_ANIM_INDEX ,PEN20_GREYMON_ANIM_INDEX ,PEN20_TANKMON_ANIM_INDEX
            },
        },
        // Name: Hangyomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_PLESIOMON_ANIM_INDEX
            },
        },
        // Name: Hanumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_MAMMON_ANIM_INDEX ,PEN20_WERE_GARURUMON_ANIM_INDEX ,PEN20_PUMPMON_ANIM_INDEX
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
        // Name: Hisyaryumon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_OURYUMON_ANIM_INDEX
            },
        },
        // Name: Holy Angemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_SERAPHIMON_ANIM_INDEX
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
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_WERE_GARURUMON_ANIM_INDEX ,PEN20_METAL_MAMEMON_ANIM_INDEX ,PEN20_ASURAMON_ANIM_INDEX
            },
        },
        // Name: Ikkakumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_ZUDOMON_ANIM_INDEX ,PEN20_WHAMON_ANIM_INDEX ,PEN20_ANOMALOCARIMON_ANIM_INDEX
            },
        },
        // Name: Imperialdramon Fighter Mode
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Impmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_TROOPMON_ANIM_INDEX ,PEN20_SHADRAMON_ANIM_INDEX ,PEN20_PORCUPAMON_ANIM_INDEX
            },
        },
        // Name: Jesmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_JESMON_X_ANIM_INDEX
            },
        },
        // Name: Jesmon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Jyagamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_HOLYDRAMON_ANIM_INDEX
            },
        },
        // Name: Jyureimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_PINOCHIMON_ANIM_INDEX
            },
        },
        // Name: Kabuterimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_ATLUR_KABUTERIMON_ANIM_INDEX ,PEN20_JYAGAMON_ANIM_INDEX ,PEN20_ANGEWOMON_ANIM_INDEX ,PEN20_PICCOLOMON_ANIM_INDEX
            },
        },
        // Name: Kakkinmon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_LUDOMON_ANIM_INDEX
            },
        },
        // Name: Kiwimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_BLOSSOMON_ANIM_INDEX ,PEN20_DELUMON_ANIM_INDEX ,PEN20_GARUDAMON_ANIM_INDEX ,PEN20_GERBEMON_ANIM_INDEX
            },
        },
        // Name: Knightmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_WAR_GREYMON_ANIM_INDEX ,PEN20_METAL_GARURUMON_ANIM_INDEX
            },
        },
        // Name: Kokuwamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_CLOCKMON_ANIM_INDEX ,PEN20_THUNDERBALLMON_ANIM_INDEX ,PEN20_REVOLMON_ANIM_INDEX ,PEN20_GUARDROMON_ANIM_INDEX
            },
        },
        // Name: Koromon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_GUILMON_ANIM_INDEX ,PEN20_BUSHI_AGUMON_ANIM_INDEX
            },
        },
        // Name: Kuwagamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_OKUWAMON_ANIM_INDEX ,PEN20_TONOSAMA_GEKOMON_ANIM_INDEX ,PEN20_PICCOLOMON_ANIM_INDEX
            },
        },
        // Name: Kyokyomon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_RYUDAMON_ANIM_INDEX
            },
        },
        // Name: Lady Devimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_MASTEMON_ANIM_INDEX
            },
        },
        // Name: Lalamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_SUNFLOWMON_ANIM_INDEX
            },
        },
        // Name: Lavogaritamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_VOLCANICDRAMON_ANIM_INDEX
            },
        },
        // Name: Lavorvomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_LAVOGARITAMON_ANIM_INDEX
            },
        },
        // Name: Leomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_METAL_GREYMON_ANIM_INDEX ,PEN20_ASURAMON_ANIM_INDEX ,PEN20_METAL_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Lilamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_LOTUSMON_ANIM_INDEX
            },
        },
        // Name: Lilimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_ROSEMON_ANIM_INDEX
            },
        },
        // Name: Lopmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_TURUIEMON_ANIM_INDEX
            },
        },
        // Name: Lotusmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_RAFFLESIMON_ANIM_INDEX
            },
        },
        // Name: Ludomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_TIA_LUDOMON_ANIM_INDEX
            },
        },
        // Name: Mad Leomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_BAALMON_ANIM_INDEX ,PEN20_ASTAMON_ANIM_INDEX
            },
        },
        // Name: Mammon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_SKULL_MAMMON_ANIM_INDEX
            },
        },
        // Name: Manbomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_RIZE_GREYMON_ANIM_INDEX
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
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_PUKUMON_ANIM_INDEX
            },
        },
        // Name: Mastemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mechanorimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_MEGADRAMON_ANIM_INDEX ,PEN20_WARU_MONZAEMON_ANIM_INDEX ,PEN20_BIG_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Megadramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_MUGENDRAMON_ANIM_INDEX ,PEN20_DARKDRAMON_ANIM_INDEX
            },
        },
        // Name: Megalo Growmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mega Seadramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_MARIN_ANGEMON_ANIM_INDEX ,PEN20_METAL_SEADRAMON_ANIM_INDEX
            },
        },
        // Name: Meicoomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_MEICRACKMON_VICIOUS_MODE_ANIM_INDEX
            },
        },
        // Name: Meicrackmon Vicious Mode
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_RAGUELMON_ANIM_INDEX
            },
        },
        // Name: Meramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_DEATH_MERAMON_ANIM_INDEX ,PEN20_PUMPMON_ANIM_INDEX ,PEN20_WERE_GARURUMON_ANIM_INDEX ,PEN20_FANTOMON_ANIM_INDEX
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
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_OMEGAMON_ANIM_INDEX
            },
        },
        // Name: Metal Greymon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_WAR_GREYMON_ANIM_INDEX
            },
        },
        // Name: Metal Mamemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_METAL_GARURUMON_ANIM_INDEX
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
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_TENTOMON_ANIM_INDEX ,PEN20_GOTTSUMON_ANIM_INDEX ,PEN20_OTAMAMON_ANIM_INDEX
            },
        },
        // Name: Mokumon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_PETI_MERAMON_ANIM_INDEX
            },
        },
        // Name: Monochromon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN20_TRICERAMON_ANIM_INDEX ,PEN20_PICCOLOMON_ANIM_INDEX ,PEN20_JYAGAMON_ANIM_INDEX ,PEN20_ANGEWOMON_ANIM_INDEX ,PEN20_TONOSAMA_GEKOMON_ANIM_INDEX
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
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_WOODMON_ANIM_INDEX ,PEN20_RED_VEGIMON_ANIM_INDEX ,PEN20_V_DRAMON_ANIM_INDEX ,PEN20_BIRDRAMON_ANIM_INDEX
            },
        },
        // Name: Nyaromon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_AGUMON_ANIM_INDEX ,PEN20_GABUMON_ANIM_INDEX ,PEN20_PLOTMON_ANIM_INDEX
            },
        },
        // Name: Nyokimon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_PYOCOMON_ANIM_INDEX
            },
        },
        // Name: Octmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_MARIN_DEVIMON_ANIM_INDEX ,PEN20_DAGOMON_ANIM_INDEX ,PEN20_ANOMALOCARIMON_ANIM_INDEX
            },
        },
        // Name: Ofanimon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ogudomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Okuwamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_HERAKLE_KABUTERIMON_ANIM_INDEX ,PEN20_METAL_ETEMON_ANIM_INDEX
            },
        },
        // Name: Omegamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 273600 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ordinemon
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
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN20_TORTAMON_ANIM_INDEX ,PEN20_TAILMON_ANIM_INDEX ,PEN20_STARMON_ANIM_INDEX ,PEN20_KUWAGAMON_ANIM_INDEX ,PEN20_GEKOMON_ANIM_INDEX
            },
        },
        // Name: Ouryumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_ALPHAMON_OURYUKEN_ANIM_INDEX
            },
        },
        // Name: Paildramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_IMPERIALDRAMON_FIGHTER_MODE_ANIM_INDEX
            },
        },
        // Name: Palmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_TOGEMON_ANIM_INDEX ,PEN20_KIWIMON_ANIM_INDEX ,PEN20_RED_VEGIMON_ANIM_INDEX ,PEN20_BIRDRAMON_ANIM_INDEX
            },
        },
        // Name: Peti Meramon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_BAKUMON_ANIM_INDEX ,PEN20_CANDMON_ANIM_INDEX ,PEN20_PICO_DEVIMON_ANIM_INDEX
            },
        },
        // Name: Petitmon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_BABYDMON_ANIM_INDEX
            },
        },
        // Name: Phascomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_TROOPMON_ANIM_INDEX ,PEN20_SHADRAMON_ANIM_INDEX ,PEN20_PORCUPAMON_ANIM_INDEX
            },
        },
        // Name: Piccolomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_SABER_LEOMON_ANIM_INDEX
            },
        },
        // Name: Pico Devimon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN20_GARURUMON_ANIM_INDEX ,PEN20_MERAMON_ANIM_INDEX ,PEN20_WIZARMON_ANIM_INDEX ,PEN20_DEVIMON_ANIM_INDEX ,PEN20_BAKEMON_ANIM_INDEX
            },
        },
        // Name: Piemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_VOLTOBAUTAMON_ANIM_INDEX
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
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_PUKAMON_ANIM_INDEX
            },
        },
        // Name: Piyomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_BIRDRAMON_ANIM_INDEX ,PEN20_V_DRAMON_ANIM_INDEX ,PEN20_TOGEMON_ANIM_INDEX ,PEN20_WOODMON_ANIM_INDEX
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
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN20_TAILMON_ANIM_INDEX ,PEN20_ANGEMON_ANIM_INDEX ,PEN20_GREYMON_ANIM_INDEX ,PEN20_IGAMON_ANIM_INDEX ,PEN20_MEICOOMON_ANIM_INDEX
            },
        },
        // Name: Porcupamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_ASTAMON_ANIM_INDEX ,PEN20_BAALMON_ANIM_INDEX ,PEN20_DARK_KNIGHTMON_ANIM_INDEX
            },
        },
        // Name: Pukamon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_GOMAMON_ANIM_INDEX ,PEN20_GANIMON_ANIM_INDEX ,PEN20_SHAKOMON_ANIM_INDEX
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
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_BOLTMON_ANIM_INDEX
            },
        },
        // Name: Pyocomon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_PIYOMON_ANIM_INDEX ,PEN20_FLORAMON_ANIM_INDEX ,PEN20_PALMON_ANIM_INDEX ,PEN20_MUSHMON_ANIM_INDEX
            },
        },
        // Name: Rafflesimon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ragna Lordmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Raguelmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_ORDINEMON_ANIM_INDEX
            },
        },
        // Name: Raiji Ludomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_BRYWELUDRAMON_ANIM_INDEX
            },
        },
        // Name: Rapidmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_SAINT_GALGOMON_ANIM_INDEX
            },
        },
        // Name: Red Vegimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_JYUREIMON_ANIM_INDEX ,PEN20_GERBEMON_ANIM_INDEX ,PEN20_DELUMON_ANIM_INDEX
            },
        },
        // Name: Reppamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_BEOWOLFMON_ANIM_INDEX ,PEN20_RIZE_GREYMON_ANIM_INDEX ,PEN20_MEGALO_GROWMON_ANIM_INDEX
            },
        },
        // Name: Revolmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_METAL_GREYMON_ANIM_INDEX ,PEN20_ANDROMON_ANIM_INDEX ,PEN20_BIG_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Rize Greymon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Rosemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_RAFFLESIMON_ANIM_INDEX
            },
        },
        // Name: Rukamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_ZUDOMON_ANIM_INDEX ,PEN20_WHAMON_ANIM_INDEX ,PEN20_HANGYOMON_ANIM_INDEX
            },
        },
        // Name: Ryudamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_GINRYUMON_ANIM_INDEX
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
        // Name: Saint Galgomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sakumon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_SAKUTTOMON_ANIM_INDEX
            },
        },
        // Name: Sakuttomon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_ZUBAMON_ANIM_INDEX ,PEN20_HACKMON_ANIM_INDEX
            },
        },
        // Name: Savior Hackmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_JESMON_ANIM_INDEX
            },
        },
        // Name: Seadramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_MEGA_SEADRAMON_ANIM_INDEX ,PEN20_HANGYOMON_ANIM_INDEX ,PEN20_WHAMON_ANIM_INDEX ,PEN20_DAGOMON_ANIM_INDEX
            },
        },
        // Name: Seraphimon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Shadramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_DARK_KNIGHTMON_ANIM_INDEX ,PEN20_ASTAMON_ANIM_INDEX
            },
        },
        // Name: Shakomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_IKKAKUMON_ANIM_INDEX ,PEN20_SEADRAMON_ANIM_INDEX ,PEN20_GESOMON_ANIM_INDEX ,PEN20_OCTMON_ANIM_INDEX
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
        // Name: Slayerdramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_EXAMON_ANIM_INDEX
            },
        },
        // Name: Starmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN20_TRICERAMON_ANIM_INDEX ,PEN20_PICCOLOMON_ANIM_INDEX ,PEN20_JYAGAMON_ANIM_INDEX ,PEN20_ANGEWOMON_ANIM_INDEX ,PEN20_TONOSAMA_GEKOMON_ANIM_INDEX
            },
        },
        // Name: Sunflowmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_LILAMON_ANIM_INDEX
            },
        },
        // Name: Tailmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 6,
            .animation_indices = {
                PEN20_ANGEWOMON_ANIM_INDEX ,PEN20_JYAGAMON_ANIM_INDEX ,PEN20_PICCOLOMON_ANIM_INDEX ,PEN20_ANGEWOMON_ANIM_INDEX ,PEN20_HOLY_ANGEMON_ANIM_INDEX ,PEN20_METAL_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Tankmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_KNIGHTMON_ANIM_INDEX ,PEN20_BIG_MAMEMON_ANIM_INDEX ,PEN20_ANDROMON_ANIM_INDEX ,PEN20_WARU_MONZAEMON_ANIM_INDEX
            },
        },
        // Name: Targetmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_ETEMON_ANIM_INDEX ,PEN20_DURAMON_ANIM_INDEX ,PEN20_SAVIOR_HACKMON_ANIM_INDEX
            },
        },
        // Name: Tentomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                PEN20_KABUTERIMON_ANIM_INDEX ,PEN20_TORTAMON_ANIM_INDEX ,PEN20_TAILMON_ANIM_INDEX ,PEN20_KUWAGAMON_ANIM_INDEX ,PEN20_GEKOMON_ANIM_INDEX
            },
        },
        // Name: Terriermon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_GALGOMON_ANIM_INDEX
            },
        },
        // Name: Thunderballmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_KNIGHTMON_ANIM_INDEX ,PEN20_CYBERDRAMON_ANIM_INDEX ,PEN20_BIG_MAMEMON_ANIM_INDEX ,PEN20_WARU_MONZAEMON_ANIM_INDEX
            },
        },
        // Name: Tia Ludomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_RAIJI_LUDOMON_ANIM_INDEX
            },
        },
        // Name: Togemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_LILIMON_ANIM_INDEX ,PEN20_DELUMON_ANIM_INDEX ,PEN20_GARUDAMON_ANIM_INDEX ,PEN20_GERBEMON_ANIM_INDEX
            },
        },
        // Name: Tonosama Gekomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_METAL_ETEMON_ANIM_INDEX
            },
        },
        // Name: Tortamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_ATLUR_KABUTERIMON_ANIM_INDEX ,PEN20_JYAGAMON_ANIM_INDEX ,PEN20_PICCOLOMON_ANIM_INDEX
            },
        },
        // Name: Toy Agumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_GREYMON_ANIM_INDEX ,PEN20_REVOLMON_ANIM_INDEX ,PEN20_CLOCKMON_ANIM_INDEX ,PEN20_THUNDERBALLMON_ANIM_INDEX
            },
        },
        // Name: Triceramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_SABER_LEOMON_ANIM_INDEX
            },
        },
        // Name: Troopmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_DARK_KNIGHTMON_ANIM_INDEX
            },
        },
        // Name: Turuiemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_ANDIRAMON_ANIM_INDEX
            },
        },
        // Name: Vamdemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_PIEMON_ANIM_INDEX ,PEN20_VOLTOBAUTAMON_ANIM_INDEX
            },
        },
        // Name: V-dramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_AERO_V_DRAMON_ANIM_INDEX ,PEN20_GARUDAMON_ANIM_INDEX ,PEN20_DELUMON_ANIM_INDEX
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
        // Name: V-mon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_XV_MON_ANIM_INDEX ,PEN20_V_DRAMON_ANIM_INDEX
            },
        },
        // Name: Volcanicdramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Voltobautamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Vorvomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_LAVORVOMON_ANIM_INDEX
            },
        },
        // Name: War Greymon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_OMEGAMON_ANIM_INDEX
            },
        },
        // Name: Waru Monzaemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_VENOM_VAMDEMON_ANIM_INDEX
            },
        },
        // Name: Were Garurumon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_SKULL_MAMMON_ANIM_INDEX ,PEN20_METAL_GARURUMON_ANIM_INDEX
            },
        },
        // Name: Whamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_PLESIOMON_ANIM_INDEX
            },
        },
        // Name: Wingdramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_SLAYERDRAMON_ANIM_INDEX
            },
        },
        // Name: Wizarmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                PEN20_DEATH_MERAMON_ANIM_INDEX ,PEN20_PUMPMON_ANIM_INDEX ,PEN20_WERE_GARURUMON_ANIM_INDEX ,PEN20_FANTOMON_ANIM_INDEX
            },
        },
        // Name: Woodmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_JYUREIMON_ANIM_INDEX ,PEN20_GERBEMON_ANIM_INDEX ,PEN20_DELUMON_ANIM_INDEX
            },
        },
        // Name: XV-mon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_PAILDRAMON_ANIM_INDEX
            },
        },
        // Name: Yukimi Botamon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_NYAROMON_ANIM_INDEX
            },
        },
        // Name: Zerimon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_GUMMYMON_ANIM_INDEX
            },
        },
        // Name: Zubaeagermon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 144000 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                PEN20_DURAMON_ANIM_INDEX ,PEN20_ETEMON_ANIM_INDEX ,PEN20_SAVIOR_HACKMON_ANIM_INDEX
            },
        },
        // Name: Zubamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                PEN20_ZUBAEAGERMON_ANIM_INDEX ,PEN20_TARGETMON_ANIM_INDEX
            },
        },
        // Name: Zudomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                PEN20_MARIN_ANGEMON_ANIM_INDEX
            },
        },

    };
    static_assert(PEN20_ANIM_COUNT < UINT16_MAX, "anim index does not fit in compact uint16_t");
    animation::animation_evolution_data_t get_pen20_evolution_data(size_t index) {
        using namespace assets;
        assert(LEN_ARRAY(pen20_evol_data_table) == PEN20_ANIM_COUNT);
        assert(index < PEN20_ANIM_COUNT);
        auto result = expand_evolution_data(pen20_evol_data_table[index]);
        return result;
    }

    static constexpr animation::animation_evolution_stage_indices_type_t pen20_evol_stage_babyi_indices[] ASSETS_PEN20_EVOL_DATA_SECTION = {
        PEN20_BOTAMON_ANIM_INDEX,
        PEN20_BUBBMON_ANIM_INDEX,
        PEN20_CHICOMON_ANIM_INDEX,
        PEN20_CHOROMON_ANIM_INDEX,
        PEN20_COCOMON_ANIM_INDEX,
        PEN20_COTSUCOMON_ANIM_INDEX,
        PEN20_DODOMON_ANIM_INDEX,
        PEN20_FUFUMON_ANIM_INDEX,
        PEN20_MOKUMON_ANIM_INDEX,
        PEN20_NYOKIMON_ANIM_INDEX,
        PEN20_PETITMON_ANIM_INDEX,
        PEN20_PITCHMON_ANIM_INDEX,
        PEN20_SAKUMON_ANIM_INDEX,
        PEN20_YUKIMI_BOTAMON_ANIM_INDEX,
        PEN20_ZERIMON_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t pen20_evol_stage_babyii_indices[] ASSETS_PEN20_EVOL_DATA_SECTION = {
        PEN20_BABYDMON_ANIM_INDEX,
        PEN20_BUDMON_ANIM_INDEX,
        PEN20_CAPRIMON_ANIM_INDEX,
        PEN20_CHIBIMON_ANIM_INDEX,
        PEN20_CHOCOMON_ANIM_INDEX,
        PEN20_DORIMON_ANIM_INDEX,
        PEN20_GUMMYMON_ANIM_INDEX,
        PEN20_KAKKINMON_ANIM_INDEX,
        PEN20_KOROMON_ANIM_INDEX,
        PEN20_KYOKYOMON_ANIM_INDEX,
        PEN20_MOCHIMON_ANIM_INDEX,
        PEN20_NYAROMON_ANIM_INDEX,
        PEN20_PETI_MERAMON_ANIM_INDEX,
        PEN20_PUKAMON_ANIM_INDEX,
        PEN20_PYOCOMON_ANIM_INDEX,
        PEN20_SAKUTTOMON_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t pen20_evol_stage_child_indices[] ASSETS_PEN20_EVOL_DATA_SECTION = {
        PEN20_AGUMON_HAKASE_ANIM_INDEX,
        PEN20_AGUMON_ANIM_INDEX,
        PEN20_BAKUMON_ANIM_INDEX,
        PEN20_BUSHI_AGUMON_ANIM_INDEX,
        PEN20_CANDMON_ANIM_INDEX,
        PEN20_DORUMON_ANIM_INDEX,
        PEN20_DRACOMON_ANIM_INDEX,
        PEN20_FLORAMON_ANIM_INDEX,
        PEN20_GABUMON_ANIM_INDEX,
        PEN20_GANIMON_ANIM_INDEX,
        PEN20_GOMAMON_ANIM_INDEX,
        PEN20_GOTTSUMON_ANIM_INDEX,
        PEN20_GUILMON_ANIM_INDEX,
        PEN20_HACKMON_ANIM_INDEX,
        PEN20_HAGURUMON_ANIM_INDEX,
        PEN20_IMPMON_ANIM_INDEX,
        PEN20_KOKUWAMON_ANIM_INDEX,
        PEN20_LALAMON_ANIM_INDEX,
        PEN20_LOPMON_ANIM_INDEX,
        PEN20_LUDOMON_ANIM_INDEX,
        PEN20_MUSHMON_ANIM_INDEX,
        PEN20_OTAMAMON_ANIM_INDEX,
        PEN20_PALMON_ANIM_INDEX,
        PEN20_PHASCOMON_ANIM_INDEX,
        PEN20_PICO_DEVIMON_ANIM_INDEX,
        PEN20_PIYOMON_ANIM_INDEX,
        PEN20_PLOTMON_ANIM_INDEX,
        PEN20_RYUDAMON_ANIM_INDEX,
        PEN20_SHAKOMON_ANIM_INDEX,
        PEN20_TENTOMON_ANIM_INDEX,
        PEN20_TERRIERMON_ANIM_INDEX,
        PEN20_TOY_AGUMON_ANIM_INDEX,
        PEN20_V_MON_ANIM_INDEX,
        PEN20_VORVOMON_ANIM_INDEX,
        PEN20_ZUBAMON_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t pen20_evol_stage_adult_indices[] ASSETS_PEN20_EVOL_DATA_SECTION = {
        PEN20_ANGEMON_ANIM_INDEX,
        PEN20_ARRESTERDRAMON_ANIM_INDEX,
        PEN20_BAKEMON_ANIM_INDEX,
        PEN20_BAO_HACKMON_ANIM_INDEX,
        PEN20_BIRDRAMON_ANIM_INDEX,
        PEN20_CLOCKMON_ANIM_INDEX,
        PEN20_COELAMON_ANIM_INDEX,
        PEN20_COREDRAMON_BLUE_ANIM_INDEX,
        PEN20_COREDRAMON_GREEN_ANIM_INDEX,
        PEN20_DEVIDRAMON_ANIM_INDEX,
        PEN20_DEVIMON_ANIM_INDEX,
        PEN20_DOKUGUMON_ANIM_INDEX,
        PEN20_DORUGAMON_ANIM_INDEX,
        PEN20_EBIDRAMON_ANIM_INDEX,
        PEN20_GALGOMON_ANIM_INDEX,
        PEN20_GARURUMON_ANIM_INDEX,
        PEN20_GEKOMON_ANIM_INDEX,
        PEN20_GESOMON_ANIM_INDEX,
        PEN20_GINRYUMON_ANIM_INDEX,
        PEN20_GREYMON_ANIM_INDEX,
        PEN20_GROWMON_ANIM_INDEX,
        PEN20_GUARDROMON_ANIM_INDEX,
        PEN20_HANUMON_ANIM_INDEX,
        PEN20_IGAMON_ANIM_INDEX,
        PEN20_IKKAKUMON_ANIM_INDEX,
        PEN20_KABUTERIMON_ANIM_INDEX,
        PEN20_KIWIMON_ANIM_INDEX,
        PEN20_KUWAGAMON_ANIM_INDEX,
        PEN20_LAVORVOMON_ANIM_INDEX,
        PEN20_LEOMON_ANIM_INDEX,
        PEN20_MAD_LEOMON_ANIM_INDEX,
        PEN20_MANBOMON_ANIM_INDEX,
        PEN20_MECHANORIMON_ANIM_INDEX,
        PEN20_MEICOOMON_ANIM_INDEX,
        PEN20_MERAMON_ANIM_INDEX,
        PEN20_MONOCHROMON_ANIM_INDEX,
        PEN20_OCTMON_ANIM_INDEX,
        PEN20_PORCUPAMON_ANIM_INDEX,
        PEN20_RAPIDMON_ANIM_INDEX,
        PEN20_RED_VEGIMON_ANIM_INDEX,
        PEN20_REPPAMON_ANIM_INDEX,
        PEN20_REVOLMON_ANIM_INDEX,
        PEN20_RUKAMON_ANIM_INDEX,
        PEN20_SEADRAMON_ANIM_INDEX,
        PEN20_SHADRAMON_ANIM_INDEX,
        PEN20_STARMON_ANIM_INDEX,
        PEN20_SUNFLOWMON_ANIM_INDEX,
        PEN20_TAILMON_ANIM_INDEX,
        PEN20_TANKMON_ANIM_INDEX,
        PEN20_TARGETMON_ANIM_INDEX,
        PEN20_THUNDERBALLMON_ANIM_INDEX,
        PEN20_TIA_LUDOMON_ANIM_INDEX,
        PEN20_TOGEMON_ANIM_INDEX,
        PEN20_TORTAMON_ANIM_INDEX,
        PEN20_TROOPMON_ANIM_INDEX,
        PEN20_TURUIEMON_ANIM_INDEX,
        PEN20_V_DRAMON_ANIM_INDEX,
        PEN20_WHAMON_ANIM_INDEX,
        PEN20_WIZARMON_ANIM_INDEX,
        PEN20_WOODMON_ANIM_INDEX,
        PEN20_XV_MON_ANIM_INDEX,
        PEN20_ZUBAEAGERMON_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t pen20_evol_stage_perfect_indices[] ASSETS_PEN20_EVOL_DATA_SECTION = {
        PEN20_AERO_V_DRAMON_ANIM_INDEX,
        PEN20_ANDIRAMON_ANIM_INDEX,
        PEN20_ANDROMON_ANIM_INDEX,
        PEN20_ANGEWOMON_ANIM_INDEX,
        PEN20_ANOMALOCARIMON_ANIM_INDEX,
        PEN20_ASTAMON_ANIM_INDEX,
        PEN20_ASURAMON_ANIM_INDEX,
        PEN20_ATLUR_KABUTERIMON_ANIM_INDEX,
        PEN20_BAALMON_ANIM_INDEX,
        PEN20_BEOWOLFMON_ANIM_INDEX,
        PEN20_BIG_MAMEMON_ANIM_INDEX,
        PEN20_BLOSSOMON_ANIM_INDEX,
        PEN20_CYBERDRAMON_ANIM_INDEX,
        PEN20_DAGOMON_ANIM_INDEX,
        PEN20_DARK_KNIGHTMON_ANIM_INDEX,
        PEN20_DEATH_MERAMON_ANIM_INDEX,
        PEN20_DELUMON_ANIM_INDEX,
        PEN20_DORUGUREMON_ANIM_INDEX,
        PEN20_DURAMON_ANIM_INDEX,
        PEN20_ETEMON_ANIM_INDEX,
        PEN20_FANTOMON_ANIM_INDEX,
        PEN20_GARUDAMON_ANIM_INDEX,
        PEN20_GERBEMON_ANIM_INDEX,
        PEN20_GROUNDRAMON_ANIM_INDEX,
        PEN20_HANGYOMON_ANIM_INDEX,
        PEN20_HISYARYUMON_ANIM_INDEX,
        PEN20_HOLY_ANGEMON_ANIM_INDEX,
        PEN20_JYAGAMON_ANIM_INDEX,
        PEN20_JYUREIMON_ANIM_INDEX,
        PEN20_KNIGHTMON_ANIM_INDEX,
        PEN20_LADY_DEVIMON_ANIM_INDEX,
        PEN20_LAVOGARITAMON_ANIM_INDEX,
        PEN20_LILAMON_ANIM_INDEX,
        PEN20_LILIMON_ANIM_INDEX,
        PEN20_MAMMON_ANIM_INDEX,
        PEN20_MARIN_DEVIMON_ANIM_INDEX,
        PEN20_MEGADRAMON_ANIM_INDEX,
        PEN20_MEGALO_GROWMON_ANIM_INDEX,
        PEN20_MEGA_SEADRAMON_ANIM_INDEX,
        PEN20_MEICRACKMON_VICIOUS_MODE_ANIM_INDEX,
        PEN20_METAL_GREYMON_ANIM_INDEX,
        PEN20_METAL_MAMEMON_ANIM_INDEX,
        PEN20_OKUWAMON_ANIM_INDEX,
        PEN20_PAILDRAMON_ANIM_INDEX,
        PEN20_PICCOLOMON_ANIM_INDEX,
        PEN20_PUMPMON_ANIM_INDEX,
        PEN20_RAIJI_LUDOMON_ANIM_INDEX,
        PEN20_RIZE_GREYMON_ANIM_INDEX,
        PEN20_SAVIOR_HACKMON_ANIM_INDEX,
        PEN20_TONOSAMA_GEKOMON_ANIM_INDEX,
        PEN20_TRICERAMON_ANIM_INDEX,
        PEN20_VAMDEMON_ANIM_INDEX,
        PEN20_WARU_MONZAEMON_ANIM_INDEX,
        PEN20_WERE_GARURUMON_ANIM_INDEX,
        PEN20_WINGDRAMON_ANIM_INDEX,
        PEN20_ZUDOMON_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t pen20_evol_stage_ultimate_indices[] ASSETS_PEN20_EVOL_DATA_SECTION = {
        PEN20_ALPHAMON_OURYUKEN_ANIM_INDEX,
        PEN20_ALPHAMON_ANIM_INDEX,
        PEN20_BANCHO_LEOMON_ANIM_INDEX,
        PEN20_BEELZEBUMON_BLAST_MODE_ANIM_INDEX,
        PEN20_BOLTMON_ANIM_INDEX,
        PEN20_BREAKDRAMON_ANIM_INDEX,
        PEN20_BRYWELUDRAMON_ANIM_INDEX,
        PEN20_CHAOSMON_ANIM_INDEX,
        PEN20_CHERUBIMON_ANIM_INDEX,
        PEN20_DARKDRAMON_ANIM_INDEX,
        PEN20_DORUGORAMON_ANIM_INDEX,
        PEN20_DURANDAMON_ANIM_INDEX,
        PEN20_EXAMON_ANIM_INDEX,
        PEN20_GRIFFOMON_ANIM_INDEX,
        PEN20_HERAKLE_KABUTERIMON_ANIM_INDEX,
        PEN20_HOLYDRAMON_ANIM_INDEX,
        PEN20_HOUOUMON_ANIM_INDEX,
        PEN20_IMPERIALDRAMON_FIGHTER_MODE_ANIM_INDEX,
        PEN20_JESMON_ANIM_INDEX,
        PEN20_JESMON_X_ANIM_INDEX,
        PEN20_LOTUSMON_ANIM_INDEX,
        PEN20_MARIN_ANGEMON_ANIM_INDEX,
        PEN20_MASTEMON_ANIM_INDEX,
        PEN20_METAL_ETEMON_ANIM_INDEX,
        PEN20_METAL_GARURUMON_ANIM_INDEX,
        PEN20_METAL_SEADRAMON_ANIM_INDEX,
        PEN20_MUGENDRAMON_ANIM_INDEX,
        PEN20_OFANIMON_ANIM_INDEX,
        PEN20_OGUDOMON_ANIM_INDEX,
        PEN20_OMEGAMON_ANIM_INDEX,
        PEN20_ORDINEMON_ANIM_INDEX,
        PEN20_OURYUMON_ANIM_INDEX,
        PEN20_PIEMON_ANIM_INDEX,
        PEN20_PINOCHIMON_ANIM_INDEX,
        PEN20_PLESIOMON_ANIM_INDEX,
        PEN20_PUKUMON_ANIM_INDEX,
        PEN20_RAFFLESIMON_ANIM_INDEX,
        PEN20_RAGNA_LORDMON_ANIM_INDEX,
        PEN20_RAGUELMON_ANIM_INDEX,
        PEN20_ROSEMON_ANIM_INDEX,
        PEN20_SABER_LEOMON_ANIM_INDEX,
        PEN20_SAINT_GALGOMON_ANIM_INDEX,
        PEN20_SERAPHIMON_ANIM_INDEX,
        PEN20_SKULL_MAMMON_ANIM_INDEX,
        PEN20_SLAYERDRAMON_ANIM_INDEX,
        PEN20_VENOM_VAMDEMON_ANIM_INDEX,
        PEN20_VOLCANICDRAMON_ANIM_INDEX,
        PEN20_VOLTOBAUTAMON_ANIM_INDEX,
        PEN20_WAR_GREYMON_ANIM_INDEX
    };
    animation::animation_evolution_stage_indices_t get_pen20_evolution_stage_indices(animation::animation_dm_evolution_stage_t stage) {
        switch (stage) {
            case animation::animation_dm_evolution_stage_t::BabyI:
                return { pen20_evol_stage_babyi_indices, LEN_ARRAY(pen20_evol_stage_babyi_indices) };
            case animation::animation_dm_evolution_stage_t::BabyII:
                return { pen20_evol_stage_babyii_indices, LEN_ARRAY(pen20_evol_stage_babyii_indices) };
            case animation::animation_dm_evolution_stage_t::Child:
                return { pen20_evol_stage_child_indices, LEN_ARRAY(pen20_evol_stage_child_indices) };
            case animation::animation_dm_evolution_stage_t::Adult:
                return { pen20_evol_stage_adult_indices, LEN_ARRAY(pen20_evol_stage_adult_indices) };
            case animation::animation_dm_evolution_stage_t::Perfect:
                return { pen20_evol_stage_perfect_indices, LEN_ARRAY(pen20_evol_stage_perfect_indices) };
            case animation::animation_dm_evolution_stage_t::Ultimate:
                return { pen20_evol_stage_ultimate_indices, LEN_ARRAY(pen20_evol_stage_ultimate_indices) };
            default:
                break;
        }
        return {};
    }
}

