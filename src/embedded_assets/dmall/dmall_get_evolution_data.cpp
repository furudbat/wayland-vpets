#include "embedded_assets/embedded_image.h"
#include "embedded_assets/dmall/dmall.hpp"
#include "embedded_assets/dmall/dmall_evol.h"
#include "graphics/animation_shared_memory.h"

/// @NOTE: Generated evolution data dmall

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
    static constexpr compact_evolution_data_t dmall_evol_data_table[] ASSETS_DMALL_EVOL_DATA_SECTION = {
        // Name: Aegiomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Aegisdramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Aero V-dramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_ULFORCE_V_DRAMON_ANIM_INDEX ,DMALL_ULFORCE_V_DRAMON_FUTURE_MODE_ANIM_INDEX
            },
        },
        // Name: Agumon (2006)
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GEO_GREYMON_ANIM_INDEX
            },
        },
        // Name: Agumon (Black)
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_DARK_TYRANOMON_ANIM_INDEX ,DMALL_GREYMON_BLUE_ANIM_INDEX
            },
        },
        // Name: Agumon (Black) X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_DARK_TYRANOMON_X_ANIM_INDEX ,DMALL_KUWAGAMON_X_ANIM_INDEX ,DMALL_NUMEMON_X_ANIM_INDEX ,DMALL_ALLOMON_X_ANIM_INDEX
            },
        },
        // Name: Agumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_CENTALMON_ANIM_INDEX ,DMALL_GREYMON_ANIM_INDEX ,DMALL_MERAMON_ANIM_INDEX ,DMALL_TUSKMON_ANIM_INDEX ,DMALL_TYRANOMON_ANIM_INDEX
            },
        },
        // Name: Agumon X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_OMEKAMON_ANIM_INDEX ,DMALL_TYRANOMON_X_ANIM_INDEX ,DMALL_TOBUCATMON_ANIM_INDEX ,DMALL_DAMEMON_ANIM_INDEX
            },
        },
        // Name: Agumon - Yuki no Kizuna
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Airdramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_CHIMAIRAMON_ANIM_INDEX ,DMALL_MEGADRAMON_ANIM_INDEX ,DMALL_METAL_GREYMON_VIRUS_ANIM_INDEX
            },
        },
        // Name: Ajatarmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_BLOOM_LORDMON_ANIM_INDEX ,DMALL_HYDRAMON_ANIM_INDEX ,DMALL_RAFFLESIMON_ANIM_INDEX
            },
        },
        // Name: Akatorimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_DELUMON_ANIM_INDEX ,DMALL_FANTOMON_ANIM_INDEX ,DMALL_GARUDAMON_ANIM_INDEX ,DMALL_GIGADRAMON_ANIM_INDEX ,DMALL_PARROTMON_ANIM_INDEX ,DMALL_PICCOLOMON_ANIM_INDEX
            },
        },
        // Name: Algomon (Adult)
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 10,
            .animation_indices = {
                DMALL_ANDROMON_ANIM_INDEX ,DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_CHIMAIRAMON_ANIM_INDEX ,DMALL_MAMEMON_ANIM_INDEX ,DMALL_METAL_GREYMON_ANIM_INDEX ,DMALL_METAL_TYRANOMON_ANIM_INDEX ,DMALL_PARROTMON_ANIM_INDEX ,DMALL_WARU_SEADRAMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_ANIM_INDEX
            },
        },
        // Name: Algomon (Baby II)
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ALGOMON_CHILD_ANIM_INDEX
            },
        },
        // Name: Algomon (Baby I)
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ALGOMON_BABY_II_ANIM_INDEX
            },
        },
        // Name: Algomon (Child)
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ALGOMON_ADULT_ANIM_INDEX
            },
        },
        // Name: Algomon (Ultimate)
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Allomon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_TRICERAMON_X_ANIM_INDEX ,DMALL_METAL_FANTOMON_ANIM_INDEX ,DMALL_MAMMON_X_ANIM_INDEX ,DMALL_MAMETYRAMON_ANIM_INDEX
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
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Alraumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ZASSOUMON_ANIM_INDEX
            },
        },
        // Name: Ancient Beatmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ancient Garurumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ancient Megatheriumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ancient Mermaimon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ancient Sphinxmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Andiramon (Deva)
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_CHERUBIMON_VIRTUE_ANIM_INDEX
            },
        },
        // Name: Andiramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_CHERUBIMON_VICE_ANIM_INDEX
            },
        },
        // Name: Andromon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_HI_ANDROMON_ANIM_INDEX ,DMALL_MUGENDRAMON_ANIM_INDEX
            },
        },
        // Name: Angemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_HOLY_ANGEMON_ANIM_INDEX
            },
        },
        // Name: Angewomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_HOLYDRAMON_ANIM_INDEX ,DMALL_LOVELY_ANGEMON_ANIM_INDEX ,DMALL_MASTEMON_ANIM_INDEX ,DMALL_OFANIMON_ANIM_INDEX
            },
        },
        // Name: Angewomon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_OFANIMON_X_ANIM_INDEX ,DMALL_DINOTIGERMON_ANIM_INDEX ,DMALL_HOLYDRAMON_X_ANIM_INDEX ,DMALL_EBEMON_X_ANIM_INDEX
            },
        },
        // Name: Ankylomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_ARCHNEMON_ANIM_INDEX ,DMALL_GUSOKUMON_ANIM_INDEX ,DMALL_HANGYOMON_ANIM_INDEX ,DMALL_HOLY_ANGEMON_ANIM_INDEX ,DMALL_INSEKIMON_ANIM_INDEX ,DMALL_MAMMON_ANIM_INDEX ,DMALL_MARIN_CHIMAIRAMON_ANIM_INDEX ,DMALL_MERMAIMON_ANIM_INDEX ,DMALL_PAILDRAMON_ANIM_INDEX ,DMALL_PICCOLOMON_ANIM_INDEX ,DMALL_PIRANIMON_ANIM_INDEX ,DMALL_SCORPIOMON_ANIM_INDEX ,DMALL_SKULL_GREYMON_ANIM_INDEX ,DMALL_TRICERAMON_ANIM_INDEX
            },
        },
        // Name: Anomalocarimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_ANCIENT_MERMAIMON_ANIM_INDEX ,DMALL_BLITZ_GREYMON_ANIM_INDEX ,DMALL_BOLTMON_ANIM_INDEX ,DMALL_CTHYLLAMON_ANIM_INDEX ,DMALL_GRANDIS_KUWAGAMON_ANIM_INDEX ,DMALL_GRIFFOMON_ANIM_INDEX ,DMALL_HERAKLE_KABUTERIMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX ,DMALL_PIEMON_ANIM_INDEX ,DMALL_PLESIOMON_ANIM_INDEX ,DMALL_PUKUMON_ANIM_INDEX ,DMALL_SABER_LEOMON_ANIM_INDEX ,DMALL_VIKEMON_ANIM_INDEX ,DMALL_VULCANUSMON_ANIM_INDEX
            },
        },
        // Name: Anomalocarimon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_CHERUBIMON_VIRTUE_X_ANIM_INDEX ,DMALL_PLESIOMON_X_ANIM_INDEX ,DMALL_DINOTIGERMON_ANIM_INDEX ,DMALL_EBEMON_X_ANIM_INDEX ,DMALL_GAIOUMON_ANIM_INDEX
            },
        },
        // Name: Apocalymon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Apollomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Apollomon Whispered
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Aquilamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_GARUDAMON_ANIM_INDEX ,DMALL_SILPHYMON_ANIM_INDEX
            },
        },
        // Name: Archnemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_ANCIENT_BEATMON_ANIM_INDEX ,DMALL_APOCALYMON_ANIM_INDEX ,DMALL_BEELZEBUMON_ANIM_INDEX ,DMALL_BELIAL_VAMDEMON_ANIM_INDEX ,DMALL_BLACK_WAR_GREYMON_ANIM_INDEX ,DMALL_BLOOM_LORDMON_ANIM_INDEX ,DMALL_DEMON_ANIM_INDEX ,DMALL_GIGA_SEADRAMON_ANIM_INDEX ,DMALL_HYDRAMON_ANIM_INDEX ,DMALL_LILITHMON_ANIM_INDEX ,DMALL_LOTUSMON_ANIM_INDEX ,DMALL_PIEMON_ANIM_INDEX ,DMALL_RAFFLESIMON_ANIM_INDEX ,DMALL_TYRANT_KABUTERIMON_ANIM_INDEX ,DMALL_VOLTOBAUTAMON_ANIM_INDEX
            },
        },
        // Name: Arkadimon Adult
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ARKADIMON_PERFECT_ANIM_INDEX
            },
        },
        // Name: Arkadimon Baby
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ARKADIMON_CHILD_ANIM_INDEX
            },
        },
        // Name: Arkadimon Child
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ARKADIMON_ADULT_ANIM_INDEX
            },
        },
        // Name: Arkadimon Perfect
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ARKADIMON_ULTIMATE_ANIM_INDEX
            },
        },
        // Name: Arkadimon Super Ultimate
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Arkadimon Ultimate
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Armadimon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ANKYLOMON_ANIM_INDEX
            },
        },
        // Name: Armagemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Arma Lizamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MONARCH_LIZAMON_ANIM_INDEX
            },
        },
        // Name: Arresterdramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 9,
            .animation_indices = {
                DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_BAALMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_DURAMON_ANIM_INDEX ,DMALL_HANGYOMON_ANIM_INDEX ,DMALL_MEGALO_GROWMON_ANIM_INDEX ,DMALL_PICCOLOMON_ANIM_INDEX ,DMALL_PUMPMON_ANIM_INDEX ,DMALL_RIZE_GREYMON_ANIM_INDEX
            },
        },
        // Name: Astamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_QUARTZMON_ANIM_INDEX
            },
        },
        // Name: Asuramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 8,
            .animation_indices = {
                DMALL_BOLTMON_ANIM_INDEX ,DMALL_MARIN_ANGEMON_ANIM_INDEX ,DMALL_MARSMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_OFANIMON_ANIM_INDEX ,DMALL_OURYUMON_ANIM_INDEX ,DMALL_VULCANUSMON_ANIM_INDEX ,DMALL_WAR_GREYMON_ANIM_INDEX
            },
        },
        // Name: Atamadekachimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Atlur Kabuterimon (Blue)
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_HERAKLE_KABUTERIMON_ANIM_INDEX
            },
        },
        // Name: Atlur Kabuterimon (Red)
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_HERAKLE_KABUTERIMON_ANIM_INDEX
            },
        },
        // Name: Avenge Kidmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Baalmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_BEELZEBUMON_ANIM_INDEX ,DMALL_NOBLE_PUMPMON_ANIM_INDEX ,DMALL_PIEMON_ANIM_INDEX
            },
        },
        // Name: Baboongamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_GOGMAMON_ANIM_INDEX ,DMALL_JEWELBEEMON_ANIM_INDEX ,DMALL_MACH_GAOGAMON_ANIM_INDEX
            },
        },
        // Name: Babydmon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_GUMDRAMON_ANIM_INDEX ,DMALL_OTAMAMON_ANIM_INDEX
            },
        },
        // Name: Bacchusmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Bagramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_DARKNESS_BAGRAMON_ANIM_INDEX ,DMALL_BARBAMON_X_ANIM_INDEX
            },
        },
        // Name: Bakemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_FANTOMON_ANIM_INDEX ,DMALL_METAL_FANTOMON_ANIM_INDEX ,DMALL_VAMDEMON_ANIM_INDEX
            },
        },
        // Name: Bakumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MONOCHROMON_ANIM_INDEX
            },
        },
        // Name: Bancho Leomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_CHAOSMON_ANIM_INDEX
            },
        },
        // Name: Bancho Lilimon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Bancho Mamemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Bancho Stingmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Barbamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Barbamon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Bearmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GRYZMON_ANIM_INDEX
            },
        },
        // Name: Beel Starmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Beel Starmon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DIABLOMON_X_ANIM_INDEX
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
        // Name: Beelzebumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Beelzebumon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DIABLOMON_X_ANIM_INDEX
            },
        },
        // Name: Belial Vamdemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DIABLOMON_X_ANIM_INDEX
            },
        },
        // Name: Belphemon Rage Mode
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Belphemon X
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
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MAGNA_GARURUMON_ANIM_INDEX
            },
        },
        // Name: Betamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_DINOHUMON_ANIM_INDEX ,DMALL_SEADRAMON_ANIM_INDEX
            },
        },
        // Name: Betamon X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AIRDRAMON_ANIM_INDEX ,DMALL_BITMON_ANIM_INDEX ,DMALL_DEVIMON_ANIM_INDEX ,DMALL_EBIDRAMON_ANIM_INDEX ,DMALL_GEKOMON_ANIM_INDEX ,DMALL_GRYZMON_ANIM_INDEX ,DMALL_GUARDROMON_ANIM_INDEX ,DMALL_MECHANORIMON_ANIM_INDEX ,DMALL_MORI_SHELLMON_ANIM_INDEX ,DMALL_RAREMON_ANIM_INDEX ,DMALL_SAND_YANMAMON_ANIM_INDEX ,DMALL_SEADRAMON_ANIM_INDEX ,DMALL_SWANMON_ANIM_INDEX ,DMALL_TORTAMON_ANIM_INDEX ,DMALL_TUCHIDARUMON_ANIM_INDEX
            },
        },
        // Name: Bibimon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_PULSEMON_ANIM_INDEX
            },
        },
        // Name: Big Mamemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 14,
            .animation_indices = {
                DMALL_BOLTMON_ANIM_INDEX ,DMALL_CRES_GARURUMON_ANIM_INDEX ,DMALL_GRAND_LOCOMON_ANIM_INDEX ,DMALL_GRIFFOMON_ANIM_INDEX ,DMALL_HI_ANDROMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX ,DMALL_PLESIOMON_ANIM_INDEX ,DMALL_PRINCE_MAMEMON_ANIM_INDEX ,DMALL_SABER_LEOMON_ANIM_INDEX ,DMALL_SAINT_GALGOMON_ANIM_INDEX ,DMALL_VENOM_VAMDEMON_ANIM_INDEX ,DMALL_WAR_GREYMON_ANIM_INDEX
            },
        },
        // Name: Birdramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GARUDAMON_ANIM_INDEX
            },
        },
        // Name: Bitmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_ANDIRAMON_DEVA_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_GARUDAMON_ANIM_INDEX ,DMALL_KNIGHTMON_ANIM_INDEX
            },
        },
        // Name: Black Galgomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_BLACK_RAPIDMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_METAL_GREYMON_VIRUS_ANIM_INDEX ,DMALL_NANOMON_ANIM_INDEX ,DMALL_PAILDRAMON_ANIM_INDEX
            },
        },
        // Name: Black Gaogamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_BLACK_MACH_GAOGAMON_ANIM_INDEX
            },
        },
        // Name: Black Growmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_BLACK_MEGALO_GROWMON_ANIM_INDEX
            },
        },
        // Name: Black Guilmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_BLACK_GROWMON_ANIM_INDEX
            },
        },
        // Name: Black King Numemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_PLATINUM_NUMEMON_ANIM_INDEX
            },
        },
        // Name: Black Mach Gaogamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_CHAOSDRAMON_ANIM_INDEX ,DMALL_MIRAGE_GAOGAMON_ANIM_INDEX ,DMALL_MUGENDRAMON_ANIM_INDEX
            },
        },
        // Name: Black Megalo Growmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_CHAOS_DUKEMON_ANIM_INDEX
            },
        },
        // Name: Black Rapidmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_BLACK_SAINT_GALGOMON_ANIM_INDEX ,DMALL_CHAOSDRAMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_MUGENDRAMON_ANIM_INDEX ,DMALL_SAINT_GALGOMON_ANIM_INDEX ,DMALL_SERAPHIMON_ANIM_INDEX
            },
        },
        // Name: Black Saint Galgomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Black Seraphimon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Black Tailmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 12,
            .animation_indices = {
                DMALL_ANDIRAMON_DEVA_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_DARK_SUPERSTARMON_ANIM_INDEX ,DMALL_DEATH_MERAMON_ANIM_INDEX ,DMALL_HOLY_ANGEMON_ANIM_INDEX ,DMALL_KNIGHTMON_ANIM_INDEX ,DMALL_LADY_DEVIMON_ANIM_INDEX ,DMALL_NEO_DEVIMON_ANIM_INDEX ,DMALL_PANDAMON_ANIM_INDEX ,DMALL_SKULL_BALUCHIMON_ANIM_INDEX ,DMALL_WARU_MONZAEMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_BLACK_ANIM_INDEX
            },
        },
        // Name: Black War Greymon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Black War Greymon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_DEMON_X_ANIM_INDEX ,DMALL_RASENMON_ANIM_INDEX ,DMALL_BARBAMON_X_ANIM_INDEX
            },
        },
        // Name: Blade Kuwagamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 9,
            .animation_indices = {
                DMALL_ATLUR_KABUTERIMON_BLUE_ANIM_INDEX ,DMALL_BLOSSOMON_ANIM_INDEX ,DMALL_CHIMAIRAMON_ANIM_INDEX ,DMALL_DAGOMON_ANIM_INDEX ,DMALL_GIROMON_ANIM_INDEX ,DMALL_KYUKIMON_ANIM_INDEX ,DMALL_METALLIFE_KUWAGAMON_ANIM_INDEX ,DMALL_OKUWAMON_ANIM_INDEX ,DMALL_SILPHYMON_ANIM_INDEX
            },
        },
        // Name: Blitz Greymon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_OMEGAMON_ALTER_S_ANIM_INDEX
            },
        },
        // Name: Bloom Lordmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Blossomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_BARBAMON_ANIM_INDEX ,DMALL_BLOOM_LORDMON_ANIM_INDEX ,DMALL_BOLTMON_ANIM_INDEX ,DMALL_CERESMON_ANIM_INDEX ,DMALL_CERESMON_MEDIUM_ANIM_INDEX ,DMALL_GRIFFOMON_ANIM_INDEX ,DMALL_HYDRAMON_ANIM_INDEX ,DMALL_LILITHMON_ANIM_INDEX ,DMALL_LOTUSMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX ,DMALL_PLESIOMON_ANIM_INDEX ,DMALL_RAFFLESIMON_ANIM_INDEX ,DMALL_ROSEMON_ANIM_INDEX ,DMALL_SABER_LEOMON_ANIM_INDEX
            },
        },
        // Name: Blucomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 8,
            .animation_indices = {
                DMALL_PALEDRAMON_ANIM_INDEX ,DMALL_SIESAMON_X_ANIM_INDEX ,DMALL_MERAMON_X_ANIM_INDEX ,DMALL_TOGEMON_X_ANIM_INDEX ,DMALL_OMEKAMON_ANIM_INDEX ,DMALL_PALEDRAMON_ANIM_INDEX ,DMALL_GINRYUMON_ANIM_INDEX ,DMALL_WIZARMON_X_ANIM_INDEX
            },
        },
        // Name: Blue Meramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 11,
            .animation_indices = {
                DMALL_BARBAMON_ANIM_INDEX ,DMALL_BOLTMON_ANIM_INDEX ,DMALL_DARKDRAMON_ANIM_INDEX ,DMALL_DEMON_ANIM_INDEX ,DMALL_GANKOOMON_ANIM_INDEX ,DMALL_HOUOUMON_ANIM_INDEX ,DMALL_LEVIAMON_ANIM_INDEX ,DMALL_MARSMON_ANIM_INDEX ,DMALL_MIRAGE_GAOGAMON_ANIM_INDEX ,DMALL_PIEMON_ANIM_INDEX ,DMALL_ROSEMON_ANIM_INDEX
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
        // Name: Bombmon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Bommon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Botamon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_KOROMON_ANIM_INDEX ,DMALL_WANYAMON_ANIM_INDEX
            },
        },
        // Name: Boutmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_KAZUCHIMON_ANIM_INDEX
            },
        },
        // Name: Bryweludramon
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
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_MOCHIMON_ANIM_INDEX ,DMALL_PYOCOMON_ANIM_INDEX
            },
        },
        // Name: Budmon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_AGUMON_ANIM_INDEX ,DMALL_GOMAMON_ANIM_INDEX ,DMALL_LALAMON_ANIM_INDEX ,DMALL_YUKI_AGUMON_ANIM_INDEX
            },
        },
        // Name: Bulkmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_BOUTMON_ANIM_INDEX
            },
        },
        // Name: Burgermon (Mama)
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_DIGITAMAMON_ANIM_INDEX ,DMALL_JYAGAMON_ANIM_INDEX
            },
        },
        // Name: Burgermon (Papa)
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_DIGITAMAMON_ANIM_INDEX ,DMALL_JYAGAMON_ANIM_INDEX
            },
        },
        // Name: Burpmon
        {
            // Stage: null
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Unknown,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Candmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_BAKEMON_ANIM_INDEX ,DMALL_WIZARMON_ANIM_INDEX
            },
        },
        // Name: Cannonbeemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_RAPIDMON_X_ANIM_INDEX ,DMALL_TIGER_VESPAMON_ANIM_INDEX ,DMALL_DINOTIGERMON_ANIM_INDEX ,DMALL_HOLYDRAMON_X_ANIM_INDEX ,DMALL_EBEMON_X_ANIM_INDEX
            },
        },
        // Name: Cannondramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Caprimon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 10,
            .animation_indices = {
                DMALL_ARMADIMON_ANIM_INDEX ,DMALL_COMMANDRAMON_ANIM_INDEX ,DMALL_GOTTSUMON_ANIM_INDEX ,DMALL_HAGURUMON_ANIM_INDEX ,DMALL_IMPMON_ANIM_INDEX ,DMALL_KOKABUTERIMON_ANIM_INDEX ,DMALL_KOKUWAMON_ANIM_INDEX ,DMALL_PHASCOMON_ANIM_INDEX ,DMALL_SOLARMON_ANIM_INDEX ,DMALL_TOY_AGUMON_ANIM_INDEX
            },
        },
        // Name: Catch Mamemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_METAL_GARURUMON_BLACK_ANIM_INDEX ,DMALL_PINOCHIMON_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX ,DMALL_PRINCE_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Caturamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_BEELZEBUMON_ANIM_INDEX ,DMALL_CHAOSDRAMON_ANIM_INDEX ,DMALL_HI_ANDROMON_ANIM_INDEX ,DMALL_SABER_LEOMON_ANIM_INDEX ,DMALL_SAKUYAMON_ANIM_INDEX
            },
        },
        // Name: Centalmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ANDIRAMON_DEVA_ANIM_INDEX ,DMALL_ANDROMON_ANIM_INDEX ,DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_BEOWOLFMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_BLACK_RAPIDMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_DAGOMON_ANIM_INDEX ,DMALL_DARK_KNIGHTMON_ANIM_INDEX ,DMALL_DURAMON_ANIM_INDEX ,DMALL_FANTOMON_ANIM_INDEX ,DMALL_GARUDAMON_ANIM_INDEX ,DMALL_GERBEMON_ANIM_INDEX
            },
        },
        // Name: Cerberumon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_SAKUYAMON_X_ANIM_INDEX ,DMALL_SLEIPMON_X_ANIM_INDEX ,DMALL_BELIAL_VAMDEMON_ANIM_INDEX ,DMALL_JESMON_X_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX
            },
        },
        // Name: Ceresmon Medium
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ceresmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cernumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Chamblemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MARIN_CHIMAIRAMON_ANIM_INDEX
            },
        },
        // Name: Chaosdramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Chaosdramon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_DEMON_X_ANIM_INDEX ,DMALL_LUCEMON_X_ANIM_INDEX ,DMALL_DIABLOMON_X_ANIM_INDEX
            },
        },
        // Name: Chaos Dukemon Core
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Chaos Dukemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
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
        // Name: Chaos Seadramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Chaperomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cherubimon (Vice)
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cherubimon (Vice) X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_BELPHEMON_X_ANIM_INDEX ,DMALL_BARBAMON_X_ANIM_INDEX
            },
        },
        // Name: Cherubimon (Virtue)
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cherubimon (Virtue) X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_ULFORCE_V_DRAMON_X_ANIM_INDEX ,DMALL_SLEIPMON_X_ANIM_INDEX
            },
        },
        // Name: Chibickmon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_PICKMON_ANIM_INDEX
            },
        },
        // Name: Chibimon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_V_MON_ANIM_INDEX
            },
        },
        // Name: Chicchimon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_HYOKOMON_ANIM_INDEX
            },
        },
        // Name: Chicomon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_CHIBIMON_ANIM_INDEX
            },
        },
        // Name: Chimairamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MILLENNIUMON_ANIM_INDEX
            },
        },
        // Name: Chocomon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_LOPMON_ANIM_INDEX ,DMALL_LOPMON_X_ANIM_INDEX ,DMALL_SHAKOMON_X_ANIM_INDEX ,DMALL_RYUDAMON_ANIM_INDEX ,DMALL_BLUCOMON_ANIM_INDEX ,DMALL_JAZAMON_ANIM_INDEX
            },
        },
        // Name: Cho-Hakkaimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_SEITEN_GOKUWMON_ANIM_INDEX ,DMALL_BEEL_STARMON_X_ANIM_INDEX ,DMALL_CRANIUMMON_X_ANIM_INDEX ,DMALL_METAL_GARURUMON_X_ANIM_INDEX ,DMALL_BELIAL_VAMDEMON_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX
            },
        },
        // Name: Choromon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_CAPRIMON_ANIM_INDEX ,DMALL_MOCHIMON_ANIM_INDEX ,DMALL_PAGUMON_ANIM_INDEX
            },
        },
        // Name: Chrysalimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_INFERMON_ANIM_INDEX
            },
        },
        // Name: Clear Agumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_ANGEMON_ANIM_INDEX ,DMALL_BLACK_GALGOMON_ANIM_INDEX ,DMALL_CLOCKMON_ANIM_INDEX ,DMALL_DARK_TYRANOMON_ANIM_INDEX ,DMALL_DOGMON_ANIM_INDEX ,DMALL_GEO_GREYMON_ANIM_INDEX ,DMALL_GEREMON_ANIM_INDEX ,DMALL_GREYMON_ANIM_INDEX ,DMALL_GREYMON_BLUE_ANIM_INDEX ,DMALL_GROWMON_ORANGE_ANIM_INDEX ,DMALL_GUARDROMON_ANIM_INDEX ,DMALL_GUARDROMON_GOLD_ANIM_INDEX ,DMALL_HYOUGAMON_ANIM_INDEX ,DMALL_ICE_DEVIMON_ANIM_INDEX ,DMALL_IGAMON_ANIM_INDEX
            },
        },
        // Name: Climbmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_ANCIENT_BEATMON_ANIM_INDEX ,DMALL_KAZUCHIMON_ANIM_INDEX ,DMALL_SHIVAMON_ANIM_INDEX ,DMALL_TYRANT_KABUTERIMON_ANIM_INDEX
            },
        },
        // Name: Clockmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ANDIRAMON_DEVA_ANIM_INDEX ,DMALL_ANDROMON_ANIM_INDEX ,DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_BEOWOLFMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_DAGOMON_ANIM_INDEX ,DMALL_DARK_KNIGHTMON_ANIM_INDEX ,DMALL_DEATH_MERAMON_ANIM_INDEX ,DMALL_DURAMON_ANIM_INDEX ,DMALL_EX_TYRANOMON_ANIM_INDEX ,DMALL_FANTOMON_ANIM_INDEX ,DMALL_GARUDAMON_ANIM_INDEX
            },
        },
        // Name: Cockatrimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MEGADRAMON_ANIM_INDEX
            },
        },
        // Name: Cocomon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_CHOCOMON_ANIM_INDEX ,DMALL_CHOCOMON_ANIM_INDEX
            },
        },
        // Name: Coelamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MEGADRAMON_ANIM_INDEX
            },
        },
        // Name: Commandramon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 8,
            .animation_indices = {
                DMALL_CLOCKMON_ANIM_INDEX ,DMALL_DOBERMON_ANIM_INDEX ,DMALL_GREYMON_ANIM_INDEX ,DMALL_GUARDROMON_ANIM_INDEX ,DMALL_HANUMON_ANIM_INDEX ,DMALL_MONOCHROMON_ANIM_INDEX ,DMALL_NUMEMON_ANIM_INDEX ,DMALL_SNIMON_ANIM_INDEX
            },
        },
        // Name: Coronamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_FIRAMON_ANIM_INDEX
            },
        },
        // Name: Cotsucomon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_KAKKINMON_ANIM_INDEX
            },
        },
        // Name: Craniummon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Craniummon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_LORD_KNIGHTMON_X_ANIM_INDEX ,DMALL_ALPHAMON_ANIM_INDEX
            },
        },
        // Name: Crescemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DIANAMON_ANIM_INDEX
            },
        },
        // Name: Cres Garurumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_OMEGAMON_ALTER_S_ANIM_INDEX
            },
        },
        // Name: Crys Paledramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_HEXEBLAUMON_ANIM_INDEX ,DMALL_JUSTIMON_X_ANIM_INDEX ,DMALL_ALPHAMON_ANIM_INDEX ,DMALL_HOLYDRAMON_X_ANIM_INDEX ,DMALL_HEXEBLAUMON_ANIM_INDEX ,DMALL_GODDRAMON_X_ANIM_INDEX ,DMALL_OURYUMON_ANIM_INDEX
            },
        },
        // Name: Cthyllamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cupimon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_IMPMON_ANIM_INDEX ,DMALL_LUCEMON_ANIM_INDEX ,DMALL_PATAMON_ANIM_INDEX ,DMALL_PLOTMON_ANIM_INDEX ,DMALL_TERRIERMON_ANIM_INDEX
            },
        },
        // Name: Curimon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cyberdramon (2010)
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_NOBLE_PUMPMON_ANIM_INDEX ,DMALL_PIEMON_ANIM_INDEX ,DMALL_WAR_GREYMON_ANIM_INDEX
            },
        },
        // Name: Cyberdramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_ALPHAMON_ANIM_INDEX ,DMALL_BLACK_WAR_GREYMON_ANIM_INDEX ,DMALL_CHAOSDRAMON_ANIM_INDEX ,DMALL_DEATHMON_BLACK_ANIM_INDEX ,DMALL_DORBICKMON_ANIM_INDEX ,DMALL_GODDRAMON_ANIM_INDEX ,DMALL_HEAVY_LEOMON_ANIM_INDEX ,DMALL_HERAKLE_KABUTERIMON_ANIM_INDEX ,DMALL_HI_ANDROMON_ANIM_INDEX ,DMALL_HOLYDRAMON_ANIM_INDEX ,DMALL_MUGENDRAMON_ANIM_INDEX ,DMALL_PLESIOMON_ANIM_INDEX ,DMALL_SAINT_GALGOMON_ANIM_INDEX ,DMALL_TITAMON_ANIM_INDEX ,DMALL_ULFORCE_V_DRAMON_ANIM_INDEX
            },
        },
        // Name: Cyberdramon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_JUSTIMON_X_ANIM_INDEX ,DMALL_HOUOUMON_X_ANIM_INDEX ,DMALL_TIGER_VESPAMON_ANIM_INDEX ,DMALL_GAIOUMON_ANIM_INDEX ,DMALL_HOLYDRAMON_X_ANIM_INDEX ,DMALL_EBEMON_X_ANIM_INDEX
            },
        },
        // Name: Cyclomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_NANOMON_ANIM_INDEX
            },
        },
        // Name: Dagomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_ANCIENT_MEGATHERIUMON_ANIM_INDEX ,DMALL_CTHYLLAMON_ANIM_INDEX ,DMALL_DARKDRAMON_ANIM_INDEX ,DMALL_DEMON_ANIM_INDEX ,DMALL_GIGA_SEADRAMON_ANIM_INDEX ,DMALL_LEVIAMON_ANIM_INDEX ,DMALL_METAL_ETEMON_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX ,DMALL_PARALLELMON_ANIM_INDEX ,DMALL_PIEMON_ANIM_INDEX ,DMALL_PINOCHIMON_ANIM_INDEX ,DMALL_PLESIOMON_ANIM_INDEX ,DMALL_PUKUMON_ANIM_INDEX ,DMALL_REGALECUSMON_ANIM_INDEX ,DMALL_SKULL_MAMMON_ANIM_INDEX
            },
        },
        // Name: Damemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_CERBERUMON_X_ANIM_INDEX ,DMALL_LUCEMON_FALLDOWN_MODE_ANIM_INDEX ,DMALL_SKULL_BALUCHIMON_ANIM_INDEX ,DMALL_MEGALO_GROWMON_X_ANIM_INDEX ,DMALL_CHO_HAKKAIMON_ANIM_INDEX ,DMALL_LILIMON_X_ANIM_INDEX
            },
        },
        // Name: Darkdramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_CHAOSMON_ANIM_INDEX ,DMALL_CHAOSDRAMON_ANIM_INDEX
            },
        },
        // Name: Dark Knightmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DARKNESS_BAGRAMON_ANIM_INDEX
            },
        },
        // Name: Darkness Bagramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Dark Superstarmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_BEEL_STARMON_ANIM_INDEX ,DMALL_DARKDRAMON_ANIM_INDEX ,DMALL_KAISER_GREYMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_BLACK_ANIM_INDEX ,DMALL_TITAMON_ANIM_INDEX
            },
        },
        // Name: Dark Tyranomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_METAL_TYRANOMON_ANIM_INDEX
            },
        },
        // Name: Dark Tyranomon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_METAL_GREYMON_VIRUS_X_ANIM_INDEX ,DMALL_MAMMON_X_ANIM_INDEX ,DMALL_TRICERAMON_X_ANIM_INDEX ,DMALL_MAMETYRAMON_ANIM_INDEX
            },
        },
        // Name: Death Meramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_BEELZEBUMON_ANIM_INDEX
            },
        },
        // Name: Deathmon (Black)
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Deathmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Death-X-DORUgamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_ANDROMON_ANIM_INDEX ,DMALL_DORUGUREMON_ANIM_INDEX ,DMALL_METAL_TYRANOMON_ANIM_INDEX
            },
        },
        // Name: Deltamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_NANOMON_ANIM_INDEX
            },
        },
        // Name: Delumon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 14,
            .animation_indices = {
                DMALL_BOLTMON_ANIM_INDEX ,DMALL_CERESMON_ANIM_INDEX ,DMALL_GRIFFOMON_ANIM_INDEX ,DMALL_HOUOUMON_ANIM_INDEX ,DMALL_MEGIDRAMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX ,DMALL_PINOCHIMON_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX ,DMALL_PLESIOMON_ANIM_INDEX ,DMALL_PRINCE_MAMEMON_ANIM_INDEX ,DMALL_ROSEMON_ANIM_INDEX ,DMALL_SABER_LEOMON_ANIM_INDEX ,DMALL_VALDURMON_ANIM_INDEX
            },
        },
        // Name: Demon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Demon Super Ultimate
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Demon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Devidramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MEGADRAMON_ANIM_INDEX
            },
        },
        // Name: Devimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_NEO_DEVIMON_ANIM_INDEX
            },
        },
        // Name: Diablomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Diablomon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Dianamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Diatrymon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_ANDIRAMON_ANIM_INDEX ,DMALL_DELUMON_ANIM_INDEX ,DMALL_GARUDAMON_ANIM_INDEX ,DMALL_YATAGARAMON_ANIM_INDEX
            },
        },
        // Name: Diginorimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Digitamamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_MINERVAMON_ANIM_INDEX ,DMALL_TITAMON_ANIM_INDEX
            },
        },
        // Name: Dimetromon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_LAMIAMON_ANIM_INDEX
            },
        },
        // Name: Dinohumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 12,
            .animation_indices = {
                DMALL_BLACK_RAPIDMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_GRADEMON_ANIM_INDEX ,DMALL_HISYARYUMON_ANIM_INDEX ,DMALL_JYUREIMON_ANIM_INDEX ,DMALL_KNIGHTMON_ANIM_INDEX ,DMALL_KYUKIMON_ANIM_INDEX ,DMALL_MARIN_DEVIMON_ANIM_INDEX ,DMALL_MEPHISMON_ANIM_INDEX ,DMALL_OROCHIMON_ANIM_INDEX ,DMALL_PAILDRAMON_ANIM_INDEX ,DMALL_SHAWUJINMON_ANIM_INDEX
            },
        },
        // Name: Dinorexmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_LEVIAMON_X_ANIM_INDEX ,DMALL_BARBAMON_X_ANIM_INDEX
            },
        },
        // Name: Dinotigermon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_CRANIUMMON_X_ANIM_INDEX ,DMALL_LORD_KNIGHTMON_X_ANIM_INDEX ,DMALL_JESMON_X_ANIM_INDEX ,DMALL_SLEIPMON_X_ANIM_INDEX
            },
        },
        // Name: Divemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_KAZUCHIMON_ANIM_INDEX ,DMALL_SHIVAMON_ANIM_INDEX
            },
        },
        // Name: Dobermon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 13,
            .animation_indices = {
                DMALL_ANGEWOMON_ANIM_INDEX ,DMALL_BEOWOLFMON_ANIM_INDEX ,DMALL_CATURAMON_ANIM_INDEX ,DMALL_CHIMAIRAMON_ANIM_INDEX ,DMALL_DARK_SUPERSTARMON_ANIM_INDEX ,DMALL_DELUMON_ANIM_INDEX ,DMALL_EX_TYRANOMON_ANIM_INDEX ,DMALL_GRAPPU_LEOMON_ANIM_INDEX ,DMALL_MEGALO_GROWMON_ANIM_INDEX ,DMALL_SCORPIOMON_ANIM_INDEX ,DMALL_SIRENMON_ANIM_INDEX ,DMALL_VAMDEMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_ANIM_INDEX
            },
        },
        // Name: Dodomon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_DORIMON_ANIM_INDEX ,DMALL_WANYAMON_ANIM_INDEX
            },
        },
        // Name: Dogmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_DIGITAMAMON_ANIM_INDEX ,DMALL_METAL_GREYMON_VIRUS_ANIM_INDEX ,DMALL_OLEAMON_ANIM_INDEX
            },
        },
        // Name: Dokimon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_BIBIMON_ANIM_INDEX
            },
        },
        // Name: Dokugumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ANDROMON_ANIM_INDEX ,DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_ARCHNEMON_ANIM_INDEX ,DMALL_ASTAMON_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_ATLUR_KABUTERIMON_BLUE_ANIM_INDEX ,DMALL_ATLUR_KABUTERIMON_RED_ANIM_INDEX ,DMALL_BEOWOLFMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_BLOSSOMON_ANIM_INDEX ,DMALL_CATURAMON_ANIM_INDEX ,DMALL_DAGOMON_ANIM_INDEX ,DMALL_DARK_KNIGHTMON_ANIM_INDEX ,DMALL_DURAMON_ANIM_INDEX
            },
        },
        // Name: Dokunemon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_COCKATRIMON_ANIM_INDEX ,DMALL_DOKUGUMON_ANIM_INDEX ,DMALL_FLYMON_ANIM_INDEX ,DMALL_GOKIMON_ANIM_INDEX ,DMALL_KUWAGAMON_ANIM_INDEX ,DMALL_MORI_SHELLMON_ANIM_INDEX ,DMALL_MOTHMON_ANIM_INDEX ,DMALL_NISE_DRIMOGEMON_ANIM_INDEX ,DMALL_PLATINUM_SCUMON_ANIM_INDEX ,DMALL_SAND_YANMAMON_ANIM_INDEX ,DMALL_SNIMON_ANIM_INDEX ,DMALL_STINGMON_ANIM_INDEX ,DMALL_TOGEMON_ANIM_INDEX ,DMALL_WOODMON_ANIM_INDEX ,DMALL_YANMAMON_ANIM_INDEX
            },
        },
        // Name: Dorbickmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Dorimon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DORUMON_ANIM_INDEX
            },
        },
        // Name: DORUgamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_DORUGUREMON_ANIM_INDEX ,DMALL_GARUDAMON_X_ANIM_INDEX ,DMALL_CANNONBEEMON_ANIM_INDEX ,DMALL_MAMEMON_X_ANIM_INDEX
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
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_ALPHAMON_ANIM_INDEX ,DMALL_DORUGORAMON_ANIM_INDEX ,DMALL_GAIOUMON_ANIM_INDEX ,DMALL_ALPHAMON_ANIM_INDEX ,DMALL_GAIOUMON_ANIM_INDEX ,DMALL_DINOTIGERMON_ANIM_INDEX ,DMALL_HOLYDRAMON_X_ANIM_INDEX
            },
        },
        // Name: DORUmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_DORUGAMON_ANIM_INDEX ,DMALL_RAPTORDRAMON_ANIM_INDEX ,DMALL_DORUGAMON_ANIM_INDEX ,DMALL_PTERANOMON_X_ANIM_INDEX ,DMALL_SIESAMON_X_ANIM_INDEX ,DMALL_OMEKAMON_ANIM_INDEX ,DMALL_MERAMON_X_ANIM_INDEX
            },
        },
        // Name: Dracomon X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_GROWMON_X_ANIM_INDEX ,DMALL_DAMEMON_ANIM_INDEX
            },
        },
        // Name: Dracumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_SANGLOUPMON_ANIM_INDEX
            },
        },
        // Name: Drimogemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GIROMON_ANIM_INDEX
            },
        },
        // Name: Duftmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Duftmon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Dukemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Dukemon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Duramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 10,
            .animation_indices = {
                DMALL_ANCIENT_GARURUMON_ANIM_INDEX ,DMALL_DUKEMON_ANIM_INDEX ,DMALL_GODDRAMON_ANIM_INDEX ,DMALL_HOLYDRAMON_ANIM_INDEX ,DMALL_MUGENDRAMON_ANIM_INDEX ,DMALL_OURYUMON_ANIM_INDEX ,DMALL_PLESIOMON_ANIM_INDEX ,DMALL_SHINE_GREYMON_ANIM_INDEX ,DMALL_TIGER_VESPAMON_ANIM_INDEX ,DMALL_WAR_GREYMON_ANIM_INDEX
            },
        },
        // Name: Duskmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_VELGRMON_ANIM_INDEX ,DMALL_DARK_TYRANOMON_X_ANIM_INDEX ,DMALL_OGREMON_X_ANIM_INDEX ,DMALL_VELGRMON_ANIM_INDEX ,DMALL_NUMEMON_X_ANIM_INDEX
            },
        },
        // Name: Dynasmon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ebemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ebemon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_GANKOOMON_X_ANIM_INDEX ,DMALL_LORD_KNIGHTMON_X_ANIM_INDEX ,DMALL_JESMON_X_ANIM_INDEX ,DMALL_EXAMON_X_ANIM_INDEX
            },
        },
        // Name: Ebi Burgamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_COCKATRIMON_ANIM_INDEX ,DMALL_EBIDRAMON_ANIM_INDEX ,DMALL_KABUTERIMON_ANIM_INDEX ,DMALL_OCTMON_ANIM_INDEX
            },
        },
        // Name: Ebidramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_GUSOKUMON_ANIM_INDEX ,DMALL_HANGYOMON_ANIM_INDEX
            },
        },
        // Name: Ekakimon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Elecmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_AEGIOMON_ANIM_INDEX ,DMALL_DARK_TYRANOMON_ANIM_INDEX ,DMALL_GARURUMON_BLACK_ANIM_INDEX ,DMALL_LEOMON_ANIM_INDEX ,DMALL_RAREMON_ANIM_INDEX
            },
        },
        // Name: Elecmon (Violet)
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_THUNDERBALLMON_ANIM_INDEX
            },
        },
        // Name: Elizamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DIMETROMON_ANIM_INDEX
            },
        },
        // Name: Entmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Eosmon (Adult)
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_LOCOMON_ANIM_INDEX ,DMALL_REBELLIMON_ANIM_INDEX
            },
        },
        // Name: Erlangmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Etemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_KING_ETEMON_ANIM_INDEX ,DMALL_METAL_ETEMON_ANIM_INDEX
            },
        },
        // Name: Examon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Exermon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_ATLUR_KABUTERIMON_BLUE_ANIM_INDEX ,DMALL_BOUTMON_ANIM_INDEX ,DMALL_CLIMBMON_ANIM_INDEX ,DMALL_DIVEMON_ANIM_INDEX ,DMALL_OKUWAMON_ANIM_INDEX ,DMALL_PISTMON_ANIM_INDEX ,DMALL_SHOOTMON_ANIM_INDEX
            },
        },
        // Name: Ex-Tyranomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GAIOUMON_ANIM_INDEX
            },
        },
        // Name: Falcomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DIATRYMON_ANIM_INDEX
            },
        },
        // Name: Fantomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_APOCALYMON_ANIM_INDEX ,DMALL_BARBAMON_ANIM_INDEX ,DMALL_BLACK_WAR_GREYMON_ANIM_INDEX ,DMALL_DARKDRAMON_ANIM_INDEX ,DMALL_DEATHMON_BLACK_ANIM_INDEX ,DMALL_DEMON_ANIM_INDEX ,DMALL_METAL_ETEMON_ANIM_INDEX ,DMALL_MUGENDRAMON_ANIM_INDEX ,DMALL_NOBLE_PUMPMON_ANIM_INDEX ,DMALL_PIEMON_ANIM_INDEX ,DMALL_PINOCHIMON_ANIM_INDEX ,DMALL_PUKUMON_ANIM_INDEX ,DMALL_SAKUYAMON_ANIM_INDEX ,DMALL_TITAMON_ANIM_INDEX ,DMALL_VENOM_VAMDEMON_ANIM_INDEX
            },
        },
        // Name: Filmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 8,
            .animation_indices = {
                DMALL_STIFFILMON_ANIM_INDEX ,DMALL_METAL_GREYMON_VIRUS_X_ANIM_INDEX ,DMALL_TRICERAMON_X_ANIM_INDEX ,DMALL_VAMDEMON_X_ANIM_INDEX ,DMALL_MEGA_SEADRAMON_X_ANIM_INDEX ,DMALL_STIFFILMON_ANIM_INDEX ,DMALL_MAMETYRAMON_ANIM_INDEX ,DMALL_KAISER_LEOMON_ANIM_INDEX
            },
        },
        // Name: Firamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_FLAREMON_ANIM_INDEX
            },
        },
        // Name: Flaremon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_APOLLOMON_ANIM_INDEX
            },
        },
        // Name: Fla Wizarmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_MISTYMON_ANIM_INDEX ,DMALL_WARU_MONZAEMON_ANIM_INDEX
            },
        },
        // Name: Floramon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_KIWIMON_ANIM_INDEX ,DMALL_RAREMON_ANIM_INDEX ,DMALL_VEGIMON_ANIM_INDEX
            },
        },
        // Name: Fluffymon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Flymon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_METAL_TYRANOMON_ANIM_INDEX
            },
        },
        // Name: Fros Velgrmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Frozomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_ANCIENT_MEGATHERIUMON_ANIM_INDEX ,DMALL_FROS_VELGRMON_ANIM_INDEX ,DMALL_HEXEBLAUMON_ANIM_INDEX ,DMALL_SKULL_MAMMON_ANIM_INDEX
            },
        },
        // Name: Fufumon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_KYOKYOMON_ANIM_INDEX
            },
        },
        // Name: Fugamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 10,
            .animation_indices = {
                DMALL_BLACK_MEGALO_GROWMON_ANIM_INDEX ,DMALL_ETEMON_ANIM_INDEX ,DMALL_GARUDAMON_ANIM_INDEX ,DMALL_GRAPPU_LEOMON_ANIM_INDEX ,DMALL_MACH_GAOGAMON_ANIM_INDEX ,DMALL_MARIN_BULLMON_ANIM_INDEX ,DMALL_OBOROMON_ANIM_INDEX ,DMALL_OKUWAMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_BLACK_ANIM_INDEX
            },
        },
        // Name: Funbeemon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_WASPMON_ANIM_INDEX
            },
        },
        // Name: Gabumon (Black)
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GARURUMON_BLACK_ANIM_INDEX
            },
        },
        // Name: Gabumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GARURUMON_ANIM_INDEX
            },
        },
        // Name: Gabumon X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_RHINOMON_X_ANIM_INDEX ,DMALL_TOBUCATMON_ANIM_INDEX ,DMALL_DAMEMON_ANIM_INDEX
            },
        },
        // Name: Gaioumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_CRANIUMMON_X_ANIM_INDEX ,DMALL_ALPHAMON_OURYUKEN_ANIM_INDEX ,DMALL_JESMON_X_ANIM_INDEX
            },
        },
        // Name: Galgomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 11,
            .animation_indices = {
                DMALL_ANDIRAMON_ANIM_INDEX ,DMALL_ANDIRAMON_DEVA_ANIM_INDEX ,DMALL_BLACK_RAPIDMON_ANIM_INDEX ,DMALL_CATCH_MAMEMON_ANIM_INDEX ,DMALL_CRESCEMON_ANIM_INDEX ,DMALL_GRAPPU_LEOMON_ANIM_INDEX ,DMALL_JYAGAMON_ANIM_INDEX ,DMALL_MACH_GAOGAMON_ANIM_INDEX ,DMALL_MEGALO_GROWMON_ANIM_INDEX ,DMALL_METAL_MAMEMON_ANIM_INDEX ,DMALL_PANDAMON_ANIM_INDEX
            },
        },
        // Name: Gammamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ganimon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_COELAMON_ANIM_INDEX ,DMALL_GESOMON_ANIM_INDEX
            },
        },
        // Name: Gankoomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Gankoomon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_JESMON_GX_ANIM_INDEX
            },
        },
        // Name: Gaogamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MACH_GAOGAMON_ANIM_INDEX
            },
        },
        // Name: Gaomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_BLACK_GAOGAMON_ANIM_INDEX ,DMALL_GAOGAMON_ANIM_INDEX
            },
        },
        // Name: Gargomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_MEPHISMON_ANIM_INDEX ,DMALL_SCORPIOMON_ANIM_INDEX ,DMALL_SKULL_BALUCHIMON_ANIM_INDEX ,DMALL_SKULL_GREYMON_ANIM_INDEX
            },
        },
        // Name: Garudamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_HOUOUMON_ANIM_INDEX
            },
        },
        // Name: Garudamon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_HOUOUMON_X_ANIM_INDEX ,DMALL_TIGER_VESPAMON_ANIM_INDEX ,DMALL_GAIOUMON_ANIM_INDEX ,DMALL_HOLYDRAMON_X_ANIM_INDEX ,DMALL_EBEMON_X_ANIM_INDEX
            },
        },
        // Name: Garurumon (Black)
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_WERE_GARURUMON_BLACK_ANIM_INDEX
            },
        },
        // Name: Garurumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_CHIMAIRAMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_ANIM_INDEX
            },
        },
        // Name: Gawappamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_SHAWUJINMON_ANIM_INDEX
            },
        },
        // Name: Gazimon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_HANUMON_ANIM_INDEX ,DMALL_LEOMON_ANIM_INDEX
            },
        },
        // Name: Gazimon X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_BITMON_ANIM_INDEX ,DMALL_CYCLOMON_ANIM_INDEX ,DMALL_DARK_TYRANOMON_ANIM_INDEX ,DMALL_DELTAMON_ANIM_INDEX ,DMALL_DEVIDRAMON_ANIM_INDEX ,DMALL_DEVIMON_ANIM_INDEX ,DMALL_DOBERMON_ANIM_INDEX ,DMALL_DORUGAMON_ANIM_INDEX ,DMALL_GALGOMON_ANIM_INDEX ,DMALL_GAOGAMON_ANIM_INDEX ,DMALL_GARGOMON_ANIM_INDEX ,DMALL_GARURUMON_ANIM_INDEX ,DMALL_GRYZMON_ANIM_INDEX ,DMALL_LEOMON_ANIM_INDEX ,DMALL_LYNXMON_ANIM_INDEX
            },
        },
        // Name: Gekkomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ARMA_LIZAMON_ANIM_INDEX
            },
        },
        // Name: Gekomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_TONOSAMA_GEKOMON_ANIM_INDEX
            },
        },
        // Name: Geo Greymon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_RIZE_GREYMON_ANIM_INDEX
            },
        },
        // Name: Gerbemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_BANCHO_LEOMON_ANIM_INDEX ,DMALL_DARKDRAMON_ANIM_INDEX ,DMALL_DEMON_ANIM_INDEX ,DMALL_HYDRAMON_ANIM_INDEX ,DMALL_METAL_ETEMON_ANIM_INDEX ,DMALL_MIRAGE_GAOGAMON_ANIM_INDEX ,DMALL_OURYUMON_ANIM_INDEX ,DMALL_PIEMON_ANIM_INDEX ,DMALL_PINOCHIMON_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX ,DMALL_PUKUMON_ANIM_INDEX ,DMALL_RAFFLESIMON_ANIM_INDEX ,DMALL_ROSEMON_ANIM_INDEX ,DMALL_SERAPHIMON_ANIM_INDEX ,DMALL_SHINE_GREYMON_ANIM_INDEX
            },
        },
        // Name: Geremon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 9,
            .animation_indices = {
                DMALL_BLACK_KING_NUMEMON_ANIM_INDEX ,DMALL_CATCH_MAMEMON_ANIM_INDEX ,DMALL_ETEMON_ANIM_INDEX ,DMALL_FANTOMON_ANIM_INDEX ,DMALL_METAL_MAMEMON_ANIM_INDEX ,DMALL_MONZAEMON_ANIM_INDEX ,DMALL_SUPERSTARMON_ANIM_INDEX ,DMALL_VADEMON_ANIM_INDEX ,DMALL_WARU_MONZAEMON_ANIM_INDEX
            },
        },
        // Name: Gesomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MARIN_DEVIMON_ANIM_INDEX
            },
        },
        // Name: Ghilliedhumon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_CANNONDRAMON_ANIM_INDEX
            },
        },
        // Name: Ghostmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_BAKEMON_ANIM_INDEX
            },
        },
        // Name: Gigadramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_BLACK_SAINT_GALGOMON_ANIM_INDEX ,DMALL_CHAOSDRAMON_ANIM_INDEX ,DMALL_DARKDRAMON_ANIM_INDEX ,DMALL_DIABLOMON_ANIM_INDEX ,DMALL_DORUGORAMON_ANIM_INDEX ,DMALL_GAIOUMON_ANIM_INDEX ,DMALL_GIGA_SEADRAMON_ANIM_INDEX ,DMALL_GODDRAMON_ANIM_INDEX ,DMALL_GRAND_LOCOMON_ANIM_INDEX ,DMALL_GUNDRAMON_ANIM_INDEX ,DMALL_HERAKLE_KABUTERIMON_ANIM_INDEX ,DMALL_HI_ANDROMON_ANIM_INDEX ,DMALL_MEGIDRAMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_BLACK_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX
            },
        },
        // Name: Giga Seadramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_LEVIAMON_X_ANIM_INDEX ,DMALL_BARBAMON_X_ANIM_INDEX
            },
        },
        // Name: Gigimon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GUILMON_ANIM_INDEX
            },
        },
        // Name: Ginkakumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_ANDIRAMON_DEVA_ANIM_INDEX ,DMALL_PANDAMON_ANIM_INDEX
            },
        },
        // Name: Ginryumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_HISYARYUMON_ANIM_INDEX ,DMALL_HISYARYUMON_ANIM_INDEX ,DMALL_ANOMALOCARIMON_X_ANIM_INDEX ,DMALL_GRADEMON_ANIM_INDEX ,DMALL_MAMEMON_X_ANIM_INDEX
            },
        },
        // Name: Giromon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GOKUMON_ANIM_INDEX
            },
        },
        // Name: Gizamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_DEVIDRAMON_ANIM_INDEX ,DMALL_TUSKMON_ANIM_INDEX ,DMALL_FLYMON_ANIM_INDEX ,DMALL_DELTAMON_ANIM_INDEX ,DMALL_RAREMON_ANIM_INDEX
            },
        },
        // Name: Goddramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Goddramon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_EXAMON_X_ANIM_INDEX ,DMALL_JESMON_X_ANIM_INDEX
            },
        },
        // Name: Gogmamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_ANCIENT_SPHINXMON_ANIM_INDEX ,DMALL_DINOREXMON_ANIM_INDEX ,DMALL_HOLYDRAMON_ANIM_INDEX ,DMALL_MIRAGE_GAOGAMON_ANIM_INDEX
            },
        },
        // Name: Gokimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 10,
            .animation_indices = {
                DMALL_ARCHNEMON_ANIM_INDEX ,DMALL_ATLUR_KABUTERIMON_BLUE_ANIM_INDEX ,DMALL_GERBEMON_ANIM_INDEX ,DMALL_JEWELBEEMON_ANIM_INDEX ,DMALL_OKUWAMON_ANIM_INDEX ,DMALL_OROCHIMON_ANIM_INDEX ,DMALL_PAILDRAMON_ANIM_INDEX ,DMALL_SCORPIOMON_ANIM_INDEX ,DMALL_TONOSAMA_GEKOMON_ANIM_INDEX ,DMALL_VAMDEMON_ANIM_INDEX
            },
        },
        // Name: Gokumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Gold Numemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_BLACK_KING_NUMEMON_ANIM_INDEX ,DMALL_MONZAEMON_ANIM_INDEX ,DMALL_VADEMON_ANIM_INDEX ,DMALL_WARU_MONZAEMON_ANIM_INDEX ,DMALL_WARU_SEADRAMON_ANIM_INDEX
            },
        },
        // Name: Gold V-dramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_MEGA_SEADRAMON_ANIM_INDEX ,DMALL_METAL_GREYMON_ANIM_INDEX
            },
        },
        // Name: Golemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_GIROMON_ANIM_INDEX ,DMALL_GOGMAMON_ANIM_INDEX ,DMALL_INSEKIMON_ANIM_INDEX ,DMALL_JYAGAMON_ANIM_INDEX ,DMALL_KNIGHTMON_ANIM_INDEX ,DMALL_LADY_DEVIMON_ANIM_INDEX ,DMALL_MACH_GAOGAMON_ANIM_INDEX ,DMALL_MAMMON_ANIM_INDEX ,DMALL_METAL_GREYMON_ANIM_INDEX ,DMALL_METAL_GREYMON_VIRUS_ANIM_INDEX ,DMALL_METAL_TYRANOMON_ANIM_INDEX ,DMALL_OROCHIMON_ANIM_INDEX ,DMALL_PANDAMON_ANIM_INDEX ,DMALL_PICCOLOMON_ANIM_INDEX
            },
        },
        // Name: Gomamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_IKKAKUMON_ANIM_INDEX
            },
        },
        // Name: Gomamon X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_MANTARAYMON_X_ANIM_INDEX ,DMALL_KUWAGAMON_X_ANIM_INDEX ,DMALL_ALLOMON_X_ANIM_INDEX
            },
        },
        // Name: Goromon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_SUNARIZAMON_ANIM_INDEX
            },
        },
        // Name: Gottsumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_GOLEMON_ANIM_INDEX ,DMALL_ICEMON_ANIM_INDEX ,DMALL_MONOCHROMON_ANIM_INDEX
            },
        },
        // Name: Grace Novamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Grademon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 11,
            .animation_indices = {
                DMALL_ALPHAMON_ANIM_INDEX ,DMALL_JUSTIMON_X_ANIM_INDEX ,DMALL_ALPHAMON_ANIM_INDEX ,DMALL_HOUOUMON_X_ANIM_INDEX ,DMALL_GAIOUMON_ANIM_INDEX ,DMALL_EBEMON_X_ANIM_INDEX ,DMALL_NOBLE_PUMPMON_ANIM_INDEX ,DMALL_GAIOUMON_ANIM_INDEX ,DMALL_GODDRAMON_X_ANIM_INDEX ,DMALL_OURYUMON_ANIM_INDEX ,DMALL_GAIOUMON_ANIM_INDEX
            },
        },
        // Name: Grand Dracumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Grandis Kuwagamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_LEVIAMON_X_ANIM_INDEX ,DMALL_BARBAMON_X_ANIM_INDEX
            },
        },
        // Name: Grand Locomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Grappu Leomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_HEAVY_LEOMON_ANIM_INDEX ,DMALL_MARSMON_ANIM_INDEX ,DMALL_SABER_LEOMON_ANIM_INDEX
            },
        },
        // Name: Great King Scumon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_KING_ETEMON_ANIM_INDEX ,DMALL_METAL_ETEMON_ANIM_INDEX
            },
        },
        // Name: Greymon (2010)
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_CHIMAIRAMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_DORUGUREMON_ANIM_INDEX ,DMALL_KNIGHTMON_ANIM_INDEX ,DMALL_MAJIRAMON_ANIM_INDEX ,DMALL_MAMEMON_ANIM_INDEX ,DMALL_MEGADRAMON_ANIM_INDEX ,DMALL_MEGALO_GROWMON_ANIM_INDEX ,DMALL_METAL_GREYMON_ANIM_INDEX ,DMALL_METAL_GREYMON_VIRUS_ANIM_INDEX ,DMALL_OROCHIMON_ANIM_INDEX ,DMALL_PAILDRAMON_ANIM_INDEX ,DMALL_RIZE_GREYMON_ANIM_INDEX ,DMALL_SKULL_GREYMON_ANIM_INDEX
            },
        },
        // Name: Greymon (Blue)
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_METAL_GREYMON_VIRUS_ANIM_INDEX
            },
        },
        // Name: Greymon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_METAL_GREYMON_VIRUS_ANIM_INDEX
            },
        },
        // Name: Greymon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_CHIMAIRAMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_DAGOMON_ANIM_INDEX ,DMALL_DORUGUREMON_ANIM_INDEX ,DMALL_KNIGHTMON_ANIM_INDEX ,DMALL_MAJIRAMON_ANIM_INDEX ,DMALL_MAMEMON_ANIM_INDEX ,DMALL_MASTER_TYRANOMON_ANIM_INDEX ,DMALL_MEGADRAMON_ANIM_INDEX ,DMALL_MEGALO_GROWMON_ANIM_INDEX ,DMALL_METAL_GREYMON_ANIM_INDEX ,DMALL_METAL_GREYMON_VIRUS_ANIM_INDEX ,DMALL_OROCHIMON_ANIM_INDEX ,DMALL_PAILDRAMON_ANIM_INDEX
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
        // Name: Growmon (Orange)
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MEGALO_GROWMON_ORANGE_ANIM_INDEX
            },
        },
        // Name: Growmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_MEGALO_GROWMON_ANIM_INDEX ,DMALL_SKULL_GREYMON_ANIM_INDEX
            },
        },
        // Name: Growmon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_MEGALO_GROWMON_X_ANIM_INDEX ,DMALL_CHO_HAKKAIMON_ANIM_INDEX ,DMALL_METAL_TYRANOMON_X_ANIM_INDEX ,DMALL_YATAGARAMON_ANIM_INDEX
            },
        },
        // Name: Gryzmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GRAPPU_LEOMON_ANIM_INDEX
            },
        },
        // Name: Guardromon (Gold)
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_ANDROMON_ANIM_INDEX ,DMALL_CANNONBEEMON_ANIM_INDEX ,DMALL_DURAMON_ANIM_INDEX ,DMALL_GRADEMON_ANIM_INDEX ,DMALL_METAL_MAMEMON_ANIM_INDEX ,DMALL_NANOMON_ANIM_INDEX
            },
        },
        // Name: Guardromon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ANDROMON_ANIM_INDEX
            },
        },
        // Name: Guilmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_BLACK_GROWMON_ANIM_INDEX ,DMALL_GROWMON_ANIM_INDEX
            },
        },
        // Name: Guilmon X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_BLACK_GROWMON_ANIM_INDEX ,DMALL_CENTALMON_ANIM_INDEX ,DMALL_CYCLOMON_ANIM_INDEX ,DMALL_DARK_TYRANOMON_ANIM_INDEX ,DMALL_DEATH_X_DORUGAMON_ANIM_INDEX ,DMALL_EBIDRAMON_ANIM_INDEX ,DMALL_GEO_GREYMON_ANIM_INDEX ,DMALL_GESOMON_ANIM_INDEX ,DMALL_GINRYUMON_ANIM_INDEX ,DMALL_GREYMON_BLUE_ANIM_INDEX ,DMALL_GROWMON_ANIM_INDEX ,DMALL_GROWMON_ORANGE_ANIM_INDEX ,DMALL_FLA_WIZARMON_ANIM_INDEX ,DMALL_FLYMON_ANIM_INDEX ,DMALL_KYUBIMON_ANIM_INDEX
            },
        },
        // Name: Gumdramon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ARRESTERDRAMON_ANIM_INDEX
            },
        },
        // Name: Gummymon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_TERRIERMON_ANIM_INDEX ,DMALL_TERRIERMON_X_ANIM_INDEX ,DMALL_PALMON_X_ANIM_INDEX ,DMALL_DORUMON_ANIM_INDEX ,DMALL_BLUCOMON_ANIM_INDEX ,DMALL_JAZAMON_ANIM_INDEX
            },
        },
        // Name: Gundramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Gururumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 10,
            .animation_indices = {
                DMALL_ASTAMON_ANIM_INDEX ,DMALL_BLACK_MEGALO_GROWMON_ANIM_INDEX ,DMALL_BLUE_MERAMON_ANIM_INDEX ,DMALL_HOLY_ANGEMON_ANIM_INDEX ,DMALL_MACH_GAOGAMON_ANIM_INDEX ,DMALL_MAMMON_ANIM_INDEX ,DMALL_OKUWAMON_ANIM_INDEX ,DMALL_TRICERAMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_BLACK_ANIM_INDEX
            },
        },
        // Name: Gusokumon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_AEGISDRAMON_ANIM_INDEX ,DMALL_ANCIENT_MERMAIMON_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX ,DMALL_PLESIOMON_ANIM_INDEX ,DMALL_REGALECUSMON_ANIM_INDEX
            },
        },
        // Name: Gyukimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_OURYUMON_ANIM_INDEX
            },
        },
        // Name: Hackmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_ARRESTERDRAMON_ANIM_INDEX ,DMALL_GEO_GREYMON_ANIM_INDEX ,DMALL_GEREMON_ANIM_INDEX ,DMALL_GOLD_V_DRAMON_ANIM_INDEX ,DMALL_GREYMON_ANIM_INDEX ,DMALL_GROWMON_ANIM_INDEX ,DMALL_GURURUMON_ANIM_INDEX ,DMALL_LEOMON_ANIM_INDEX ,DMALL_MONOCHROMON_ANIM_INDEX ,DMALL_NUMEMON_ANIM_INDEX ,DMALL_PLATINUM_SCUMON_ANIM_INDEX ,DMALL_RED_V_DRAMON_ANIM_INDEX ,DMALL_SCUMON_ANIM_INDEX ,DMALL_TAILMON_ANIM_INDEX ,DMALL_TARGETMON_ANIM_INDEX
            },
        },
        // Name: Hagurumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GUARDROMON_ANIM_INDEX
            },
        },
        // Name: Hangyomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 11,
            .animation_indices = {
                DMALL_ANCIENT_MERMAIMON_ANIM_INDEX ,DMALL_BOLTMON_ANIM_INDEX ,DMALL_CTHYLLAMON_ANIM_INDEX ,DMALL_GRIFFOMON_ANIM_INDEX ,DMALL_MARIN_ANGEMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX ,DMALL_PLESIOMON_ANIM_INDEX ,DMALL_PUKUMON_ANIM_INDEX ,DMALL_SABER_LEOMON_ANIM_INDEX ,DMALL_VIKEMON_ANIM_INDEX
            },
        },
        // Name: Hanumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ANDIRAMON_DEVA_ANIM_INDEX ,DMALL_ANDROMON_ANIM_INDEX ,DMALL_ANGEWOMON_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_BAALMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_DURAMON_ANIM_INDEX ,DMALL_GARUDAMON_ANIM_INDEX ,DMALL_HANGYOMON_ANIM_INDEX ,DMALL_HOLY_ANGEMON_ANIM_INDEX ,DMALL_JYAGAMON_ANIM_INDEX ,DMALL_KYUKIMON_ANIM_INDEX ,DMALL_MAMMON_ANIM_INDEX
            },
        },
        // Name: Hawkmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_AQUILAMON_ANIM_INDEX ,DMALL_ORCAMON_ANIM_INDEX
            },
        },
        // Name: Heavy Leomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Heavy Metaldramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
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
        // Name: Herakle Kabuterimon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Herissmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_FILMON_ANIM_INDEX ,DMALL_SANGLOUPMON_ANIM_INDEX ,DMALL_TYRANOMON_X_ANIM_INDEX ,DMALL_DAMEMON_ANIM_INDEX
            },
        },
        // Name: Hexeblaumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_MAGNAMON_X_ANIM_INDEX ,DMALL_GANKOOMON_X_ANIM_INDEX ,DMALL_CRANIUMMON_X_ANIM_INDEX ,DMALL_ULFORCE_V_DRAMON_X_ANIM_INDEX ,DMALL_DUFTMON_X_ANIM_INDEX ,DMALL_JESMON_X_ANIM_INDEX
            },
        },
        // Name: Hi Andromon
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
                DMALL_OURYUMON_ANIM_INDEX
            },
        },
        // Name: Hiyarimon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_BEARMON_ANIM_INDEX ,DMALL_BLUCOMON_ANIM_INDEX ,DMALL_PENMON_ANIM_INDEX
            },
        },
        // Name: Holy Angemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_GODDRAMON_ANIM_INDEX ,DMALL_SERAPHIMON_ANIM_INDEX
            },
        },
        // Name: Holy Digitamamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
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
        // Name: Holydramon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_MAGNAMON_X_ANIM_INDEX ,DMALL_LORD_KNIGHTMON_X_ANIM_INDEX ,DMALL_ULFORCE_V_DRAMON_X_ANIM_INDEX ,DMALL_SLEIPMON_X_ANIM_INDEX
            },
        },
        // Name: Honeybeemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ARCHNEMON_ANIM_INDEX
            },
        },
        // Name: Hookmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 11,
            .animation_indices = {
                DMALL_GRAPPU_LEOMON_ANIM_INDEX ,DMALL_INSEKIMON_ANIM_INDEX ,DMALL_MAJIRAMON_ANIM_INDEX ,DMALL_MERMAIMON_ANIM_INDEX ,DMALL_METAL_MAMEMON_ANIM_INDEX ,DMALL_PIRANIMON_ANIM_INDEX ,DMALL_SHAWUJINMON_ANIM_INDEX ,DMALL_SIRENMON_ANIM_INDEX ,DMALL_TONOSAMA_GEKOMON_ANIM_INDEX ,DMALL_WARU_SEADRAMON_ANIM_INDEX ,DMALL_ZUDOMON_ANIM_INDEX
            },
        },
        // Name: Hopmon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_GABUMON_ANIM_INDEX ,DMALL_JAZAMON_ANIM_INDEX ,DMALL_JUNKMON_ANIM_INDEX ,DMALL_V_MON_ANIM_INDEX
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
        // Name: Hououmon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_DYNASMON_X_ANIM_INDEX ,DMALL_LORD_KNIGHTMON_X_ANIM_INDEX
            },
        },
        // Name: Huanglongmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Huankunmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_XIANGPENGMON_ANIM_INDEX
            },
        },
        // Name: Hydramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Hyokomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_BIRDRAMON_ANIM_INDEX ,DMALL_DINOHUMON_ANIM_INDEX ,DMALL_KABUTERIMON_ANIM_INDEX
            },
        },
        // Name: Hyougamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_BLACK_MEGALO_GROWMON_ANIM_INDEX ,DMALL_BLUE_MERAMON_ANIM_INDEX ,DMALL_CRYS_PALEDRAMON_ANIM_INDEX ,DMALL_ETEMON_ANIM_INDEX ,DMALL_FANTOMON_ANIM_INDEX ,DMALL_FROZOMON_ANIM_INDEX ,DMALL_GIGADRAMON_ANIM_INDEX ,DMALL_HANGYOMON_ANIM_INDEX ,DMALL_MAMMON_ANIM_INDEX ,DMALL_PANJYAMON_ANIM_INDEX ,DMALL_TEKKAMON_ANIM_INDEX ,DMALL_VAMDEMON_ANIM_INDEX ,DMALL_WARU_MONZAEMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_ANIM_INDEX ,DMALL_ZUDOMON_ANIM_INDEX
            },
        },
        // Name: Ice Devimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_ARKADIMON_PERFECT_ANIM_INDEX ,DMALL_BAALMON_ANIM_INDEX ,DMALL_BLUE_MERAMON_ANIM_INDEX ,DMALL_CATURAMON_ANIM_INDEX ,DMALL_CRESCEMON_ANIM_INDEX ,DMALL_DAGOMON_ANIM_INDEX ,DMALL_GIGADRAMON_ANIM_INDEX ,DMALL_JYUREIMON_ANIM_INDEX ,DMALL_LADY_DEVIMON_ANIM_INDEX ,DMALL_MARIN_DEVIMON_ANIM_INDEX ,DMALL_NEO_DEVIMON_ANIM_INDEX ,DMALL_PANJYAMON_ANIM_INDEX ,DMALL_SHAWUJINMON_ANIM_INDEX ,DMALL_SILPHYMON_ANIM_INDEX ,DMALL_SKULL_BALUCHIMON_ANIM_INDEX
            },
        },
        // Name: Icemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_ASTAMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_BLUE_MERAMON_ANIM_INDEX ,DMALL_CRESCEMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_ETEMON_ANIM_INDEX ,DMALL_HANGYOMON_ANIM_INDEX ,DMALL_INSEKIMON_ANIM_INDEX ,DMALL_MAMEMON_ANIM_INDEX ,DMALL_MAMMON_ANIM_INDEX ,DMALL_NANOMON_ANIM_INDEX ,DMALL_PANJYAMON_ANIM_INDEX ,DMALL_VADEMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_ANIM_INDEX ,DMALL_ZUDOMON_ANIM_INDEX
            },
        },
        // Name: Igamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ANDROMON_ANIM_INDEX ,DMALL_ANGEWOMON_ANIM_INDEX ,DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_BEOWOLFMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_DAGOMON_ANIM_INDEX ,DMALL_DARK_KNIGHTMON_ANIM_INDEX ,DMALL_DURAMON_ANIM_INDEX ,DMALL_FANTOMON_ANIM_INDEX ,DMALL_GARUDAMON_ANIM_INDEX ,DMALL_GERBEMON_ANIM_INDEX ,DMALL_GIROMON_ANIM_INDEX
            },
        },
        // Name: Ikkakumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ZUDOMON_ANIM_INDEX
            },
        },
        // Name: Imperialdramon Dragon Mode
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Imperialdramon Fighter Mode (Black)
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Imperialdramon Fighter Mode
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Imperialdramon Paladin Mode
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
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
                DMALL_MERAMON_ANIM_INDEX ,DMALL_PUNKMON_ANIM_INDEX ,DMALL_WIZARMON_ANIM_INDEX
            },
        },
        // Name: Impmon X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_OGREMON_X_ANIM_INDEX ,DMALL_SEADRAMON_X_ANIM_INDEX ,DMALL_NUMEMON_X_ANIM_INDEX ,DMALL_ALLOMON_X_ANIM_INDEX
            },
        },
        // Name: Infermon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DIABLOMON_ANIM_INDEX
            },
        },
        // Name: Insekimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_BOLTMON_ANIM_INDEX ,DMALL_CHERUBIMON_VIRTUE_ANIM_INDEX ,DMALL_CRANIUMMON_ANIM_INDEX ,DMALL_DIANAMON_ANIM_INDEX ,DMALL_METAL_ETEMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX
            },
        },
        // Name: Jazamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_JAZARDMON_ANIM_INDEX ,DMALL_PTERANOMON_X_ANIM_INDEX ,DMALL_OMEKAMON_ANIM_INDEX ,DMALL_PEGASMON_X_ANIM_INDEX ,DMALL_JAZARDMON_ANIM_INDEX ,DMALL_TYLOMON_X_ANIM_INDEX
            },
        },
        // Name: Jazardmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_JAZARICHMON_ANIM_INDEX ,DMALL_ANGEWOMON_X_ANIM_INDEX ,DMALL_ANOMALOCARIMON_X_ANIM_INDEX ,DMALL_GARUDAMON_X_ANIM_INDEX ,DMALL_CANNONBEEMON_ANIM_INDEX ,DMALL_JAZARICHMON_ANIM_INDEX ,DMALL_PUMPMON_ANIM_INDEX
            },
        },
        // Name: Jazarichmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 9,
            .animation_indices = {
                DMALL_METALLICDRAMON_ANIM_INDEX ,DMALL_RAPIDMON_X_ANIM_INDEX ,DMALL_HOUOUMON_X_ANIM_INDEX ,DMALL_TIGER_VESPAMON_ANIM_INDEX ,DMALL_EBEMON_X_ANIM_INDEX ,DMALL_METALLICDRAMON_ANIM_INDEX ,DMALL_OFANIMON_X_ANIM_INDEX ,DMALL_PLESIOMON_X_ANIM_INDEX ,DMALL_CHERUBIMON_VIRTUE_X_ANIM_INDEX
            },
        },
        // Name: Jellymon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_EBIDRAMON_ANIM_INDEX ,DMALL_GESOMON_ANIM_INDEX ,DMALL_IKKAKUMON_ANIM_INDEX ,DMALL_RUKAMON_ANIM_INDEX ,DMALL_SEADRAMON_ANIM_INDEX ,DMALL_TOBIUMON_ANIM_INDEX
            },
        },
        // Name: Jesmon GX
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Jesmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Jesmon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ALPHAMON_ANIM_INDEX
            },
        },
        // Name: Jewelbeemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_BANCHO_STINGMON_ANIM_INDEX
            },
        },
        // Name: Junkmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_KOMONDOMON_ANIM_INDEX ,DMALL_RAREMON_ANIM_INDEX
            },
        },
        // Name: Junomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Jupitermon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Justimon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_GANKOOMON_X_ANIM_INDEX ,DMALL_LORD_KNIGHTMON_X_ANIM_INDEX
            },
        },
        // Name: Jyagamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Jyarimon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GIGIMON_ANIM_INDEX
            },
        },
        // Name: Jyureimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_DEATHMON_ANIM_INDEX ,DMALL_PINOCHIMON_ANIM_INDEX
            },
        },
        // Name: Kabuterimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_ATLUR_KABUTERIMON_BLUE_ANIM_INDEX ,DMALL_ATLUR_KABUTERIMON_RED_ANIM_INDEX ,DMALL_CHIMAIRAMON_ANIM_INDEX
            },
        },
        // Name: Kaiser Greymon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Kaiser Leomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_CHERUBIMON_VICE_X_ANIM_INDEX ,DMALL_DINOREXMON_ANIM_INDEX ,DMALL_RAIHIMON_ANIM_INDEX ,DMALL_BAGRAMON_ANIM_INDEX ,DMALL_BEEL_STARMON_X_ANIM_INDEX
            },
        },
        // Name: Kakkinmon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_LUDOMON_ANIM_INDEX
            },
        },
        // Name: Kamemon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GAWAPPAMON_ANIM_INDEX
            },
        },
        // Name: Karatuki Numemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_BLACK_KING_NUMEMON_ANIM_INDEX ,DMALL_DIGITAMAMON_ANIM_INDEX ,DMALL_MACH_GAOGAMON_ANIM_INDEX ,DMALL_MAJIRAMON_ANIM_INDEX ,DMALL_MAMMON_ANIM_INDEX ,DMALL_MEGA_SEADRAMON_ANIM_INDEX ,DMALL_MERMAIMON_ANIM_INDEX ,DMALL_MONZAEMON_ANIM_INDEX ,DMALL_OROCHIMON_ANIM_INDEX ,DMALL_PANDAMON_ANIM_INDEX ,DMALL_PIRANIMON_ANIM_INDEX ,DMALL_RIZE_GREYMON_ANIM_INDEX ,DMALL_SHAWUJINMON_ANIM_INDEX ,DMALL_SIRENMON_ANIM_INDEX ,DMALL_TEKKAMON_ANIM_INDEX
            },
        },
        // Name: Kazuchimon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Keemon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_YARMON_ANIM_INDEX
            },
        },
        // Name: Keramon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_CHRYSALIMON_ANIM_INDEX
            },
        },
        // Name: Keramon X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DIABLOMON_X_ANIM_INDEX
            },
        },
        // Name: Ketomon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_HOPMON_ANIM_INDEX
            },
        },
        // Name: King Etemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Kiwimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_BLOSSOMON_ANIM_INDEX ,DMALL_SIRENMON_ANIM_INDEX
            },
        },
        // Name: Knightmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DUFTMON_ANIM_INDEX
            },
        },
        // Name: Kodokugumon Baby
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Koemon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 10,
            .animation_indices = {
                DMALL_GREYMON_ANIM_INDEX ,DMALL_HANUMON_ANIM_INDEX ,DMALL_HOOKMON_ANIM_INDEX ,DMALL_IGAMON_ANIM_INDEX ,DMALL_KIWIMON_ANIM_INDEX ,DMALL_KOUGAMON_ANIM_INDEX ,DMALL_SHEEPMON_ANIM_INDEX ,DMALL_SHELLMON_ANIM_INDEX ,DMALL_TANKMON_ANIM_INDEX ,DMALL_TUCHIDARUMON_ANIM_INDEX
            },
        },
        // Name: Kokabuterimon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_AQUILAMON_ANIM_INDEX ,DMALL_BLADE_KUWAGAMON_ANIM_INDEX ,DMALL_HANUMON_ANIM_INDEX ,DMALL_KABUTERIMON_ANIM_INDEX ,DMALL_KUWAGAMON_ANIM_INDEX ,DMALL_THUNDERBALLMON_ANIM_INDEX
            },
        },
        // Name: Kokuwamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GUARDROMON_ANIM_INDEX
            },
        },
        // Name: Kokuwamon X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_KUWAGAMON_X_ANIM_INDEX ,DMALL_FILMON_ANIM_INDEX ,DMALL_NUMEMON_X_ANIM_INDEX ,DMALL_VELGRMON_ANIM_INDEX ,DMALL_ALLOMON_X_ANIM_INDEX
            },
        },
        // Name: Komondomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_LOCOMON_ANIM_INDEX ,DMALL_REBELLIMON_ANIM_INDEX ,DMALL_WARU_MONZAEMON_ANIM_INDEX
            },
        },
        // Name: Koromon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_AGUMON_ANIM_INDEX ,DMALL_AGUMON_BLACK_ANIM_INDEX ,DMALL_BETAMON_ANIM_INDEX ,DMALL_YUKI_AGUMON_ANIM_INDEX
            },
        },
        // Name: Kougamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_DEATH_MERAMON_ANIM_INDEX ,DMALL_GIROMON_ANIM_INDEX ,DMALL_JYUREIMON_ANIM_INDEX ,DMALL_LILAMON_ANIM_INDEX ,DMALL_LILIMON_ANIM_INDEX
            },
        },
        // Name: Kozenimon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Kunemon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_FLYMON_ANIM_INDEX
            },
        },
        // Name: Kuramon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_TSUMEMON_ANIM_INDEX ,DMALL_TSUMEMON_ANIM_INDEX
            },
        },
        // Name: Kuwagamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_CHIMAIRAMON_ANIM_INDEX ,DMALL_MEGADRAMON_ANIM_INDEX ,DMALL_METAL_TYRANOMON_ANIM_INDEX ,DMALL_OKUWAMON_ANIM_INDEX
            },
        },
        // Name: Kuwagamon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_OKUWAMON_X_ANIM_INDEX ,DMALL_MAMETYRAMON_ANIM_INDEX ,DMALL_MAMMON_X_ANIM_INDEX
            },
        },
        // Name: Kuzuhamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Kyaromon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_CANDMON_ANIM_INDEX ,DMALL_ELECMON_ANIM_INDEX ,DMALL_IMPMON_ANIM_INDEX ,DMALL_KAMEMON_ANIM_INDEX ,DMALL_PALMON_ANIM_INDEX
            },
        },
        // Name: Kyokyomon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_RYUDAMON_ANIM_INDEX
            },
        },
        // Name: Kyubimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 11,
            .animation_indices = {
                DMALL_BLUE_MERAMON_ANIM_INDEX ,DMALL_CATURAMON_ANIM_INDEX ,DMALL_CHIMAIRAMON_ANIM_INDEX ,DMALL_KYUKIMON_ANIM_INDEX ,DMALL_LADY_DEVIMON_ANIM_INDEX ,DMALL_MEPHISMON_ANIM_INDEX ,DMALL_MONZAEMON_ANIM_INDEX ,DMALL_PANJYAMON_ANIM_INDEX ,DMALL_VAMDEMON_ANIM_INDEX ,DMALL_WARU_MONZAEMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_ANIM_INDEX
            },
        },
        // Name: Kyubimon (Silver)
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_ANDIRAMON_DEVA_ANIM_INDEX ,DMALL_CHIMAIRAMON_ANIM_INDEX ,DMALL_GIGADRAMON_ANIM_INDEX ,DMALL_KYUKIMON_ANIM_INDEX ,DMALL_MEPHISMON_ANIM_INDEX ,DMALL_VAMDEMON_ANIM_INDEX ,DMALL_WARU_MONZAEMON_ANIM_INDEX
            },
        },
        // Name: Kyukimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_BARBAMON_ANIM_INDEX ,DMALL_CRANIUMMON_ANIM_INDEX ,DMALL_GOKUMON_ANIM_INDEX ,DMALL_HOLYDRAMON_ANIM_INDEX ,DMALL_KUZUHAMON_ANIM_INDEX ,DMALL_MITAMAMON_ANIM_INDEX ,DMALL_SAKUYAMON_ANIM_INDEX
            },
        },
        // Name: Labramon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_DOBERMON_ANIM_INDEX ,DMALL_SIESAMON_ANIM_INDEX
            },
        },
        // Name: Lady Devimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_APOCALYMON_ANIM_INDEX ,DMALL_LILITHMON_ANIM_INDEX ,DMALL_MASTEMON_ANIM_INDEX
            },
        },
        // Name: Lady Devimon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_GRANDIS_KUWAGAMON_ANIM_INDEX ,DMALL_ROSEMON_X_ANIM_INDEX ,DMALL_BEEL_STARMON_X_ANIM_INDEX
            },
        },
        // Name: Lalamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_SUNFLOWMON_ANIM_INDEX
            },
        },
        // Name: Lamiamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MEDUSAMON_ANIM_INDEX
            },
        },
        // Name: Lavogaritamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_VOLCANICDRAMON_ANIM_INDEX
            },
        },
        // Name: Lavorvomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_LAVOGARITAMON_ANIM_INDEX
            },
        },
        // Name: Leafmon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MINOMON_ANIM_INDEX
            },
        },
        // Name: Lekismon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_CRESCEMON_ANIM_INDEX
            },
        },
        // Name: Leomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_GRAPPU_LEOMON_ANIM_INDEX ,DMALL_PANJYAMON_ANIM_INDEX
            },
        },
        // Name: Leomon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_CERBERUMON_X_ANIM_INDEX ,DMALL_METAL_GREYMON_X_ANIM_INDEX ,DMALL_METAL_TYRANOMON_X_ANIM_INDEX ,DMALL_YATAGARAMON_ANIM_INDEX
            },
        },
        // Name: Leviamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Leviamon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Lilamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_LOTUSMON_ANIM_INDEX ,DMALL_ROSEMON_ANIM_INDEX
            },
        },
        // Name: Lilimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_BANCHO_LILIMON_ANIM_INDEX ,DMALL_ROSEMON_ANIM_INDEX
            },
        },
        // Name: Lilimon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_RAFFLESIMON_ANIM_INDEX ,DMALL_BEEL_STARMON_X_ANIM_INDEX ,DMALL_VALDURMON_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX
            },
        },
        // Name: Lilithmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Lilithmon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Locomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GRAND_LOCOMON_ANIM_INDEX
            },
        },
        // Name: Lopmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_TURUIEMON_ANIM_INDEX
            },
        },
        // Name: Lopmon X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_WIZARMON_X_ANIM_INDEX ,DMALL_GINRYUMON_ANIM_INDEX ,DMALL_TYLOMON_X_ANIM_INDEX ,DMALL_OMEKAMON_ANIM_INDEX
            },
        },
        // Name: Lord Knightmon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Lotusmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Loudmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_HEAVY_METALDRAMON_ANIM_INDEX
            },
        },
        // Name: Lovely Angemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Lucemon Falldown Mode
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_OGUDOMON_ANIM_INDEX ,DMALL_BEELZEBUMON_X_ANIM_INDEX ,DMALL_WAR_GREYMON_X_ANIM_INDEX ,DMALL_BELIAL_VAMDEMON_ANIM_INDEX ,DMALL_RAFFLESIMON_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX
            },
        },
        // Name: Lucemon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 13,
            .animation_indices = {
                DMALL_ANGEMON_ANIM_INDEX ,DMALL_CHRYSALIMON_ANIM_INDEX ,DMALL_DEVIMON_ANIM_INDEX ,DMALL_GEREMON_ANIM_INDEX ,DMALL_HANUMON_ANIM_INDEX ,DMALL_ICE_DEVIMON_ANIM_INDEX ,DMALL_NUMEMON_ANIM_INDEX ,DMALL_PIDMON_ANIM_INDEX ,DMALL_SCUMON_ANIM_INDEX ,DMALL_TORTAMON_ANIM_INDEX ,DMALL_UNIMON_ANIM_INDEX ,DMALL_V_DRAMON_ANIM_INDEX ,DMALL_WIZARMON_ANIM_INDEX
            },
        },
        // Name: Lucemon Satan Mode
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Lucemon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ludomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_TIA_LUDOMON_ANIM_INDEX
            },
        },
        // Name: Lunamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_LEKISMON_ANIM_INDEX
            },
        },
        // Name: Lynxmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 8,
            .animation_indices = {
                DMALL_BLACK_RAPIDMON_ANIM_INDEX ,DMALL_BLUE_MERAMON_ANIM_INDEX ,DMALL_CATURAMON_ANIM_INDEX ,DMALL_DORUGUREMON_ANIM_INDEX ,DMALL_FLAREMON_ANIM_INDEX ,DMALL_KNIGHTMON_ANIM_INDEX ,DMALL_MONZAEMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_ANIM_INDEX
            },
        },
        // Name: Mach Gaogamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MIRAGE_GAOGAMON_ANIM_INDEX
            },
        },
        // Name: Machmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_LOCOMON_ANIM_INDEX ,DMALL_METAL_MAMEMON_ANIM_INDEX ,DMALL_REBELLIMON_ANIM_INDEX
            },
        },
        // Name: Mad Leomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 12,
            .animation_indices = {
                DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_ASTAMON_ANIM_INDEX ,DMALL_BAALMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_DURAMON_ANIM_INDEX ,DMALL_GRAPPU_LEOMON_ANIM_INDEX ,DMALL_HANGYOMON_ANIM_INDEX ,DMALL_KAISER_LEOMON_ANIM_INDEX ,DMALL_PICCOLOMON_ANIM_INDEX ,DMALL_PUMPMON_ANIM_INDEX ,DMALL_RAIHIMON_ANIM_INDEX ,DMALL_RIZE_GREYMON_ANIM_INDEX
            },
        },
        // Name: Magna Garurumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Magna Kidmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Magnamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_GARUDAMON_ANIM_INDEX ,DMALL_KNIGHTMON_ANIM_INDEX ,DMALL_PAILDRAMON_ANIM_INDEX
            },
        },
        // Name: Magnamon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Majiramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_BEELZEBUMON_ANIM_INDEX ,DMALL_CTHYLLAMON_ANIM_INDEX ,DMALL_DORBICKMON_ANIM_INDEX ,DMALL_DUKEMON_ANIM_INDEX ,DMALL_HOUOUMON_ANIM_INDEX ,DMALL_MEGIDRAMON_ANIM_INDEX ,DMALL_VIKEMON_ANIM_INDEX
            },
        },
        // Name: Mamemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_PRINCE_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Mamemon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 12,
            .animation_indices = {
                DMALL_HOLYDRAMON_X_ANIM_INDEX ,DMALL_JUSTIMON_X_ANIM_INDEX ,DMALL_DINOTIGERMON_ANIM_INDEX ,DMALL_HOLYDRAMON_X_ANIM_INDEX ,DMALL_EBEMON_X_ANIM_INDEX ,DMALL_HEXEBLAUMON_ANIM_INDEX ,DMALL_DINOTIGERMON_ANIM_INDEX ,DMALL_METALLICDRAMON_ANIM_INDEX ,DMALL_HOLYDRAMON_X_ANIM_INDEX ,DMALL_GODDRAMON_X_ANIM_INDEX ,DMALL_DINOTIGERMON_ANIM_INDEX ,DMALL_CHERUBIMON_VIRTUE_X_ANIM_INDEX
            },
        },
        // Name: Mametyramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 8,
            .animation_indices = {
                DMALL_PRINCE_MAMEMON_X_ANIM_INDEX ,DMALL_BLACK_WAR_GREYMON_X_ANIM_INDEX ,DMALL_METAL_PIRANIMON_ANIM_INDEX ,DMALL_BAGRAMON_ANIM_INDEX ,DMALL_RAIHIMON_ANIM_INDEX ,DMALL_CHAOSDRAMON_X_ANIM_INDEX ,DMALL_RASENMON_FURY_MODE_ANIM_INDEX ,DMALL_ROSEMON_X_ANIM_INDEX
            },
        },
        // Name: Mammon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_SKULL_MAMMON_ANIM_INDEX
            },
        },
        // Name: Mammon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_GRANDIS_KUWAGAMON_ANIM_INDEX ,DMALL_SKULL_MAMMON_X_ANIM_INDEX ,DMALL_BEEL_STARMON_X_ANIM_INDEX ,DMALL_ROSEMON_X_ANIM_INDEX
            },
        },
        // Name: Mantaraymon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_LADY_DEVIMON_X_ANIM_INDEX ,DMALL_MAMETYRAMON_ANIM_INDEX ,DMALL_OKUWAMON_X_ANIM_INDEX
            },
        },
        // Name: Manticoremon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_BRYWELUDRAMON_ANIM_INDEX ,DMALL_DEATHMON_BLACK_ANIM_INDEX ,DMALL_DUKEMON_ANIM_INDEX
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
        // Name: Marin Bullmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Marin Chimairamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 9,
            .animation_indices = {
                DMALL_ANCIENT_MEGATHERIUMON_ANIM_INDEX ,DMALL_GIGA_SEADRAMON_ANIM_INDEX ,DMALL_MARIN_ANGEMON_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX ,DMALL_MUGENDRAMON_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX ,DMALL_PLESIOMON_ANIM_INDEX ,DMALL_REGALECUSMON_ANIM_INDEX ,DMALL_VIKEMON_ANIM_INDEX
            },
        },
        // Name: Marin Devimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_ANCIENT_MERMAIMON_ANIM_INDEX ,DMALL_ANCIENT_MEGATHERIUMON_ANIM_INDEX ,DMALL_CTHYLLAMON_ANIM_INDEX ,DMALL_DARKDRAMON_ANIM_INDEX ,DMALL_DEMON_ANIM_INDEX ,DMALL_DIABLOMON_ANIM_INDEX ,DMALL_LEVIAMON_ANIM_INDEX ,DMALL_LILITHMON_ANIM_INDEX ,DMALL_MARIN_ANGEMON_ANIM_INDEX ,DMALL_METAL_ETEMON_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX ,DMALL_MUGENDRAMON_ANIM_INDEX ,DMALL_PIEMON_ANIM_INDEX ,DMALL_PINOCHIMON_ANIM_INDEX ,DMALL_PLESIOMON_ANIM_INDEX
            },
        },
        // Name: Marsmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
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
        // Name: Master Tyranomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 13,
            .animation_indices = {
                DMALL_CANNONDRAMON_ANIM_INDEX ,DMALL_CHAOSDRAMON_ANIM_INDEX ,DMALL_DORBICKMON_ANIM_INDEX ,DMALL_GAIOUMON_ANIM_INDEX ,DMALL_GODDRAMON_ANIM_INDEX ,DMALL_MARSMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_OMEGAMON_ANIM_INDEX ,DMALL_RUST_TYRANOMON_ANIM_INDEX ,DMALL_SHINE_GREYMON_ANIM_INDEX ,DMALL_SKULL_MAMMON_ANIM_INDEX ,DMALL_VOLCANICDRAMON_ANIM_INDEX ,DMALL_WAR_GREYMON_ANIM_INDEX
            },
        },
        // Name: Mechanorimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ANDROMON_ANIM_INDEX ,DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_ASTAMON_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_BEOWOLFMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_DAGOMON_ANIM_INDEX ,DMALL_DARK_KNIGHTMON_ANIM_INDEX ,DMALL_ETEMON_ANIM_INDEX ,DMALL_GERBEMON_ANIM_INDEX ,DMALL_FANTOMON_ANIM_INDEX ,DMALL_GIGADRAMON_ANIM_INDEX ,DMALL_GIROMON_ANIM_INDEX ,DMALL_HANGYOMON_ANIM_INDEX
            },
        },
        // Name: Medusamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Megadramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_DEATHMON_ANIM_INDEX ,DMALL_MUGENDRAMON_ANIM_INDEX
            },
        },
        // Name: Megalo Growmon (Orange)
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 14,
            .animation_indices = {
                DMALL_BLACK_WAR_GREYMON_ANIM_INDEX ,DMALL_CHAOS_DUKEMON_ANIM_INDEX ,DMALL_CHAOSDRAMON_ANIM_INDEX ,DMALL_DARKDRAMON_ANIM_INDEX ,DMALL_DEMON_ANIM_INDEX ,DMALL_DINOREXMON_ANIM_INDEX ,DMALL_DUKEMON_ANIM_INDEX ,DMALL_HI_ANDROMON_ANIM_INDEX ,DMALL_MEGIDRAMON_ANIM_INDEX ,DMALL_METAL_PIRANIMON_ANIM_INDEX ,DMALL_MUGENDRAMON_ANIM_INDEX ,DMALL_RUST_TYRANOMON_ANIM_INDEX ,DMALL_SHINE_GREYMON_ANIM_INDEX ,DMALL_WAR_GREYMON_ANIM_INDEX
            },
        },
        // Name: Megalo Growmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_DUKEMON_ANIM_INDEX ,DMALL_MEGIDRAMON_ANIM_INDEX
            },
        },
        // Name: Megalo Growmon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_MEGIDRAMON_X_ANIM_INDEX ,DMALL_CRANIUMMON_X_ANIM_INDEX ,DMALL_JESMON_X_ANIM_INDEX ,DMALL_BELIAL_VAMDEMON_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX
            },
        },
        // Name: Mega Seadramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_METAL_SEADRAMON_ANIM_INDEX
            },
        },
        // Name: Mega Seadramon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_GIGA_SEADRAMON_ANIM_INDEX ,DMALL_CHAOSDRAMON_X_ANIM_INDEX ,DMALL_SKULL_MAMMON_X_ANIM_INDEX
            },
        },
        // Name: Megidramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Megidramon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DUKEMON_X_ANIM_INDEX
            },
        },
        // Name: Meicoomon (Baby)
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Meicoomon (Child)
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MEICOOMON_ANIM_INDEX
            },
        },
        // Name: Meicoomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MEICRACKMON_ANIM_INDEX
            },
        },
        // Name: Meicrackmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_RASIELMON_ANIM_INDEX
            },
        },
        // Name: Meicrackmon Vicious Mode
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_RAGUELMON_ANIM_INDEX
            },
        },
        // Name: Mephismon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_BARBAMON_ANIM_INDEX ,DMALL_DEMON_ANIM_INDEX ,DMALL_GRAND_DRACUMON_ANIM_INDEX ,DMALL_MARSMON_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX ,DMALL_PIEMON_ANIM_INDEX ,DMALL_SAKUYAMON_ANIM_INDEX
            },
        },
        // Name: Mephismon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_CHERUBIMON_VICE_X_ANIM_INDEX ,DMALL_DINOREXMON_ANIM_INDEX ,DMALL_ROSEMON_X_ANIM_INDEX ,DMALL_BEEL_STARMON_X_ANIM_INDEX
            },
        },
        // Name: Meramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DEATH_MERAMON_ANIM_INDEX
            },
        },
        // Name: Meramon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_OMEGA_SHOUTMON_X_ANIM_INDEX ,DMALL_CYBERDRAMON_X_ANIM_INDEX ,DMALL_GARUDAMON_X_ANIM_INDEX ,DMALL_GRADEMON_ANIM_INDEX ,DMALL_MAMEMON_X_ANIM_INDEX
            },
        },
        // Name: Mermaimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 10,
            .animation_indices = {
                DMALL_AEGISDRAMON_ANIM_INDEX ,DMALL_ANCIENT_MEGATHERIUMON_ANIM_INDEX ,DMALL_ANCIENT_MERMAIMON_ANIM_INDEX ,DMALL_DIANAMON_ANIM_INDEX ,DMALL_LEVIAMON_ANIM_INDEX ,DMALL_MARIN_ANGEMON_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX ,DMALL_PLESIOMON_ANIM_INDEX ,DMALL_REGALECUSMON_ANIM_INDEX ,DMALL_VIKEMON_ANIM_INDEX
            },
        },
        // Name: Mervamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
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
        // Name: Metal Fantomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_GOKUMON_ANIM_INDEX ,DMALL_DINOREXMON_ANIM_INDEX ,DMALL_CHAOSDRAMON_X_ANIM_INDEX ,DMALL_SKULL_MAMMON_X_ANIM_INDEX ,DMALL_METAL_PIRANIMON_ANIM_INDEX
            },
        },
        // Name: Metal Garurumon (Black)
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
        // Name: Metal Garurumon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_OMEGAMON_X_ANIM_INDEX
            },
        },
        // Name: Metal Greymon Alterous Mode
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_BLITZ_GREYMON_ANIM_INDEX ,DMALL_MUGENDRAMON_ANIM_INDEX ,DMALL_WAR_GREYMON_ANIM_INDEX
            },
        },
        // Name: Metal Greymon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_BLACK_WAR_GREYMON_ANIM_INDEX ,DMALL_BLITZ_GREYMON_ANIM_INDEX ,DMALL_WAR_GREYMON_ANIM_INDEX
            },
        },
        // Name: Metal Greymon (Virus)
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_BLACK_WAR_GREYMON_ANIM_INDEX ,DMALL_MUGENDRAMON_ANIM_INDEX
            },
        },
        // Name: Metal Greymon (Virus) X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_BLACK_WAR_GREYMON_X_ANIM_INDEX ,DMALL_SKULL_MAMMON_X_ANIM_INDEX ,DMALL_PRINCE_MAMEMON_X_ANIM_INDEX ,DMALL_METAL_PIRANIMON_ANIM_INDEX ,DMALL_CHAOSDRAMON_X_ANIM_INDEX
            },
        },
        // Name: Metal Greymon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_WAR_GREYMON_X_ANIM_INDEX ,DMALL_JESMON_X_ANIM_INDEX ,DMALL_VALDURMON_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX
            },
        },
        // Name: Metallicdramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_MAGNAMON_X_ANIM_INDEX ,DMALL_DYNASMON_X_ANIM_INDEX ,DMALL_CRANIUMMON_X_ANIM_INDEX ,DMALL_EXAMON_X_ANIM_INDEX ,DMALL_ULFORCE_V_DRAMON_X_ANIM_INDEX ,DMALL_SLEIPMON_X_ANIM_INDEX
            },
        },
        // Name: Metallife Kuwagamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_ANCIENT_BEATMON_ANIM_INDEX ,DMALL_GRANDIS_KUWAGAMON_ANIM_INDEX ,DMALL_METAL_ETEMON_ANIM_INDEX ,DMALL_RAIDENMON_ANIM_INDEX ,DMALL_TYRANT_KABUTERIMON_ANIM_INDEX
            },
        },
        // Name: Metal Mamemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MUGENDRAMON_ANIM_INDEX
            },
        },
        // Name: Metal Mamemon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_PRINCE_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Metal Piranimon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_LILITHMON_X_ANIM_INDEX ,DMALL_BELPHEMON_X_ANIM_INDEX ,DMALL_BARBAMON_X_ANIM_INDEX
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
        // Name: Metal Tyranomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_MUGENDRAMON_ANIM_INDEX ,DMALL_RUST_TYRANOMON_ANIM_INDEX
            },
        },
        // Name: Metal Tyranomon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 8,
            .animation_indices = {
                DMALL_BEELZEBUMON_X_ANIM_INDEX ,DMALL_WAR_GREYMON_X_ANIM_INDEX ,DMALL_SLEIPMON_X_ANIM_INDEX ,DMALL_MEGIDRAMON_X_ANIM_INDEX ,DMALL_METAL_GARURUMON_X_ANIM_INDEX ,DMALL_CRANIUMMON_X_ANIM_INDEX ,DMALL_BELIAL_VAMDEMON_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX
            },
        },
        // Name: Mikemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_MAJIRAMON_ANIM_INDEX ,DMALL_ZUDOMON_ANIM_INDEX
            },
        },
        // Name: Millenniumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mimicmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_DURAMON_ANIM_INDEX ,DMALL_MANTICOREMON_ANIM_INDEX
            },
        },
        // Name: Minervamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Minervamon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Minomon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_WORMMON_ANIM_INDEX
            },
        },
        // Name: Mirage Gaogamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mistymon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_BLACK_WAR_GREYMON_ANIM_INDEX ,DMALL_CHAOS_DUKEMON_ANIM_INDEX ,DMALL_CHERUBIMON_VICE_ANIM_INDEX ,DMALL_CRANIUMMON_ANIM_INDEX ,DMALL_MEGIDRAMON_ANIM_INDEX
            },
        },
        // Name: Mitamamon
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
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_TENTOMON_ANIM_INDEX
            },
        },
        // Name: Mojyamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_PICCOLOMON_ANIM_INDEX
            },
        },
        // Name: Mokumon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_PETI_MERAMON_ANIM_INDEX
            },
        },
        // Name: Monarch Lizamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_CHAOSDRAMON_ANIM_INDEX ,DMALL_MUGENDRAMON_ANIM_INDEX
            },
        },
        // Name: Monimon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_HAGURUMON_ANIM_INDEX
            },
        },
        // Name: Monochromon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_CHIMAIRAMON_ANIM_INDEX ,DMALL_MEGADRAMON_ANIM_INDEX ,DMALL_TRICERAMON_ANIM_INDEX ,DMALL_VERMILLIMON_ANIM_INDEX
            },
        },
        // Name: Monochromon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 14,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ANDROMON_ANIM_INDEX ,DMALL_ANGEWOMON_ANIM_INDEX ,DMALL_GARUDAMON_ANIM_INDEX ,DMALL_HISYARYUMON_ANIM_INDEX ,DMALL_JYAGAMON_ANIM_INDEX ,DMALL_MAMETYRAMON_ANIM_INDEX ,DMALL_MEGADRAMON_ANIM_INDEX ,DMALL_METAL_TYRANOMON_ANIM_INDEX ,DMALL_PICCOLOMON_ANIM_INDEX ,DMALL_SKULL_BALUCHIMON_ANIM_INDEX ,DMALL_TONOSAMA_GEKOMON_ANIM_INDEX ,DMALL_TRICERAMON_ANIM_INDEX ,DMALL_VERMILLIMON_ANIM_INDEX
            },
        },
        // Name: Monzaemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_LILITHMON_ANIM_INDEX ,DMALL_SHIN_MONZAEMON_ANIM_INDEX
            },
        },
        // Name: Monzaemon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_CHERUBIMON_VIRTUE_X_ANIM_INDEX ,DMALL_OFANIMON_X_ANIM_INDEX ,DMALL_PLESIOMON_X_ANIM_INDEX ,DMALL_DINOTIGERMON_ANIM_INDEX ,DMALL_HOLYDRAMON_X_ANIM_INDEX ,DMALL_EBEMON_X_ANIM_INDEX
            },
        },
        // Name: Moon Millenniumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Moonmon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_LUNAMON_ANIM_INDEX
            },
        },
        // Name: Mori Shellmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_DIGITAMAMON_ANIM_INDEX ,DMALL_TRICERAMON_ANIM_INDEX ,DMALL_VERMILLIMON_ANIM_INDEX
            },
        },
        // Name: Morphomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_EOSMON_ADULT_ANIM_INDEX
            },
        },
        // Name: Mother D-Reaper
        {
            // Stage: null
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Unknown,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mothmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_ATLUR_KABUTERIMON_RED_ANIM_INDEX ,DMALL_BLOSSOMON_ANIM_INDEX
            },
        },
        // Name: Muchomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_COCKATRIMON_ANIM_INDEX
            },
        },
        // Name: Mugendramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_MILLENNIUMON_ANIM_INDEX ,DMALL_CHAOSDRAMON_ANIM_INDEX
            },
        },
        // Name: Mushmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_RED_VEGIMON_ANIM_INDEX ,DMALL_WOODMON_ANIM_INDEX
            },
        },
        // Name: Nanimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DIGITAMAMON_ANIM_INDEX
            },
        },
        // Name: Nanomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_RAIDENMON_ANIM_INDEX
            },
        },
        // Name: Nefertimon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_MEPHISMON_X_ANIM_INDEX ,DMALL_MAMETYRAMON_ANIM_INDEX ,DMALL_MEGA_SEADRAMON_X_ANIM_INDEX
            },
        },
        // Name: Neo Devimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 9,
            .animation_indices = {
                DMALL_BEELZEBUMON_ANIM_INDEX ,DMALL_BLITZ_GREYMON_ANIM_INDEX ,DMALL_DEATHMON_ANIM_INDEX ,DMALL_DEMON_ANIM_INDEX ,DMALL_LILITHMON_ANIM_INDEX ,DMALL_MEGIDRAMON_ANIM_INDEX ,DMALL_OFANIMON_ANIM_INDEX ,DMALL_SERAPHIMON_ANIM_INDEX ,DMALL_WAR_GREYMON_ANIM_INDEX
            },
        },
        // Name: Nise Drimogemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_ATLUR_KABUTERIMON_BLUE_ANIM_INDEX ,DMALL_DIGITAMAMON_ANIM_INDEX ,DMALL_DORUGUREMON_ANIM_INDEX ,DMALL_INSEKIMON_ANIM_INDEX ,DMALL_VERMILLIMON_ANIM_INDEX
            },
        },
        // Name: Noble Pumpmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_DUKEMON_X_ANIM_INDEX ,DMALL_LORD_KNIGHTMON_X_ANIM_INDEX ,DMALL_OMEGAMON_X_ANIM_INDEX ,DMALL_DUFTMON_X_ANIM_INDEX
            },
        },
        // Name: Numemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_BLACK_KING_NUMEMON_ANIM_INDEX ,DMALL_MONZAEMON_ANIM_INDEX
            },
        },
        // Name: Numemon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 10,
            .animation_indices = {
                DMALL_METAL_GREYMON_VIRUS_X_ANIM_INDEX ,DMALL_OKUWAMON_X_ANIM_INDEX ,DMALL_LADY_DEVIMON_X_ANIM_INDEX ,DMALL_TRICERAMON_X_ANIM_INDEX ,DMALL_VAMDEMON_X_ANIM_INDEX ,DMALL_MEGA_SEADRAMON_X_ANIM_INDEX ,DMALL_MEPHISMON_X_ANIM_INDEX ,DMALL_METAL_FANTOMON_ANIM_INDEX ,DMALL_STIFFILMON_ANIM_INDEX ,DMALL_KAISER_LEOMON_ANIM_INDEX
            },
        },
        // Name: Nyaromon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_PLOTMON_ANIM_INDEX ,DMALL_TINKERMON_ANIM_INDEX
            },
        },
        // Name: Nyokimon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_PYOCOMON_ANIM_INDEX ,DMALL_TANEMON_ANIM_INDEX
            },
        },
        // Name: Oboromon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_OURYUMON_ANIM_INDEX
            },
        },
        // Name: Octmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_ASTAMON_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_BEOWOLFMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_BLOSSOMON_ANIM_INDEX ,DMALL_DAGOMON_ANIM_INDEX ,DMALL_DARK_KNIGHTMON_ANIM_INDEX ,DMALL_DIGITAMAMON_ANIM_INDEX ,DMALL_ETEMON_ANIM_INDEX ,DMALL_FANTOMON_ANIM_INDEX ,DMALL_GERBEMON_ANIM_INDEX ,DMALL_GUSOKUMON_ANIM_INDEX ,DMALL_HANGYOMON_ANIM_INDEX
            },
        },
        // Name: Ofanimon Core
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ofanimon Falldown Mode
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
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
        // Name: Ofanimon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_DUFTMON_X_ANIM_INDEX ,DMALL_SLEIPMON_X_ANIM_INDEX
            },
        },
        // Name: Ogremon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_DIGITAMAMON_ANIM_INDEX ,DMALL_REBELLIMON_ANIM_INDEX
            },
        },
        // Name: Ogremon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_VAMDEMON_X_ANIM_INDEX ,DMALL_MAMMON_X_ANIM_INDEX ,DMALL_METAL_FANTOMON_ANIM_INDEX ,DMALL_MAMETYRAMON_ANIM_INDEX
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
        // Name: Ogudomon X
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
            .num_animation_indices = 14,
            .animation_indices = {
                DMALL_ANCIENT_BEATMON_ANIM_INDEX ,DMALL_BANCHO_STINGMON_ANIM_INDEX ,DMALL_DARKDRAMON_ANIM_INDEX ,DMALL_DIABLOMON_ANIM_INDEX ,DMALL_GRANDIS_KUWAGAMON_ANIM_INDEX ,DMALL_HERAKLE_KABUTERIMON_ANIM_INDEX ,DMALL_HOLYDRAMON_ANIM_INDEX ,DMALL_METAL_ETEMON_ANIM_INDEX ,DMALL_PINOCHIMON_ANIM_INDEX ,DMALL_PUKUMON_ANIM_INDEX ,DMALL_SABER_LEOMON_ANIM_INDEX ,DMALL_TIGER_VESPAMON_ANIM_INDEX ,DMALL_TYRANT_KABUTERIMON_ANIM_INDEX ,DMALL_VENOM_VAMDEMON_ANIM_INDEX
            },
        },
        // Name: Okuwamon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_GRANDIS_KUWAGAMON_ANIM_INDEX ,DMALL_ROSEMON_X_ANIM_INDEX ,DMALL_BEEL_STARMON_X_ANIM_INDEX ,DMALL_SKULL_MAMMON_X_ANIM_INDEX
            },
        },
        // Name: Oleamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_MARSMON_ANIM_INDEX ,DMALL_PLUTOMON_ANIM_INDEX
            },
        },
        // Name: Omegamon Alter-S
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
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
        // Name: Omegamon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Omegamon Zwart Defeat
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Omegamon Zwart
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Omega Shoutmon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_RAPIDMON_X_ANIM_INDEX ,DMALL_ALPHAMON_ANIM_INDEX ,DMALL_TIGER_VESPAMON_ANIM_INDEX ,DMALL_DINOTIGERMON_ANIM_INDEX ,DMALL_EBEMON_X_ANIM_INDEX
            },
        },
        // Name: Omekamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 11,
            .animation_indices = {
                DMALL_CRYS_PALEDRAMON_ANIM_INDEX ,DMALL_MAMEMON_X_ANIM_INDEX ,DMALL_JAZARICHMON_ANIM_INDEX ,DMALL_PUMPMON_ANIM_INDEX ,DMALL_OMEGA_SHOUTMON_X_ANIM_INDEX ,DMALL_CYBERDRAMON_X_ANIM_INDEX ,DMALL_DORUGUREMON_ANIM_INDEX ,DMALL_MONZAEMON_X_ANIM_INDEX ,DMALL_RIZE_GREYMON_X_ANIM_INDEX ,DMALL_HISYARYUMON_ANIM_INDEX ,DMALL_GRADEMON_ANIM_INDEX
            },
        },
        // Name: Orcamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_MARIN_DEVIMON_ANIM_INDEX ,DMALL_MERMAIMON_ANIM_INDEX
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
        // Name: Orochimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 9,
            .animation_indices = {
                DMALL_BACCHUSMON_ANIM_INDEX ,DMALL_CRES_GARURUMON_ANIM_INDEX ,DMALL_DORBICKMON_ANIM_INDEX ,DMALL_GUNDRAMON_ANIM_INDEX ,DMALL_HOLYDRAMON_ANIM_INDEX ,DMALL_METAL_ETEMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_MINERVAMON_ANIM_INDEX ,DMALL_SHIN_MONZAEMON_ANIM_INDEX
            },
        },
        // Name: Otamamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GEKOMON_ANIM_INDEX
            },
        },
        // Name: Otamamon (Red)
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 13,
            .animation_indices = {
                DMALL_GEKOMON_ANIM_INDEX ,DMALL_GREYMON_ANIM_INDEX ,DMALL_HOOKMON_ANIM_INDEX ,DMALL_MOJYAMON_ANIM_INDEX ,DMALL_OCTMON_ANIM_INDEX ,DMALL_SEADRAMON_ANIM_INDEX ,DMALL_SHELLMON_ANIM_INDEX ,DMALL_SNIMON_ANIM_INDEX ,DMALL_STARMON_ANIM_INDEX ,DMALL_TAILMON_ANIM_INDEX ,DMALL_TORTAMON_ANIM_INDEX ,DMALL_WHAMON_ANIM_INDEX ,DMALL_YANMAMON_ANIM_INDEX
            },
        },
        // Name: Otamamon X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_SEADRAMON_X_ANIM_INDEX ,DMALL_FILMON_ANIM_INDEX ,DMALL_NUMEMON_X_ANIM_INDEX ,DMALL_VELGRMON_ANIM_INDEX ,DMALL_ALLOMON_X_ANIM_INDEX
            },
        },
        // Name: Ouryumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_ALPHAMON_OURYUKEN_ANIM_INDEX ,DMALL_JESMON_X_ANIM_INDEX
            },
        },
        // Name: Owlmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_MAMMON_ANIM_INDEX ,DMALL_VAMDEMON_ANIM_INDEX ,DMALL_WARU_MONZAEMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_BLACK_ANIM_INDEX
            },
        },
        // Name: Pafumon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_KYAROMON_ANIM_INDEX
            },
        },
        // Name: Pagumon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GIZAMON_ANIM_INDEX
            },
        },
        // Name: Paildramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_ANCIENT_SPHINXMON_ANIM_INDEX ,DMALL_BANCHO_STINGMON_ANIM_INDEX ,DMALL_CHAOSDRAMON_ANIM_INDEX ,DMALL_DARKDRAMON_ANIM_INDEX ,DMALL_DEATHMON_ANIM_INDEX ,DMALL_DORBICKMON_ANIM_INDEX ,DMALL_DORUGORAMON_ANIM_INDEX ,DMALL_DUKEMON_ANIM_INDEX ,DMALL_GODDRAMON_ANIM_INDEX ,DMALL_GRAND_LOCOMON_ANIM_INDEX ,DMALL_GUNDRAMON_ANIM_INDEX ,DMALL_HEAVY_LEOMON_ANIM_INDEX ,DMALL_HERAKLE_KABUTERIMON_ANIM_INDEX ,DMALL_MEGIDRAMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX
            },
        },
        // Name: Paledramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_CRYS_PALEDRAMON_ANIM_INDEX ,DMALL_CYBERDRAMON_X_ANIM_INDEX ,DMALL_DORUGUREMON_ANIM_INDEX ,DMALL_CRYS_PALEDRAMON_ANIM_INDEX ,DMALL_PUMPMON_ANIM_INDEX ,DMALL_RIZE_GREYMON_X_ANIM_INDEX ,DMALL_HISYARYUMON_ANIM_INDEX
            },
        },
        // Name: Palmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_PONCHOMON_ANIM_INDEX ,DMALL_SUNFLOWMON_ANIM_INDEX ,DMALL_TOGEMON_ANIM_INDEX
            },
        },
        // Name: Palmon X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_TOGEMON_X_ANIM_INDEX ,DMALL_PTERANOMON_X_ANIM_INDEX ,DMALL_OMEKAMON_ANIM_INDEX
            },
        },
        // Name: Pandamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 11,
            .animation_indices = {
                DMALL_BANCHO_LEOMON_ANIM_INDEX ,DMALL_DARKDRAMON_ANIM_INDEX ,DMALL_DEATHMON_ANIM_INDEX ,DMALL_ERLANGMON_ANIM_INDEX ,DMALL_KING_ETEMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_BLACK_ANIM_INDEX ,DMALL_MINERVAMON_ANIM_INDEX ,DMALL_MIRAGE_GAOGAMON_ANIM_INDEX ,DMALL_OMEGAMON_ZWART_ANIM_INDEX ,DMALL_SEITEN_GOKUWMON_ANIM_INDEX
            },
        },
        // Name: Panjyamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 13,
            .animation_indices = {
                DMALL_ANCIENT_MEGATHERIUMON_ANIM_INDEX ,DMALL_BANCHO_LEOMON_ANIM_INDEX ,DMALL_DINOTIGERMON_ANIM_INDEX ,DMALL_DUFTMON_ANIM_INDEX ,DMALL_FROS_VELGRMON_ANIM_INDEX ,DMALL_GANKOOMON_ANIM_INDEX ,DMALL_HEAVY_LEOMON_ANIM_INDEX ,DMALL_HEXEBLAUMON_ANIM_INDEX ,DMALL_HOLYDRAMON_ANIM_INDEX ,DMALL_MIRAGE_GAOGAMON_ANIM_INDEX ,DMALL_SABER_LEOMON_ANIM_INDEX ,DMALL_SAKUYAMON_ANIM_INDEX ,DMALL_SKULL_MAMMON_ANIM_INDEX
            },
        },
        // Name: Panjyamon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_ANCIENT_MEGATHERIUMON_ANIM_INDEX ,DMALL_BANCHO_LEOMON_ANIM_INDEX ,DMALL_DINOTIGERMON_ANIM_INDEX ,DMALL_FROS_VELGRMON_ANIM_INDEX ,DMALL_HEAVY_LEOMON_ANIM_INDEX ,DMALL_HOLYDRAMON_ANIM_INDEX ,DMALL_SABER_LEOMON_ANIM_INDEX
            },
        },
        // Name: Paomon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_XIAOMON_ANIM_INDEX
            },
        },
        // Name: Parallelmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Parasaurmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_AJATARMON_ANIM_INDEX ,DMALL_ARCHNEMON_ANIM_INDEX ,DMALL_BLOSSOMON_ANIM_INDEX ,DMALL_ENTMON_ANIM_INDEX ,DMALL_JEWELBEEMON_ANIM_INDEX ,DMALL_LILIMON_ANIM_INDEX
            },
        },
        // Name: Parrotmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_CRES_GARURUMON_ANIM_INDEX ,DMALL_GRIFFOMON_ANIM_INDEX ,DMALL_HOUOUMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_SERAPHIMON_ANIM_INDEX
            },
        },
        // Name: Patamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_ANGEMON_ANIM_INDEX ,DMALL_PEGASMON_ANIM_INDEX
            },
        },
        // Name: Pegasmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_HOLY_ANGEMON_ANIM_INDEX
            },
        },
        // Name: Pegasmon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_MONZAEMON_X_ANIM_INDEX ,DMALL_ANGEWOMON_X_ANIM_INDEX ,DMALL_GRADEMON_ANIM_INDEX ,DMALL_HISYARYUMON_ANIM_INDEX
            },
        },
        // Name: Penmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_RUKAMON_ANIM_INDEX
            },
        },
        // Name: Petaldramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_LOTUSMON_ANIM_INDEX ,DMALL_MAGNA_GARURUMON_ANIM_INDEX
            },
        },
        // Name: Petermon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_ENTMON_ANIM_INDEX ,DMALL_LILAMON_ANIM_INDEX ,DMALL_PARROTMON_ANIM_INDEX
            },
        },
        // Name: Peti Meramon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_CANDMON_ANIM_INDEX ,DMALL_GHOSTMON_ANIM_INDEX ,DMALL_VORVOMON_ANIM_INDEX
            },
        },
        // Name: Petit Mamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_DEVIMON_ANIM_INDEX ,DMALL_IGAMON_ANIM_INDEX
            },
        },
        // Name: Petitmon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_BABYDMON_ANIM_INDEX
            },
        },
        // Name: Phascomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_PORCUPAMON_ANIM_INDEX
            },
        },
        // Name: Piccolomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_BLOOM_LORDMON_ANIM_INDEX
            },
        },
        // Name: Pickmon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_GUILMON_ANIM_INDEX ,DMALL_GUMDRAMON_ANIM_INDEX
            },
        },
        // Name: Pico Devimon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DEVIMON_ANIM_INDEX
            },
        },
        // Name: Pidmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 12,
            .animation_indices = {
                DMALL_ANGEWOMON_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_FANTOMON_ANIM_INDEX ,DMALL_FLAREMON_ANIM_INDEX ,DMALL_GARUDAMON_ANIM_INDEX ,DMALL_GIROMON_ANIM_INDEX ,DMALL_HOLY_ANGEMON_ANIM_INDEX ,DMALL_HUANKUNMON_ANIM_INDEX ,DMALL_INSEKIMON_ANIM_INDEX ,DMALL_LILIMON_ANIM_INDEX ,DMALL_MONZAEMON_ANIM_INDEX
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
        // Name: Pipimon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_PYOCOMON_ANIM_INDEX ,DMALL_TANEMON_ANIM_INDEX
            },
        },
        // Name: Piranimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_ANCIENT_MERMAIMON_ANIM_INDEX ,DMALL_LEVIAMON_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX ,DMALL_PLESIOMON_ANIM_INDEX ,DMALL_REGALECUSMON_ANIM_INDEX
            },
        },
        // Name: Pistmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_KAZUCHIMON_ANIM_INDEX ,DMALL_SHIVAMON_ANIM_INDEX
            },
        },
        // Name: Pitchmon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_PUKAMON_ANIM_INDEX
            },
        },
        // Name: Piyomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_AQUILAMON_ANIM_INDEX ,DMALL_BIRDRAMON_ANIM_INDEX
            },
        },
        // Name: Platinum Numemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_OMEGAMON_X_ANIM_INDEX
            },
        },
        // Name: Platinum Scumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 8,
            .animation_indices = {
                DMALL_CATCH_MAMEMON_ANIM_INDEX ,DMALL_ETEMON_ANIM_INDEX ,DMALL_GERBEMON_ANIM_INDEX ,DMALL_GREAT_KING_SCUMON_ANIM_INDEX ,DMALL_INSEKIMON_ANIM_INDEX ,DMALL_MAMEMON_ANIM_INDEX ,DMALL_METAL_MAMEMON_ANIM_INDEX ,DMALL_VADEMON_ANIM_INDEX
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
        // Name: Plesiomon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_OMEGAMON_X_ANIM_INDEX ,DMALL_SLEIPMON_X_ANIM_INDEX
            },
        },
        // Name: Plotmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_TAILMON_ANIM_INDEX
            },
        },
        // Name: Plotmon X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_NEFERTIMON_X_ANIM_INDEX ,DMALL_SEADRAMON_X_ANIM_INDEX ,DMALL_ALLOMON_X_ANIM_INDEX
            },
        },
        // Name: Plutomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pokomon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_RENAMON_ANIM_INDEX
            },
        },
        // Name: Pomumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_COCKATRIMON_ANIM_INDEX ,DMALL_PARASAURMON_ANIM_INDEX ,DMALL_VEGIMON_ANIM_INDEX
            },
        },
        // Name: Ponchomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_FANTOMON_ANIM_INDEX ,DMALL_PUMPMON_ANIM_INDEX
            },
        },
        // Name: Popomon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_WANYAMON_ANIM_INDEX
            },
        },
        // Name: Porcupamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ASTAMON_ANIM_INDEX
            },
        },
        // Name: Poromon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_HAWKMON_ANIM_INDEX
            },
        },
        // Name: Poyomon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_TOKOMON_ANIM_INDEX
            },
        },
        // Name: Prince Mamemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Prince Mamemon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_DEMON_X_ANIM_INDEX ,DMALL_LUCEMON_X_ANIM_INDEX ,DMALL_DIABLOMON_X_ANIM_INDEX
            },
        },
        // Name: Pteranomon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 10,
            .animation_indices = {
                DMALL_OMEGA_SHOUTMON_X_ANIM_INDEX ,DMALL_CYBERDRAMON_X_ANIM_INDEX ,DMALL_DORUGUREMON_ANIM_INDEX ,DMALL_GARUDAMON_X_ANIM_INDEX ,DMALL_CANNONBEEMON_ANIM_INDEX ,DMALL_GRADEMON_ANIM_INDEX ,DMALL_MAMEMON_X_ANIM_INDEX ,DMALL_CRYS_PALEDRAMON_ANIM_INDEX ,DMALL_JAZARICHMON_ANIM_INDEX ,DMALL_PUMPMON_ANIM_INDEX
            },
        },
        // Name: Publimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_DIGITAMAMON_ANIM_INDEX ,DMALL_OLEAMON_ANIM_INDEX
            },
        },
        // Name: Pukamon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_GANIMON_ANIM_INDEX ,DMALL_GOMAMON_ANIM_INDEX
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
        // Name: Pulsemon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_BULKMON_ANIM_INDEX
            },
        },
        // Name: Pumpmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_NOBLE_PUMPMON_ANIM_INDEX ,DMALL_NOBLE_PUMPMON_ANIM_INDEX ,DMALL_DINOTIGERMON_ANIM_INDEX ,DMALL_RAPIDMON_X_ANIM_INDEX ,DMALL_CHERUBIMON_VIRTUE_X_ANIM_INDEX
            },
        },
        // Name: Punimon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_TUNOMON_ANIM_INDEX
            },
        },
        // Name: Punkmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_LOUDMON_ANIM_INDEX
            },
        },
        // Name: Pupumon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_PUROROMON_ANIM_INDEX
            },
        },
        // Name: Puroromon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_DORUMON_ANIM_INDEX ,DMALL_FUNBEEMON_ANIM_INDEX ,DMALL_RYUDAMON_ANIM_INDEX
            },
        },
        // Name: Pururumon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_POROMON_ANIM_INDEX
            },
        },
        // Name: Pusumon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_PUSURIMON_ANIM_INDEX
            },
        },
        // Name: Pusurimon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_HERISSMON_ANIM_INDEX
            },
        },
        // Name: Puttimon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_CUPIMON_ANIM_INDEX ,DMALL_TOKOMON_X_ANIM_INDEX
            },
        },
        // Name: Puyomon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pyocomon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_PIYOMON_ANIM_INDEX
            },
        },
        // Name: Pyonmon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pyramidimon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Quartzmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Rafflesimon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_MINERVAMON_X_ANIM_INDEX ,DMALL_LORD_KNIGHTMON_X_ANIM_INDEX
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
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Raidenmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Raihimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_ANCIENT_SPHINXMON_ANIM_INDEX ,DMALL_BEELZEBUMON_X_ANIM_INDEX
            },
        },
        // Name: Raiji Ludomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_BRYWELUDRAMON_ANIM_INDEX
            },
        },
        // Name: Rapidmon Armor
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_MEGALO_GROWMON_ANIM_INDEX
            },
        },
        // Name: Rapidmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_MEGALO_GROWMON_ANIM_INDEX
            },
        },
        // Name: Rapidmon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_MAGNAMON_X_ANIM_INDEX ,DMALL_CRANIUMMON_X_ANIM_INDEX
            },
        },
        // Name: Raptordramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GRADEMON_ANIM_INDEX
            },
        },
        // Name: Raremon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_RARE_RAREMON_ANIM_INDEX
            },
        },
        // Name: Rare Raremon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_BRYWELUDRAMON_ANIM_INDEX ,DMALL_DEATHMON_BLACK_ANIM_INDEX
            },
        },
        // Name: Rasenmon Fury Mode
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_RASENMON_ANIM_INDEX ,DMALL_DIABLOMON_X_ANIM_INDEX
            },
        },
        // Name: Rasenmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Rasielmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Reaper
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Rebellimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_CHAOSDRAMON_ANIM_INDEX ,DMALL_GUNDRAMON_ANIM_INDEX ,DMALL_GRAND_LOCOMON_ANIM_INDEX ,DMALL_HEAVY_LEOMON_ANIM_INDEX ,DMALL_MUGENDRAMON_ANIM_INDEX
            },
        },
        // Name: Red V-dramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ATLUR_KABUTERIMON_RED_ANIM_INDEX ,DMALL_MEGALO_GROWMON_ANIM_INDEX ,DMALL_METAL_TYRANOMON_ANIM_INDEX
            },
        },
        // Name: Red Vegimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_ASTAMON_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_ATLUR_KABUTERIMON_RED_ANIM_INDEX ,DMALL_BEOWOLFMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_BLOSSOMON_ANIM_INDEX ,DMALL_DAGOMON_ANIM_INDEX ,DMALL_DARK_KNIGHTMON_ANIM_INDEX ,DMALL_DELUMON_ANIM_INDEX ,DMALL_ETEMON_ANIM_INDEX ,DMALL_FANTOMON_ANIM_INDEX ,DMALL_GERBEMON_ANIM_INDEX ,DMALL_HANGYOMON_ANIM_INDEX
            },
        },
        // Name: Regalecusmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Relemon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_POKOMON_ANIM_INDEX
            },
        },
        // Name: Renamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_KYUBIMON_ANIM_INDEX ,DMALL_YOUKOMON_ANIM_INDEX
            },
        },
        // Name: Renamon X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_LEOMON_X_ANIM_INDEX ,DMALL_SANGLOUPMON_ANIM_INDEX ,DMALL_DAMEMON_ANIM_INDEX
            },
        },
        // Name: Reppamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ANDROMON_ANIM_INDEX ,DMALL_ANGEWOMON_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_BAALMON_ANIM_INDEX ,DMALL_BEOWOLFMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_BLOSSOMON_ANIM_INDEX ,DMALL_CRESCEMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_DELUMON_ANIM_INDEX ,DMALL_DIGITAMAMON_ANIM_INDEX ,DMALL_DORUGUREMON_ANIM_INDEX ,DMALL_DURAMON_ANIM_INDEX ,DMALL_GARUDAMON_ANIM_INDEX
            },
        },
        // Name: Rhinomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_DORUGUREMON_ANIM_INDEX ,DMALL_HOLY_ANGEMON_ANIM_INDEX ,DMALL_MEGADRAMON_ANIM_INDEX ,DMALL_METAL_GREYMON_VIRUS_ANIM_INDEX ,DMALL_METAL_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Rhinomon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_WERE_GARURUMON_X_ANIM_INDEX ,DMALL_MEGALO_GROWMON_X_ANIM_INDEX ,DMALL_YATAGARAMON_ANIM_INDEX
            },
        },
        // Name: Rize Greymon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_GAIOUMON_ANIM_INDEX ,DMALL_SHINE_GREYMON_ANIM_INDEX
            },
        },
        // Name: Rize Greymon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_GODDRAMON_X_ANIM_INDEX ,DMALL_OURYUMON_ANIM_INDEX ,DMALL_HOLYDRAMON_X_ANIM_INDEX ,DMALL_PLESIOMON_X_ANIM_INDEX ,DMALL_GAIOUMON_ANIM_INDEX ,DMALL_EBEMON_X_ANIM_INDEX
            },
        },
        // Name: Rosemon Burst Mode
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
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
        // Name: Rosemon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_LILITHMON_X_ANIM_INDEX ,DMALL_BELPHEMON_X_ANIM_INDEX ,DMALL_BARBAMON_X_ANIM_INDEX
            },
        },
        // Name: Rukamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ANDROMON_ANIM_INDEX ,DMALL_ANGEWOMON_ANIM_INDEX ,DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_BAALMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_CHIMAIRAMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_DURAMON_ANIM_INDEX ,DMALL_GARUDAMON_ANIM_INDEX ,DMALL_HANGYOMON_ANIM_INDEX ,DMALL_JYAGAMON_ANIM_INDEX ,DMALL_MARIN_DEVIMON_ANIM_INDEX ,DMALL_MEGADRAMON_ANIM_INDEX
            },
        },
        // Name: Rust Tyranomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ryudamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_DEATH_X_DORUGAMON_ANIM_INDEX ,DMALL_GINRYUMON_ANIM_INDEX ,DMALL_GINRYUMON_ANIM_INDEX ,DMALL_WIZARMON_X_ANIM_INDEX ,DMALL_TYLOMON_X_ANIM_INDEX ,DMALL_OMEKAMON_ANIM_INDEX ,DMALL_PEGASMON_X_ANIM_INDEX
            },
        },
        // Name: Saberdramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 11,
            .animation_indices = {
                DMALL_BAALMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_FANTOMON_ANIM_INDEX ,DMALL_GARUDAMON_ANIM_INDEX ,DMALL_LADY_DEVIMON_ANIM_INDEX ,DMALL_MEGADRAMON_ANIM_INDEX ,DMALL_OKUWAMON_ANIM_INDEX ,DMALL_PARROTMON_ANIM_INDEX ,DMALL_PUMPMON_ANIM_INDEX ,DMALL_VAMDEMON_ANIM_INDEX ,DMALL_WARU_SEADRAMON_ANIM_INDEX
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
        // Name: Sagomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_SEITEN_GOKUWMON_ANIM_INDEX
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
        // Name: Sakuyamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sakuyamon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DUKEMON_X_ANIM_INDEX
            },
        },
        // Name: Sand Yanmamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_GIGADRAMON_ANIM_INDEX ,DMALL_OKUWAMON_ANIM_INDEX ,DMALL_TONOSAMA_GEKOMON_ANIM_INDEX
            },
        },
        // Name: Sangloupmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_LUCEMON_FALLDOWN_MODE_ANIM_INDEX ,DMALL_CERBERUMON_X_ANIM_INDEX ,DMALL_SKULL_BALUCHIMON_ANIM_INDEX
            },
        },
        // Name: Sangomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_SHELLMON_ANIM_INDEX
            },
        },
        // Name: Santa Agumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_CENTALMON_ANIM_INDEX ,DMALL_GREYMON_ANIM_INDEX
            },
        },
        // Name: Savior Hackmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 10,
            .animation_indices = {
                DMALL_BOLTMON_ANIM_INDEX ,DMALL_DORBICKMON_ANIM_INDEX ,DMALL_GANKOOMON_ANIM_INDEX ,DMALL_GRIFFOMON_ANIM_INDEX ,DMALL_MAGNA_KIDMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX ,DMALL_PLESIOMON_ANIM_INDEX ,DMALL_SABER_LEOMON_ANIM_INDEX ,DMALL_TIGER_VESPAMON_ANIM_INDEX
            },
        },
        // Name: Scorpiomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 9,
            .animation_indices = {
                DMALL_ANCIENT_BEATMON_ANIM_INDEX ,DMALL_ANCIENT_SPHINXMON_ANIM_INDEX ,DMALL_GRAND_DRACUMON_ANIM_INDEX ,DMALL_HOLYDRAMON_ANIM_INDEX ,DMALL_KUZUHAMON_ANIM_INDEX ,DMALL_LILITHMON_ANIM_INDEX ,DMALL_MIRAGE_GAOGAMON_ANIM_INDEX ,DMALL_SERAPHIMON_ANIM_INDEX ,DMALL_TYRANT_KABUTERIMON_ANIM_INDEX
            },
        },
        // Name: Scumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_ETEMON_ANIM_INDEX ,DMALL_GREAT_KING_SCUMON_ANIM_INDEX
            },
        },
        // Name: Seadramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_MAMEMON_ANIM_INDEX ,DMALL_MEGA_SEADRAMON_ANIM_INDEX ,DMALL_SKULL_SEADRAMON_ANIM_INDEX ,DMALL_WARU_SEADRAMON_ANIM_INDEX
            },
        },
        // Name: Seadramon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_MEGA_SEADRAMON_X_ANIM_INDEX ,DMALL_MAMETYRAMON_ANIM_INDEX ,DMALL_MAMMON_X_ANIM_INDEX
            },
        },
        // Name: Searchmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_ATLUR_KABUTERIMON_BLUE_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_JEWELBEEMON_ANIM_INDEX
            },
        },
        // Name: Seiten Gokuwmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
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
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_ASTAMON_ANIM_INDEX ,DMALL_ATLUR_KABUTERIMON_BLUE_ANIM_INDEX ,DMALL_BAALMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_DARK_KNIGHTMON_ANIM_INDEX ,DMALL_DURAMON_ANIM_INDEX ,DMALL_HANGYOMON_ANIM_INDEX ,DMALL_JEWELBEEMON_ANIM_INDEX ,DMALL_OKUWAMON_ANIM_INDEX ,DMALL_PAILDRAMON_ANIM_INDEX ,DMALL_PICCOLOMON_ANIM_INDEX ,DMALL_PUMPMON_ANIM_INDEX ,DMALL_RIZE_GREYMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_BLACK_ANIM_INDEX
            },
        },
        // Name: Shakomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_EBIDRAMON_ANIM_INDEX ,DMALL_OCTMON_ANIM_INDEX ,DMALL_SHELLMON_ANIM_INDEX
            },
        },
        // Name: Shakomon X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_WIZARMON_X_ANIM_INDEX ,DMALL_GINRYUMON_ANIM_INDEX ,DMALL_TAILMON_X_ANIM_INDEX ,DMALL_TYLOMON_X_ANIM_INDEX ,DMALL_OMEKAMON_ANIM_INDEX ,DMALL_PALEDRAMON_ANIM_INDEX ,DMALL_JAZARDMON_ANIM_INDEX
            },
        },
        // Name: Shawujinmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 8,
            .animation_indices = {
                DMALL_BARBAMON_ANIM_INDEX ,DMALL_CRANIUMMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX ,DMALL_MIRAGE_GAOGAMON_ANIM_INDEX ,DMALL_PINOCHIMON_ANIM_INDEX ,DMALL_SHINE_GREYMON_ANIM_INDEX ,DMALL_VIKEMON_ANIM_INDEX
            },
        },
        // Name: Sheepmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_KAISER_LEOMON_ANIM_INDEX ,DMALL_METAL_TYRANOMON_ANIM_INDEX
            },
        },
        // Name: Shellmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MARIN_BULLMON_ANIM_INDEX
            },
        },
        // Name: Shima Unimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_ANDROMON_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_HANGYOMON_ANIM_INDEX ,DMALL_MAMMON_ANIM_INDEX ,DMALL_PICCOLOMON_ANIM_INDEX ,DMALL_SKULL_GREYMON_ANIM_INDEX
            },
        },
        // Name: Shine Greymon Burst Mode
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Shine Greymon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Shin Monzaemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Shivamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Shoemon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_SHOESHOEMON_ANIM_INDEX
            },
        },
        // Name: Shoeshoemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_CHAPEROMON_ANIM_INDEX
            },
        },
        // Name: Shootmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_KAZUCHIMON_ANIM_INDEX ,DMALL_SHIVAMON_ANIM_INDEX
            },
        },
        // Name: Shoutmon X2 Plus M
        {
            // Stage: null
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Unknown,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Shoutmon X2
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Shoutmon X3
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_CHIMAIRAMON_ANIM_INDEX ,DMALL_MEGALO_GROWMON_ANIM_INDEX ,DMALL_RIZE_GREYMON_ANIM_INDEX
            },
        },
        // Name: Siesamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 12,
            .animation_indices = {
                DMALL_CATURAMON_ANIM_INDEX ,DMALL_HOLY_ANGEMON_ANIM_INDEX ,DMALL_KYUKIMON_ANIM_INDEX ,DMALL_LADY_DEVIMON_ANIM_INDEX ,DMALL_MAJIRAMON_ANIM_INDEX ,DMALL_MEGALO_GROWMON_ANIM_INDEX ,DMALL_MEGALO_GROWMON_ORANGE_ANIM_INDEX ,DMALL_MONZAEMON_ANIM_INDEX ,DMALL_NEO_DEVIMON_ANIM_INDEX ,DMALL_RIZE_GREYMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_BLACK_ANIM_INDEX
            },
        },
        // Name: Siesamon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_OMEGA_SHOUTMON_X_ANIM_INDEX ,DMALL_DORUGUREMON_ANIM_INDEX ,DMALL_GARUDAMON_X_ANIM_INDEX ,DMALL_GRADEMON_ANIM_INDEX
            },
        },
        // Name: Silphymon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 12,
            .animation_indices = {
                DMALL_ANCIENT_BEATMON_ANIM_INDEX ,DMALL_ARMAGEMON_ANIM_INDEX ,DMALL_BEEL_STARMON_ANIM_INDEX ,DMALL_CHERUBIMON_VIRTUE_ANIM_INDEX ,DMALL_GRIFFOMON_ANIM_INDEX ,DMALL_HOLYDRAMON_ANIM_INDEX ,DMALL_HOUOUMON_ANIM_INDEX ,DMALL_MINERVAMON_ANIM_INDEX ,DMALL_MIRAGE_GAOGAMON_ANIM_INDEX ,DMALL_OFANIMON_ANIM_INDEX ,DMALL_SAKUYAMON_ANIM_INDEX ,DMALL_VALDURMON_ANIM_INDEX
            },
        },
        // Name: Sirenmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_CERESMON_ANIM_INDEX
            },
        },
        // Name: Sistermon Blanc (Awakened)
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sistermon Blanc
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_RHINOMON_X_ANIM_INDEX ,DMALL_DAMEMON_ANIM_INDEX
            },
        },
        // Name: Sistermon Noir
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_LADY_DEVIMON_ANIM_INDEX ,DMALL_PANDAMON_ANIM_INDEX
            },
        },
        // Name: Skull Baluchimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_SAKUYAMON_X_ANIM_INDEX ,DMALL_VALDURMON_ANIM_INDEX ,DMALL_SLEIPMON_X_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX
            },
        },
        // Name: Skull Greymon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_MUGENDRAMON_ANIM_INDEX
            },
        },
        // Name: Skull Knightmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DARK_KNIGHTMON_ANIM_INDEX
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
        // Name: Skull Mammon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_LEVIAMON_X_ANIM_INDEX ,DMALL_BARBAMON_X_ANIM_INDEX
            },
        },
        // Name: Skull Seadramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_AEGISDRAMON_ANIM_INDEX ,DMALL_LEVIAMON_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX
            },
        },
        // Name: Sleipmon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_MINERVAMON_X_ANIM_INDEX ,DMALL_ALPHAMON_ANIM_INDEX
            },
        },
        // Name: Snimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_SCORPIOMON_ANIM_INDEX
            },
        },
        // Name: Solarmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_CLOCKMON_ANIM_INDEX ,DMALL_GUARDROMON_GOLD_ANIM_INDEX
            },
        },
        // Name: Sorcerimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 9,
            .animation_indices = {
                DMALL_ANDIRAMON_DEVA_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_BLUE_MERAMON_ANIM_INDEX ,DMALL_DAGOMON_ANIM_INDEX ,DMALL_HOLY_ANGEMON_ANIM_INDEX ,DMALL_JYUREIMON_ANIM_INDEX ,DMALL_PANJYAMON_ANIM_INDEX ,DMALL_PICCOLOMON_ANIM_INDEX ,DMALL_SHAWUJINMON_ANIM_INDEX
            },
        },
        // Name: Soulmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_FANTOMON_ANIM_INDEX
            },
        },
        // Name: Starmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_SUPERSTARMON_ANIM_INDEX
            },
        },
        // Name: Stiffilmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_RASENMON_ANIM_INDEX ,DMALL_BLACK_WAR_GREYMON_X_ANIM_INDEX ,DMALL_GRANDIS_KUWAGAMON_ANIM_INDEX ,DMALL_GIGA_SEADRAMON_ANIM_INDEX ,DMALL_RASENMON_FURY_MODE_ANIM_INDEX ,DMALL_BAGRAMON_ANIM_INDEX ,DMALL_ROSEMON_X_ANIM_INDEX
            },
        },
        // Name: Stingmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_JEWELBEEMON_ANIM_INDEX ,DMALL_PAILDRAMON_ANIM_INDEX
            },
        },
        // Name: Styracomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sunamon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_GOROMON_ANIM_INDEX
            },
        },
        // Name: Sunarizamon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_BABOONGAMON_ANIM_INDEX ,DMALL_GOKIMON_ANIM_INDEX ,DMALL_GOLEMON_ANIM_INDEX ,DMALL_TOGEMON_ANIM_INDEX ,DMALL_TORTAMON_ANIM_INDEX
            },
        },
        // Name: Sunflowmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_LILAMON_ANIM_INDEX
            },
        },
        // Name: Sunmon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_CORONAMON_ANIM_INDEX
            },
        },
        // Name: Superstarmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_GANKOOMON_ANIM_INDEX ,DMALL_GODDRAMON_ANIM_INDEX ,DMALL_KAISER_GREYMON_ANIM_INDEX ,DMALL_MARIN_ANGEMON_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX ,DMALL_PRINCE_MAMEMON_ANIM_INDEX ,DMALL_SUSANOOMON_ANIM_INDEX
            },
        },
        // Name: Susanoomon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Suzumon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Swanmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_ETEMON_ANIM_INDEX ,DMALL_HOLY_ANGEMON_ANIM_INDEX ,DMALL_SUPERSTARMON_ANIM_INDEX
            },
        },
        // Name: Swimmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_COELAMON_ANIM_INDEX ,DMALL_IGAMON_ANIM_INDEX ,DMALL_KARATUKI_NUMEMON_ANIM_INDEX ,DMALL_NUMEMON_ANIM_INDEX ,DMALL_TOBIUMON_ANIM_INDEX ,DMALL_TYRANOMON_ANIM_INDEX ,DMALL_WHAMON_ANIM_INDEX
            },
        },
        // Name: Tailmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_ANGEWOMON_ANIM_INDEX ,DMALL_DARK_KNIGHTMON_ANIM_INDEX ,DMALL_SILPHYMON_ANIM_INDEX
            },
        },
        // Name: Tailmon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_ANGEWOMON_X_ANIM_INDEX ,DMALL_MONZAEMON_X_ANIM_INDEX ,DMALL_GRADEMON_ANIM_INDEX ,DMALL_MAMEMON_X_ANIM_INDEX
            },
        },
        // Name: Tanemon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_LALAMON_ANIM_INDEX ,DMALL_MUSHMON_ANIM_INDEX ,DMALL_PALMON_ANIM_INDEX
            },
        },
        // Name: Tankmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ANDROMON_ANIM_INDEX ,DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_BEOWOLFMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_CANNONBEEMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_DAGOMON_ANIM_INDEX ,DMALL_DARK_KNIGHTMON_ANIM_INDEX ,DMALL_DEATH_MERAMON_ANIM_INDEX ,DMALL_DURAMON_ANIM_INDEX ,DMALL_FANTOMON_ANIM_INDEX ,DMALL_GERBEMON_ANIM_INDEX ,DMALL_GARUDAMON_ANIM_INDEX
            },
        },
        // Name: Taotiemon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Taowumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Targetmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_ASTAMON_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_BEOWOLFMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_DAGOMON_ANIM_INDEX ,DMALL_DARK_KNIGHTMON_ANIM_INDEX ,DMALL_DURAMON_ANIM_INDEX ,DMALL_ETEMON_ANIM_INDEX ,DMALL_FANTOMON_ANIM_INDEX ,DMALL_GERBEMON_ANIM_INDEX ,DMALL_GREAT_KING_SCUMON_ANIM_INDEX ,DMALL_HANGYOMON_ANIM_INDEX ,DMALL_LADY_DEVIMON_ANIM_INDEX
            },
        },
        // Name: Tekkamon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_BOLTMON_ANIM_INDEX ,DMALL_GOKUMON_ANIM_INDEX ,DMALL_HERAKLE_KABUTERIMON_ANIM_INDEX ,DMALL_HI_ANDROMON_ANIM_INDEX ,DMALL_PIEMON_ANIM_INDEX ,DMALL_PINOCHIMON_ANIM_INDEX ,DMALL_PRINCE_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Tentomon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_KABUTERIMON_ANIM_INDEX
            },
        },
        // Name: Terriermon Assistant
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_BLACK_GALGOMON_ANIM_INDEX ,DMALL_GALGOMON_ANIM_INDEX ,DMALL_RAPIDMON_ARMOR_ANIM_INDEX ,DMALL_TURUIEMON_ANIM_INDEX
            },
        },
        // Name: Terriermon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_GALGOMON_ANIM_INDEX ,DMALL_RAPIDMON_ARMOR_ANIM_INDEX
            },
        },
        // Name: Terriermon X
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_SIESAMON_X_ANIM_INDEX ,DMALL_MERAMON_X_ANIM_INDEX ,DMALL_DORUGAMON_ANIM_INDEX ,DMALL_TOGEMON_X_ANIM_INDEX
            },
        },
        // Name: Thunderballmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ANDROMON_ANIM_INDEX ,DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_BEOWOLFMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_BLACK_RAPIDMON_ANIM_INDEX ,DMALL_BOUTMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_DAGOMON_ANIM_INDEX ,DMALL_DARK_KNIGHTMON_ANIM_INDEX ,DMALL_DURAMON_ANIM_INDEX ,DMALL_FANTOMON_ANIM_INDEX ,DMALL_GARUDAMON_ANIM_INDEX ,DMALL_GERBEMON_ANIM_INDEX
            },
        },
        // Name: Tia Ludomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_RAIJI_LUDOMON_ANIM_INDEX
            },
        },
        // Name: Tiger Vespamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_CRANIUMMON_X_ANIM_INDEX ,DMALL_DUKEMON_X_ANIM_INDEX
            },
        },
        // Name: Tinkermon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_COCKATRIMON_ANIM_INDEX ,DMALL_PARASAURMON_ANIM_INDEX ,DMALL_PETERMON_ANIM_INDEX ,DMALL_VEGIMON_ANIM_INDEX ,DMALL_ZASSOUMON_ANIM_INDEX
            },
        },
        // Name: Titamon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Tobiumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 7,
            .animation_indices = {
                DMALL_DAGOMON_ANIM_INDEX ,DMALL_GUSOKUMON_ANIM_INDEX ,DMALL_MARIN_CHIMAIRAMON_ANIM_INDEX ,DMALL_MEGA_SEADRAMON_ANIM_INDEX ,DMALL_MERMAIMON_ANIM_INDEX ,DMALL_PIRANIMON_ANIM_INDEX ,DMALL_WARU_SEADRAMON_ANIM_INDEX
            },
        },
        // Name: Tobucatmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_SKULL_BALUCHIMON_ANIM_INDEX ,DMALL_METAL_GREYMON_X_ANIM_INDEX ,DMALL_CHO_HAKKAIMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_X_ANIM_INDEX ,DMALL_YATAGARAMON_ANIM_INDEX
            },
        },
        // Name: Togemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_LILIMON_ANIM_INDEX
            },
        },
        // Name: Togemon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_CYBERDRAMON_X_ANIM_INDEX ,DMALL_DORUGUREMON_ANIM_INDEX ,DMALL_CANNONBEEMON_ANIM_INDEX ,DMALL_MAMEMON_X_ANIM_INDEX
            },
        },
        // Name: Tokomon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_PATAMON_ANIM_INDEX
            },
        },
        // Name: Tokomon X
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 6,
            .animation_indices = {
                DMALL_RENAMON_X_ANIM_INDEX ,DMALL_AGUMON_X_ANIM_INDEX ,DMALL_HERISSMON_ANIM_INDEX ,DMALL_DRACOMON_X_ANIM_INDEX ,DMALL_GABUMON_X_ANIM_INDEX ,DMALL_SISTERMON_BLANC_ANIM_INDEX
            },
        },
        // Name: Tonosama Gekomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 13,
            .animation_indices = {
                DMALL_BACCHUSMON_ANIM_INDEX ,DMALL_DARKDRAMON_ANIM_INDEX ,DMALL_DEMON_ANIM_INDEX ,DMALL_GIGA_SEADRAMON_ANIM_INDEX ,DMALL_KING_ETEMON_ANIM_INDEX ,DMALL_LEVIAMON_ANIM_INDEX ,DMALL_METAL_ETEMON_ANIM_INDEX ,DMALL_PIEMON_ANIM_INDEX ,DMALL_PINOCHIMON_ANIM_INDEX ,DMALL_PLESIOMON_ANIM_INDEX ,DMALL_PUKUMON_ANIM_INDEX ,DMALL_VENOM_VAMDEMON_ANIM_INDEX ,DMALL_VIKEMON_ANIM_INDEX
            },
        },
        // Name: Torikara Ballmon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Tortamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ANDROMON_ANIM_INDEX ,DMALL_ANGEWOMON_ANIM_INDEX ,DMALL_ANOMALOCARIMON_ANIM_INDEX ,DMALL_ASURAMON_ANIM_INDEX ,DMALL_ATLUR_KABUTERIMON_BLUE_ANIM_INDEX ,DMALL_BAALMON_ANIM_INDEX ,DMALL_BIG_MAMEMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_DURAMON_ANIM_INDEX ,DMALL_GARUDAMON_ANIM_INDEX ,DMALL_GOGMAMON_ANIM_INDEX ,DMALL_HANGYOMON_ANIM_INDEX ,DMALL_HOLY_ANGEMON_ANIM_INDEX ,DMALL_JYAGAMON_ANIM_INDEX
            },
        },
        // Name: Toy Agumon (Black)
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_DARK_TYRANOMON_ANIM_INDEX ,DMALL_DELTAMON_ANIM_INDEX ,DMALL_DEVIMON_ANIM_INDEX ,DMALL_FUGAMON_ANIM_INDEX ,DMALL_GARURUMON_BLACK_ANIM_INDEX ,DMALL_GEO_GREYMON_ANIM_INDEX ,DMALL_GEREMON_ANIM_INDEX ,DMALL_GREYMON_ANIM_INDEX ,DMALL_GREYMON_BLUE_ANIM_INDEX ,DMALL_GUARDROMON_ANIM_INDEX ,DMALL_MECHANORIMON_ANIM_INDEX ,DMALL_NANIMON_ANIM_INDEX ,DMALL_NUMEMON_ANIM_INDEX ,DMALL_RAPTORDRAMON_ANIM_INDEX ,DMALL_SCUMON_ANIM_INDEX
            },
        },
        // Name: Toy Agumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AQUILAMON_ANIM_INDEX ,DMALL_CLOCKMON_ANIM_INDEX ,DMALL_DELTAMON_ANIM_INDEX ,DMALL_DEVIMON_ANIM_INDEX ,DMALL_GALGOMON_ANIM_INDEX ,DMALL_GAOGAMON_ANIM_INDEX ,DMALL_GARURUMON_BLACK_ANIM_INDEX ,DMALL_GAWAPPAMON_ANIM_INDEX ,DMALL_GEO_GREYMON_ANIM_INDEX ,DMALL_GREYMON_ANIM_INDEX ,DMALL_GREYMON_BLUE_ANIM_INDEX ,DMALL_GROWMON_ORANGE_ANIM_INDEX ,DMALL_GUARDROMON_ANIM_INDEX ,DMALL_GUARDROMON_GOLD_ANIM_INDEX ,DMALL_LEOMON_ANIM_INDEX
            },
        },
        // Name: Triceramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_ANCIENT_SPHINXMON_ANIM_INDEX ,DMALL_BOLTMON_ANIM_INDEX ,DMALL_CANNONDRAMON_ANIM_INDEX ,DMALL_DARKDRAMON_ANIM_INDEX ,DMALL_DINOREXMON_ANIM_INDEX ,DMALL_DORBICKMON_ANIM_INDEX ,DMALL_DUKEMON_ANIM_INDEX ,DMALL_GODDRAMON_ANIM_INDEX ,DMALL_GRANDIS_KUWAGAMON_ANIM_INDEX ,DMALL_GRIFFOMON_ANIM_INDEX ,DMALL_HERAKLE_KABUTERIMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_METAL_ETEMON_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX ,DMALL_MUGENDRAMON_ANIM_INDEX
            },
        },
        // Name: Triceramon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_CHAOSDRAMON_X_ANIM_INDEX ,DMALL_PRINCE_MAMEMON_X_ANIM_INDEX ,DMALL_SKULL_MAMMON_X_ANIM_INDEX ,DMALL_METAL_PIRANIMON_ANIM_INDEX
            },
        },
        // Name: Troopmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DARK_KNIGHTMON_ANIM_INDEX
            },
        },
        // Name: Tsubumon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_UPAMON_ANIM_INDEX
            },
        },
        // Name: Tsumemon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_KERAMON_ANIM_INDEX ,DMALL_KERAMON_X_ANIM_INDEX
            },
        },
        // Name: Tuchidarumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 8,
            .animation_indices = {
                DMALL_ANDIRAMON_DEVA_ANIM_INDEX ,DMALL_DELUMON_ANIM_INDEX ,DMALL_GERBEMON_ANIM_INDEX ,DMALL_INSEKIMON_ANIM_INDEX ,DMALL_JYAGAMON_ANIM_INDEX ,DMALL_PANDAMON_ANIM_INDEX ,DMALL_PUMPMON_ANIM_INDEX ,DMALL_TEKKAMON_ANIM_INDEX
            },
        },
        // Name: Tukaimon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DEVIMON_ANIM_INDEX
            },
        },
        // Name: Tunomon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_ELECMON_ANIM_INDEX ,DMALL_GABUMON_ANIM_INDEX ,DMALL_GABUMON_BLACK_ANIM_INDEX
            },
        },
        // Name: Turuiemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ANDIRAMON_DEVA_ANIM_INDEX
            },
        },
        // Name: Tuskmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_NANOMON_ANIM_INDEX
            },
        },
        // Name: Tuwarmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Tylomon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_RIZE_GREYMON_X_ANIM_INDEX ,DMALL_MAMEMON_X_ANIM_INDEX
            },
        },
        // Name: Tyranomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_MASTER_TYRANOMON_ANIM_INDEX ,DMALL_METAL_TYRANOMON_ANIM_INDEX ,DMALL_SKULL_GREYMON_ANIM_INDEX
            },
        },
        // Name: Tyranomon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_METAL_GREYMON_X_ANIM_INDEX ,DMALL_METAL_TYRANOMON_X_ANIM_INDEX ,DMALL_YATAGARAMON_ANIM_INDEX
            },
        },
        // Name: Tyrant Kabuterimon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ulforce V-dramon Future Mode
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ulforce V-dramon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ulforce V-dramon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ultimate Brachimon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Unimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ANDROMON_ANIM_INDEX
            },
        },
        // Name: Upamon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_ARMADIMON_ANIM_INDEX
            },
        },
        // Name: Vademon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_EBEMON_ANIM_INDEX
            },
        },
        // Name: Valdurmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DUKEMON_X_ANIM_INDEX
            },
        },
        // Name: Vamdemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 3,
            .animation_indices = {
                DMALL_BELIAL_VAMDEMON_ANIM_INDEX ,DMALL_VENOM_VAMDEMON_ANIM_INDEX ,DMALL_VOLTOBAUTAMON_ANIM_INDEX
            },
        },
        // Name: Vamdemon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_CHERUBIMON_VICE_X_ANIM_INDEX ,DMALL_METAL_PIRANIMON_ANIM_INDEX ,DMALL_PRINCE_MAMEMON_X_ANIM_INDEX ,DMALL_CHAOSDRAMON_X_ANIM_INDEX
            },
        },
        // Name: V-dramon (Black)
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 10,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ANDROMON_ANIM_INDEX ,DMALL_CYBERDRAMON_ANIM_INDEX ,DMALL_DELUMON_ANIM_INDEX ,DMALL_GARUDAMON_ANIM_INDEX ,DMALL_METAL_GREYMON_ANIM_INDEX ,DMALL_METAL_GREYMON_VIRUS_ANIM_INDEX ,DMALL_OROCHIMON_ANIM_INDEX ,DMALL_PAILDRAMON_ANIM_INDEX ,DMALL_TEKKAMON_ANIM_INDEX
            },
        },
        // Name: V-dramon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX
            },
        },
        // Name: Vegimon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_VADEMON_ANIM_INDEX
            },
        },
        // Name: Velgrmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 8,
            .animation_indices = {
                DMALL_KAISER_LEOMON_ANIM_INDEX ,DMALL_LADY_DEVIMON_X_ANIM_INDEX ,DMALL_OKUWAMON_X_ANIM_INDEX ,DMALL_MEPHISMON_X_ANIM_INDEX ,DMALL_METAL_FANTOMON_ANIM_INDEX ,DMALL_KAISER_LEOMON_ANIM_INDEX ,DMALL_MAMETYRAMON_ANIM_INDEX ,DMALL_STIFFILMON_ANIM_INDEX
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
        // Name: Venusmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Vermillimon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 10,
            .animation_indices = {
                DMALL_BLACK_WAR_GREYMON_ANIM_INDEX ,DMALL_CANNONDRAMON_ANIM_INDEX ,DMALL_DORBICKMON_ANIM_INDEX ,DMALL_GAIOUMON_ANIM_INDEX ,DMALL_GODDRAMON_ANIM_INDEX ,DMALL_MUGENDRAMON_ANIM_INDEX ,DMALL_OMEGAMON_ZWART_ANIM_INDEX ,DMALL_ROSEMON_ANIM_INDEX ,DMALL_SKULL_MAMMON_ANIM_INDEX ,DMALL_WAR_GREYMON_ANIM_INDEX
            },
        },
        // Name: Vikemon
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
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_GOLD_V_DRAMON_ANIM_INDEX ,DMALL_MAGNAMON_ANIM_INDEX ,DMALL_V_DRAMON_ANIM_INDEX ,DMALL_XV_MON_ANIM_INDEX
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
                DMALL_LAVORVOMON_ANIM_INDEX
            },
        },
        // Name: Vulcanusmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Vulturemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_DINOREXMON_ANIM_INDEX
            },
        },
        // Name: Wanyamon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_BEARMON_ANIM_INDEX ,DMALL_ELECMON_ANIM_INDEX ,DMALL_GAOMON_ANIM_INDEX ,DMALL_RENAMON_ANIM_INDEX
            },
        },
        // Name: War Greymon G Erosion Mode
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
        // Name: War Greymon X
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = 230400 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_OMEGAMON_X_ANIM_INDEX
            },
        },
        // Name: Waru Monzaemon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 13,
            .animation_indices = {
                DMALL_BEELZEBUMON_ANIM_INDEX ,DMALL_DARKDRAMON_ANIM_INDEX ,DMALL_DEMON_ANIM_INDEX ,DMALL_METAL_ETEMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_MUGENDRAMON_ANIM_INDEX ,DMALL_PIEMON_ANIM_INDEX ,DMALL_PINOCHIMON_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX ,DMALL_PUKUMON_ANIM_INDEX ,DMALL_SABER_LEOMON_ANIM_INDEX ,DMALL_SHIN_MONZAEMON_ANIM_INDEX ,DMALL_VENOM_VAMDEMON_ANIM_INDEX
            },
        },
        // Name: Waru Seadramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AEGISDRAMON_ANIM_INDEX ,DMALL_ANCIENT_MERMAIMON_ANIM_INDEX ,DMALL_BLACK_WAR_GREYMON_ANIM_INDEX ,DMALL_CRES_GARURUMON_ANIM_INDEX ,DMALL_DEMON_ANIM_INDEX ,DMALL_GAIOUMON_ANIM_INDEX ,DMALL_GIGA_SEADRAMON_ANIM_INDEX ,DMALL_LEVIAMON_ANIM_INDEX ,DMALL_MEGIDRAMON_ANIM_INDEX ,DMALL_METAL_ETEMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_METAL_SEADRAMON_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX ,DMALL_PLESIOMON_ANIM_INDEX ,DMALL_PUKUMON_ANIM_INDEX
            },
        },
        // Name: Waspmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_CANNONBEEMON_ANIM_INDEX
            },
        },
        // Name: Were Garurumon (Black)
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_METAL_GARURUMON_BLACK_ANIM_INDEX
            },
        },
        // Name: Were Garurumon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_CRES_GARURUMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX
            },
        },
        // Name: Were Garurumon Sagittarius Mode
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_CRES_GARURUMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX
            },
        },
        // Name: Were Garurumon X
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_METAL_GARURUMON_X_ANIM_INDEX ,DMALL_JESMON_X_ANIM_INDEX ,DMALL_VALDURMON_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX
            },
        },
        // Name: Whamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_METAL_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Witchmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 11,
            .animation_indices = {
                DMALL_ANDIRAMON_DEVA_ANIM_INDEX ,DMALL_ANGEWOMON_ANIM_INDEX ,DMALL_CHIMAIRAMON_ANIM_INDEX ,DMALL_EX_TYRANOMON_ANIM_INDEX ,DMALL_HOLY_ANGEMON_ANIM_INDEX ,DMALL_LADY_DEVIMON_ANIM_INDEX ,DMALL_LILIMON_ANIM_INDEX ,DMALL_MISTYMON_ANIM_INDEX ,DMALL_NEO_DEVIMON_ANIM_INDEX ,DMALL_PAILDRAMON_ANIM_INDEX ,DMALL_SILPHYMON_ANIM_INDEX
            },
        },
        // Name: Wizarmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_MEPHISMON_ANIM_INDEX ,DMALL_MISTYMON_ANIM_INDEX
            },
        },
        // Name: Wizarmon X
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 4,
            .animation_indices = {
                DMALL_RIZE_GREYMON_X_ANIM_INDEX ,DMALL_MONZAEMON_X_ANIM_INDEX ,DMALL_ANOMALOCARIMON_X_ANIM_INDEX ,DMALL_MAMEMON_X_ANIM_INDEX
            },
        },
        // Name: Woodmon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_JYUREIMON_ANIM_INDEX
            },
        },
        // Name: Wormmon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_SHADRAMON_ANIM_INDEX ,DMALL_STINGMON_ANIM_INDEX
            },
        },
        // Name: Xiangpengmon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Xiaomon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_LABRAMON_ANIM_INDEX
            },
        },
        // Name: Xiquemon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_HUANKUNMON_ANIM_INDEX
            },
        },
        // Name: XV-mon (Black)
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 8,
            .animation_indices = {
                DMALL_AERO_V_DRAMON_ANIM_INDEX ,DMALL_ANDROMON_ANIM_INDEX ,DMALL_HOLY_ANGEMON_ANIM_INDEX ,DMALL_MEGADRAMON_ANIM_INDEX ,DMALL_OROCHIMON_ANIM_INDEX ,DMALL_PAILDRAMON_ANIM_INDEX ,DMALL_SKULL_GREYMON_ANIM_INDEX ,DMALL_YATAGARAMON_ANIM_INDEX
            },
        },
        // Name: XV-mon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_PAILDRAMON_ANIM_INDEX
            },
        },
        // Name: Yanmamon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 8,
            .animation_indices = {
                DMALL_ATLUR_KABUTERIMON_RED_ANIM_INDEX ,DMALL_HANGYOMON_ANIM_INDEX ,DMALL_JEWELBEEMON_ANIM_INDEX ,DMALL_LILIMON_ANIM_INDEX ,DMALL_MEGADRAMON_ANIM_INDEX ,DMALL_OKUWAMON_ANIM_INDEX ,DMALL_PICCOLOMON_ANIM_INDEX ,DMALL_PUMPMON_ANIM_INDEX
            },
        },
        // Name: Yarmon
        {
            // Stage: Baby II
            .conditions = { .next_evolution_time_sec = 43200 },
            .stage = animation::animation_dm_evolution_stage_t::BabyII,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_IMPMON_ANIM_INDEX
            },
        },
        // Name: Yatagaramon (2006)
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_BARBAMON_ANIM_INDEX ,DMALL_BELIAL_VAMDEMON_ANIM_INDEX ,DMALL_CHAOSMON_ANIM_INDEX ,DMALL_DARKDRAMON_ANIM_INDEX ,DMALL_GODDRAMON_ANIM_INDEX ,DMALL_GRIFFOMON_ANIM_INDEX ,DMALL_HOUOUMON_ANIM_INDEX ,DMALL_KAZUCHIMON_ANIM_INDEX ,DMALL_KUZUHAMON_ANIM_INDEX ,DMALL_LILITHMON_ANIM_INDEX ,DMALL_METAL_GARURUMON_ANIM_INDEX ,DMALL_METALLICDRAMON_ANIM_INDEX ,DMALL_MINERVAMON_ANIM_INDEX ,DMALL_MIRAGE_GAOGAMON_ANIM_INDEX ,DMALL_OURYUMON_ANIM_INDEX
            },
        },
        // Name: Yatagaramon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 5,
            .animation_indices = {
                DMALL_SAKUYAMON_X_ANIM_INDEX ,DMALL_BEEL_STARMON_X_ANIM_INDEX ,DMALL_VALDURMON_ANIM_INDEX ,DMALL_BELIAL_VAMDEMON_ANIM_INDEX ,DMALL_PLATINUM_NUMEMON_ANIM_INDEX
            },
        },
        // Name: Yihumon
        {
            // Stage: Ultimate
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Ultimate,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Yolkmon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_FLUFFYMON_ANIM_INDEX
            },
        },
        // Name: Youkomon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 8,
            .animation_indices = {
                DMALL_ATLUR_KABUTERIMON_BLUE_ANIM_INDEX ,DMALL_BLACK_RAPIDMON_ANIM_INDEX ,DMALL_CATURAMON_ANIM_INDEX ,DMALL_DEATH_MERAMON_ANIM_INDEX ,DMALL_KYUKIMON_ANIM_INDEX ,DMALL_LADY_DEVIMON_ANIM_INDEX ,DMALL_SKULL_BALUCHIMON_ANIM_INDEX ,DMALL_WERE_GARURUMON_BLACK_ANIM_INDEX
            },
        },
        // Name: Yuki Agumon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 15,
            .animation_indices = {
                DMALL_AIRDRAMON_ANIM_INDEX ,DMALL_DOBERMON_ANIM_INDEX ,DMALL_GEO_GREYMON_ANIM_INDEX ,DMALL_GEREMON_ANIM_INDEX ,DMALL_GREYMON_ANIM_INDEX ,DMALL_GREYMON_BLUE_ANIM_INDEX ,DMALL_GROWMON_ANIM_INDEX ,DMALL_GURURUMON_ANIM_INDEX ,DMALL_HOOKMON_ANIM_INDEX ,DMALL_HYOUGAMON_ANIM_INDEX ,DMALL_ICEMON_ANIM_INDEX ,DMALL_IKKAKUMON_ANIM_INDEX ,DMALL_LEKISMON_ANIM_INDEX ,DMALL_MOJYAMON_ANIM_INDEX ,DMALL_NUMEMON_ANIM_INDEX
            },
        },
        // Name: Yukidarumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_METAL_MAMEMON_ANIM_INDEX
            },
        },
        // Name: Yukimi Botamon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_HIYARIMON_ANIM_INDEX ,DMALL_NYAROMON_ANIM_INDEX
            },
        },
        // Name: Yuramon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_BUDMON_ANIM_INDEX ,DMALL_TANEMON_ANIM_INDEX
            },
        },
        // Name: Zamielmon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_LOTUSMON_ANIM_INDEX
            },
        },
        // Name: Zassoumon
        {
            // Stage: Adult
            .conditions = { .next_evolution_time_sec = 129600 },
            .stage = animation::animation_dm_evolution_stage_t::Adult,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_BLOSSOMON_ANIM_INDEX
            },
        },
        // Name: Zenimon
        {
            // Stage: Child
            .conditions = { .next_evolution_time_sec = 86400 },
            .stage = animation::animation_dm_evolution_stage_t::Child,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Zephagamon ACE
        {
            // Stage: null
            .conditions = { .next_evolution_time_sec = -1 },
            .stage = animation::animation_dm_evolution_stage_t::Unknown,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Zerimon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_GUMMYMON_ANIM_INDEX ,DMALL_GUMMYMON_ANIM_INDEX
            },
        },
        // Name: Zudomon
        {
            // Stage: Perfect
            .conditions = { .next_evolution_time_sec = 172800 },
            .stage = animation::animation_dm_evolution_stage_t::Perfect,
            .num_animation_indices = 2,
            .animation_indices = {
                DMALL_PLESIOMON_ANIM_INDEX ,DMALL_VIKEMON_ANIM_INDEX
            },
        },
        // Name: Zurumon
        {
            // Stage: Baby I
            .conditions = { .next_evolution_time_sec = 600 },
            .stage = animation::animation_dm_evolution_stage_t::BabyI,
            .num_animation_indices = 1,
            .animation_indices = {
                DMALL_PAGUMON_ANIM_INDEX
            },
        },

    };
    static_assert(DMALL_ANIM_COUNT < UINT16_MAX, "anim index does not fit in compact uint16_t");
    animation::animation_evolution_data_t get_dmall_evolution_data(size_t index) {
        using namespace assets;
        assert(LEN_ARRAY(dmall_evol_data_table) == DMALL_ANIM_COUNT);
        assert(index < DMALL_ANIM_COUNT);
        auto result = expand_evolution_data(dmall_evol_data_table[index]);
        return result;
    }

    static constexpr animation::animation_evolution_stage_indices_type_t dmall_evol_stage_babyi_indices[] ASSETS_DMALL_EVOL_DATA_SECTION = {
        DMALL_ALGOMON_BABY_I_ANIM_INDEX,
        DMALL_BOMBMON_ANIM_INDEX,
        DMALL_BOMMON_ANIM_INDEX,
        DMALL_BOTAMON_ANIM_INDEX,
        DMALL_BUBBMON_ANIM_INDEX,
        DMALL_CHIBICKMON_ANIM_INDEX,
        DMALL_CHICOMON_ANIM_INDEX,
        DMALL_CHOROMON_ANIM_INDEX,
        DMALL_COCOMON_ANIM_INDEX,
        DMALL_COTSUCOMON_ANIM_INDEX,
        DMALL_CURIMON_ANIM_INDEX,
        DMALL_DODOMON_ANIM_INDEX,
        DMALL_DOKIMON_ANIM_INDEX,
        DMALL_FUFUMON_ANIM_INDEX,
        DMALL_JYARIMON_ANIM_INDEX,
        DMALL_KEEMON_ANIM_INDEX,
        DMALL_KETOMON_ANIM_INDEX,
        DMALL_KURAMON_ANIM_INDEX,
        DMALL_LEAFMON_ANIM_INDEX,
        DMALL_MOKUMON_ANIM_INDEX,
        DMALL_NYOKIMON_ANIM_INDEX,
        DMALL_PAFUMON_ANIM_INDEX,
        DMALL_PAOMON_ANIM_INDEX,
        DMALL_PETITMON_ANIM_INDEX,
        DMALL_PIPIMON_ANIM_INDEX,
        DMALL_PITCHMON_ANIM_INDEX,
        DMALL_POPOMON_ANIM_INDEX,
        DMALL_POYOMON_ANIM_INDEX,
        DMALL_PUNIMON_ANIM_INDEX,
        DMALL_PUPUMON_ANIM_INDEX,
        DMALL_PURURUMON_ANIM_INDEX,
        DMALL_PUSUMON_ANIM_INDEX,
        DMALL_PUTTIMON_ANIM_INDEX,
        DMALL_PUYOMON_ANIM_INDEX,
        DMALL_PYONMON_ANIM_INDEX,
        DMALL_RELEMON_ANIM_INDEX,
        DMALL_SUNAMON_ANIM_INDEX,
        DMALL_TSUBUMON_ANIM_INDEX,
        DMALL_YOLKMON_ANIM_INDEX,
        DMALL_YUKIMI_BOTAMON_ANIM_INDEX,
        DMALL_YURAMON_ANIM_INDEX,
        DMALL_ZERIMON_ANIM_INDEX,
        DMALL_ZURUMON_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t dmall_evol_stage_babyii_indices[] ASSETS_DMALL_EVOL_DATA_SECTION = {
        DMALL_ALGOMON_BABY_II_ANIM_INDEX,
        DMALL_ARKADIMON_BABY_ANIM_INDEX,
        DMALL_BABYDMON_ANIM_INDEX,
        DMALL_BIBIMON_ANIM_INDEX,
        DMALL_BUDMON_ANIM_INDEX,
        DMALL_CAPRIMON_ANIM_INDEX,
        DMALL_CHIBIMON_ANIM_INDEX,
        DMALL_CHICCHIMON_ANIM_INDEX,
        DMALL_CHOCOMON_ANIM_INDEX,
        DMALL_CUPIMON_ANIM_INDEX,
        DMALL_DORIMON_ANIM_INDEX,
        DMALL_FLUFFYMON_ANIM_INDEX,
        DMALL_GIGIMON_ANIM_INDEX,
        DMALL_GOROMON_ANIM_INDEX,
        DMALL_GUMMYMON_ANIM_INDEX,
        DMALL_HIYARIMON_ANIM_INDEX,
        DMALL_HOPMON_ANIM_INDEX,
        DMALL_KAKKINMON_ANIM_INDEX,
        DMALL_KODOKUGUMON_BABY_ANIM_INDEX,
        DMALL_KOROMON_ANIM_INDEX,
        DMALL_KOZENIMON_ANIM_INDEX,
        DMALL_KYAROMON_ANIM_INDEX,
        DMALL_KYOKYOMON_ANIM_INDEX,
        DMALL_MEICOOMON_BABY_ANIM_INDEX,
        DMALL_MINOMON_ANIM_INDEX,
        DMALL_MOCHIMON_ANIM_INDEX,
        DMALL_MONIMON_ANIM_INDEX,
        DMALL_MOONMON_ANIM_INDEX,
        DMALL_NYAROMON_ANIM_INDEX,
        DMALL_PAGUMON_ANIM_INDEX,
        DMALL_PETI_MERAMON_ANIM_INDEX,
        DMALL_PICKMON_ANIM_INDEX,
        DMALL_POKOMON_ANIM_INDEX,
        DMALL_POROMON_ANIM_INDEX,
        DMALL_PUKAMON_ANIM_INDEX,
        DMALL_PUROROMON_ANIM_INDEX,
        DMALL_PUSURIMON_ANIM_INDEX,
        DMALL_PYOCOMON_ANIM_INDEX,
        DMALL_SUNMON_ANIM_INDEX,
        DMALL_SUZUMON_ANIM_INDEX,
        DMALL_TANEMON_ANIM_INDEX,
        DMALL_TOKOMON_ANIM_INDEX,
        DMALL_TOKOMON_X_ANIM_INDEX,
        DMALL_TORIKARA_BALLMON_ANIM_INDEX,
        DMALL_TSUMEMON_ANIM_INDEX,
        DMALL_TUNOMON_ANIM_INDEX,
        DMALL_UPAMON_ANIM_INDEX,
        DMALL_WANYAMON_ANIM_INDEX,
        DMALL_XIAOMON_ANIM_INDEX,
        DMALL_YARMON_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t dmall_evol_stage_child_indices[] ASSETS_DMALL_EVOL_DATA_SECTION = {
        DMALL_AGUMON_2006_ANIM_INDEX,
        DMALL_AGUMON_BLACK_ANIM_INDEX,
        DMALL_AGUMON_BLACK_X_ANIM_INDEX,
        DMALL_AGUMON_ANIM_INDEX,
        DMALL_AGUMON_X_ANIM_INDEX,
        DMALL_ALGOMON_CHILD_ANIM_INDEX,
        DMALL_ALRAUMON_ANIM_INDEX,
        DMALL_ARKADIMON_CHILD_ANIM_INDEX,
        DMALL_ARMADIMON_ANIM_INDEX,
        DMALL_BAKUMON_ANIM_INDEX,
        DMALL_BEARMON_ANIM_INDEX,
        DMALL_BETAMON_ANIM_INDEX,
        DMALL_BETAMON_X_ANIM_INDEX,
        DMALL_BLACK_GUILMON_ANIM_INDEX,
        DMALL_BLUCOMON_ANIM_INDEX,
        DMALL_CANDMON_ANIM_INDEX,
        DMALL_CLEAR_AGUMON_ANIM_INDEX,
        DMALL_COMMANDRAMON_ANIM_INDEX,
        DMALL_CORONAMON_ANIM_INDEX,
        DMALL_DOKUNEMON_ANIM_INDEX,
        DMALL_DORUMON_ANIM_INDEX,
        DMALL_DRACOMON_X_ANIM_INDEX,
        DMALL_DRACUMON_ANIM_INDEX,
        DMALL_DUSKMON_ANIM_INDEX,
        DMALL_EBI_BURGAMON_ANIM_INDEX,
        DMALL_EKAKIMON_ANIM_INDEX,
        DMALL_ELECMON_ANIM_INDEX,
        DMALL_ELECMON_VIOLET_ANIM_INDEX,
        DMALL_ELIZAMON_ANIM_INDEX,
        DMALL_FALCOMON_ANIM_INDEX,
        DMALL_FLORAMON_ANIM_INDEX,
        DMALL_FUNBEEMON_ANIM_INDEX,
        DMALL_GABUMON_BLACK_ANIM_INDEX,
        DMALL_GABUMON_ANIM_INDEX,
        DMALL_GABUMON_X_ANIM_INDEX,
        DMALL_GAMMAMON_ANIM_INDEX,
        DMALL_GANIMON_ANIM_INDEX,
        DMALL_GAOMON_ANIM_INDEX,
        DMALL_GAZIMON_ANIM_INDEX,
        DMALL_GAZIMON_X_ANIM_INDEX,
        DMALL_GEKKOMON_ANIM_INDEX,
        DMALL_GHOSTMON_ANIM_INDEX,
        DMALL_GIZAMON_ANIM_INDEX,
        DMALL_GOMAMON_ANIM_INDEX,
        DMALL_GOMAMON_X_ANIM_INDEX,
        DMALL_GOTTSUMON_ANIM_INDEX,
        DMALL_GUILMON_ANIM_INDEX,
        DMALL_GUILMON_X_ANIM_INDEX,
        DMALL_GUMDRAMON_ANIM_INDEX,
        DMALL_HACKMON_ANIM_INDEX,
        DMALL_HAGURUMON_ANIM_INDEX,
        DMALL_HAWKMON_ANIM_INDEX,
        DMALL_HERISSMON_ANIM_INDEX,
        DMALL_HYOKOMON_ANIM_INDEX,
        DMALL_IMPMON_ANIM_INDEX,
        DMALL_IMPMON_X_ANIM_INDEX,
        DMALL_JAZAMON_ANIM_INDEX,
        DMALL_JELLYMON_ANIM_INDEX,
        DMALL_JUNKMON_ANIM_INDEX,
        DMALL_KAMEMON_ANIM_INDEX,
        DMALL_KERAMON_ANIM_INDEX,
        DMALL_KERAMON_X_ANIM_INDEX,
        DMALL_KOEMON_ANIM_INDEX,
        DMALL_KOKABUTERIMON_ANIM_INDEX,
        DMALL_KOKUWAMON_ANIM_INDEX,
        DMALL_KOKUWAMON_X_ANIM_INDEX,
        DMALL_KUNEMON_ANIM_INDEX,
        DMALL_LABRAMON_ANIM_INDEX,
        DMALL_LALAMON_ANIM_INDEX,
        DMALL_LOPMON_ANIM_INDEX,
        DMALL_LOPMON_X_ANIM_INDEX,
        DMALL_LUCEMON_ANIM_INDEX,
        DMALL_LUDOMON_ANIM_INDEX,
        DMALL_LUNAMON_ANIM_INDEX,
        DMALL_MEICOOMON_CHILD_ANIM_INDEX,
        DMALL_MORPHOMON_ANIM_INDEX,
        DMALL_MUCHOMON_ANIM_INDEX,
        DMALL_MUSHMON_ANIM_INDEX,
        DMALL_OTAMAMON_ANIM_INDEX,
        DMALL_OTAMAMON_RED_ANIM_INDEX,
        DMALL_OTAMAMON_X_ANIM_INDEX,
        DMALL_PALMON_ANIM_INDEX,
        DMALL_PALMON_X_ANIM_INDEX,
        DMALL_PATAMON_ANIM_INDEX,
        DMALL_PENMON_ANIM_INDEX,
        DMALL_PETIT_MAMON_ANIM_INDEX,
        DMALL_PHASCOMON_ANIM_INDEX,
        DMALL_PICO_DEVIMON_ANIM_INDEX,
        DMALL_PIYOMON_ANIM_INDEX,
        DMALL_PLOTMON_ANIM_INDEX,
        DMALL_PLOTMON_X_ANIM_INDEX,
        DMALL_POMUMON_ANIM_INDEX,
        DMALL_PULSEMON_ANIM_INDEX,
        DMALL_RENAMON_ANIM_INDEX,
        DMALL_RENAMON_X_ANIM_INDEX,
        DMALL_RYUDAMON_ANIM_INDEX,
        DMALL_SANGOMON_ANIM_INDEX,
        DMALL_SANTA_AGUMON_ANIM_INDEX,
        DMALL_SHAKOMON_ANIM_INDEX,
        DMALL_SHAKOMON_X_ANIM_INDEX,
        DMALL_SHOEMON_ANIM_INDEX,
        DMALL_SISTERMON_BLANC_AWAKENED_ANIM_INDEX,
        DMALL_SISTERMON_BLANC_ANIM_INDEX,
        DMALL_SOLARMON_ANIM_INDEX,
        DMALL_SUNARIZAMON_ANIM_INDEX,
        DMALL_SWIMMON_ANIM_INDEX,
        DMALL_TENTOMON_ANIM_INDEX,
        DMALL_TERRIERMON_ASSISTANT_ANIM_INDEX,
        DMALL_TERRIERMON_ANIM_INDEX,
        DMALL_TERRIERMON_X_ANIM_INDEX,
        DMALL_TINKERMON_ANIM_INDEX,
        DMALL_TOY_AGUMON_BLACK_ANIM_INDEX,
        DMALL_TOY_AGUMON_ANIM_INDEX,
        DMALL_TUKAIMON_ANIM_INDEX,
        DMALL_V_MON_ANIM_INDEX,
        DMALL_VORVOMON_ANIM_INDEX,
        DMALL_WORMMON_ANIM_INDEX,
        DMALL_YUKI_AGUMON_ANIM_INDEX,
        DMALL_ZENIMON_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t dmall_evol_stage_adult_indices[] ASSETS_DMALL_EVOL_DATA_SECTION = {
        DMALL_AEGIOMON_ANIM_INDEX,
        DMALL_AIRDRAMON_ANIM_INDEX,
        DMALL_AKATORIMON_ANIM_INDEX,
        DMALL_ALGOMON_ADULT_ANIM_INDEX,
        DMALL_ALLOMON_X_ANIM_INDEX,
        DMALL_ANGEMON_ANIM_INDEX,
        DMALL_ANKYLOMON_ANIM_INDEX,
        DMALL_AQUILAMON_ANIM_INDEX,
        DMALL_ARKADIMON_ADULT_ANIM_INDEX,
        DMALL_ARMA_LIZAMON_ANIM_INDEX,
        DMALL_ARRESTERDRAMON_ANIM_INDEX,
        DMALL_ATAMADEKACHIMON_ANIM_INDEX,
        DMALL_BABOONGAMON_ANIM_INDEX,
        DMALL_BAKEMON_ANIM_INDEX,
        DMALL_BIRDRAMON_ANIM_INDEX,
        DMALL_BITMON_ANIM_INDEX,
        DMALL_BLACK_GALGOMON_ANIM_INDEX,
        DMALL_BLACK_GAOGAMON_ANIM_INDEX,
        DMALL_BLACK_GROWMON_ANIM_INDEX,
        DMALL_BLACK_TAILMON_ANIM_INDEX,
        DMALL_BLADE_KUWAGAMON_ANIM_INDEX,
        DMALL_BULKMON_ANIM_INDEX,
        DMALL_BURGERMON_MAMA_ANIM_INDEX,
        DMALL_BURGERMON_PAPA_ANIM_INDEX,
        DMALL_CENTALMON_ANIM_INDEX,
        DMALL_CHAMBLEMON_ANIM_INDEX,
        DMALL_CHRYSALIMON_ANIM_INDEX,
        DMALL_CLOCKMON_ANIM_INDEX,
        DMALL_COCKATRIMON_ANIM_INDEX,
        DMALL_COELAMON_ANIM_INDEX,
        DMALL_CYCLOMON_ANIM_INDEX,
        DMALL_DAMEMON_ANIM_INDEX,
        DMALL_DARK_TYRANOMON_ANIM_INDEX,
        DMALL_DARK_TYRANOMON_X_ANIM_INDEX,
        DMALL_DEATH_X_DORUGAMON_ANIM_INDEX,
        DMALL_DELTAMON_ANIM_INDEX,
        DMALL_DEVIDRAMON_ANIM_INDEX,
        DMALL_DEVIMON_ANIM_INDEX,
        DMALL_DIATRYMON_ANIM_INDEX,
        DMALL_DIGINORIMON_ANIM_INDEX,
        DMALL_DIMETROMON_ANIM_INDEX,
        DMALL_DINOHUMON_ANIM_INDEX,
        DMALL_DOBERMON_ANIM_INDEX,
        DMALL_DOGMON_ANIM_INDEX,
        DMALL_DOKUGUMON_ANIM_INDEX,
        DMALL_DORUGAMON_ANIM_INDEX,
        DMALL_DRIMOGEMON_ANIM_INDEX,
        DMALL_EBIDRAMON_ANIM_INDEX,
        DMALL_EOSMON_ADULT_ANIM_INDEX,
        DMALL_EXERMON_ANIM_INDEX,
        DMALL_FILMON_ANIM_INDEX,
        DMALL_FIRAMON_ANIM_INDEX,
        DMALL_FLA_WIZARMON_ANIM_INDEX,
        DMALL_FLYMON_ANIM_INDEX,
        DMALL_FUGAMON_ANIM_INDEX,
        DMALL_GALGOMON_ANIM_INDEX,
        DMALL_GAOGAMON_ANIM_INDEX,
        DMALL_GARGOMON_ANIM_INDEX,
        DMALL_GARURUMON_BLACK_ANIM_INDEX,
        DMALL_GARURUMON_ANIM_INDEX,
        DMALL_GAWAPPAMON_ANIM_INDEX,
        DMALL_GEKOMON_ANIM_INDEX,
        DMALL_GEO_GREYMON_ANIM_INDEX,
        DMALL_GEREMON_ANIM_INDEX,
        DMALL_GESOMON_ANIM_INDEX,
        DMALL_GINKAKUMON_ANIM_INDEX,
        DMALL_GINRYUMON_ANIM_INDEX,
        DMALL_GOKIMON_ANIM_INDEX,
        DMALL_GOLD_NUMEMON_ANIM_INDEX,
        DMALL_GOLD_V_DRAMON_ANIM_INDEX,
        DMALL_GOLEMON_ANIM_INDEX,
        DMALL_GREYMON_2010_ANIM_INDEX,
        DMALL_GREYMON_BLUE_ANIM_INDEX,
        DMALL_GREYMON_ANIM_INDEX,
        DMALL_GREYMON_X_ANIM_INDEX,
        DMALL_GROWMON_ORANGE_ANIM_INDEX,
        DMALL_GROWMON_ANIM_INDEX,
        DMALL_GROWMON_X_ANIM_INDEX,
        DMALL_GRYZMON_ANIM_INDEX,
        DMALL_GUARDROMON_GOLD_ANIM_INDEX,
        DMALL_GUARDROMON_ANIM_INDEX,
        DMALL_GURURUMON_ANIM_INDEX,
        DMALL_HANUMON_ANIM_INDEX,
        DMALL_HONEYBEEMON_ANIM_INDEX,
        DMALL_HOOKMON_ANIM_INDEX,
        DMALL_HYOUGAMON_ANIM_INDEX,
        DMALL_ICE_DEVIMON_ANIM_INDEX,
        DMALL_ICEMON_ANIM_INDEX,
        DMALL_IGAMON_ANIM_INDEX,
        DMALL_IKKAKUMON_ANIM_INDEX,
        DMALL_JAZARDMON_ANIM_INDEX,
        DMALL_KABUTERIMON_ANIM_INDEX,
        DMALL_KARATUKI_NUMEMON_ANIM_INDEX,
        DMALL_KIWIMON_ANIM_INDEX,
        DMALL_KOMONDOMON_ANIM_INDEX,
        DMALL_KOUGAMON_ANIM_INDEX,
        DMALL_KUWAGAMON_ANIM_INDEX,
        DMALL_KUWAGAMON_X_ANIM_INDEX,
        DMALL_KYUBIMON_ANIM_INDEX,
        DMALL_KYUBIMON_SILVER_ANIM_INDEX,
        DMALL_LAVORVOMON_ANIM_INDEX,
        DMALL_LEKISMON_ANIM_INDEX,
        DMALL_LEOMON_ANIM_INDEX,
        DMALL_LEOMON_X_ANIM_INDEX,
        DMALL_LYNXMON_ANIM_INDEX,
        DMALL_MACHMON_ANIM_INDEX,
        DMALL_MAD_LEOMON_ANIM_INDEX,
        DMALL_MAGNAMON_ANIM_INDEX,
        DMALL_MANTARAYMON_X_ANIM_INDEX,
        DMALL_MECHANORIMON_ANIM_INDEX,
        DMALL_MEICOOMON_ANIM_INDEX,
        DMALL_MERAMON_ANIM_INDEX,
        DMALL_MERAMON_X_ANIM_INDEX,
        DMALL_MIKEMON_ANIM_INDEX,
        DMALL_MIMICMON_ANIM_INDEX,
        DMALL_MOJYAMON_ANIM_INDEX,
        DMALL_MONOCHROMON_ANIM_INDEX,
        DMALL_MONOCHROMON_X_ANIM_INDEX,
        DMALL_MORI_SHELLMON_ANIM_INDEX,
        DMALL_MOTHMON_ANIM_INDEX,
        DMALL_NANIMON_ANIM_INDEX,
        DMALL_NEFERTIMON_X_ANIM_INDEX,
        DMALL_NISE_DRIMOGEMON_ANIM_INDEX,
        DMALL_NUMEMON_ANIM_INDEX,
        DMALL_NUMEMON_X_ANIM_INDEX,
        DMALL_OCTMON_ANIM_INDEX,
        DMALL_OGREMON_ANIM_INDEX,
        DMALL_OGREMON_X_ANIM_INDEX,
        DMALL_OMEKAMON_ANIM_INDEX,
        DMALL_ORCAMON_ANIM_INDEX,
        DMALL_OWLMON_ANIM_INDEX,
        DMALL_PALEDRAMON_ANIM_INDEX,
        DMALL_PARASAURMON_ANIM_INDEX,
        DMALL_PEGASMON_ANIM_INDEX,
        DMALL_PEGASMON_X_ANIM_INDEX,
        DMALL_PETERMON_ANIM_INDEX,
        DMALL_PIDMON_ANIM_INDEX,
        DMALL_PLATINUM_SCUMON_ANIM_INDEX,
        DMALL_PONCHOMON_ANIM_INDEX,
        DMALL_PORCUPAMON_ANIM_INDEX,
        DMALL_PTERANOMON_X_ANIM_INDEX,
        DMALL_PUBLIMON_ANIM_INDEX,
        DMALL_PUNKMON_ANIM_INDEX,
        DMALL_RAPIDMON_ARMOR_ANIM_INDEX,
        DMALL_RAPIDMON_ANIM_INDEX,
        DMALL_RAPTORDRAMON_ANIM_INDEX,
        DMALL_RAREMON_ANIM_INDEX,
        DMALL_RED_V_DRAMON_ANIM_INDEX,
        DMALL_RED_VEGIMON_ANIM_INDEX,
        DMALL_REPPAMON_ANIM_INDEX,
        DMALL_RHINOMON_ANIM_INDEX,
        DMALL_RHINOMON_X_ANIM_INDEX,
        DMALL_RUKAMON_ANIM_INDEX,
        DMALL_SABERDRAMON_ANIM_INDEX,
        DMALL_SAND_YANMAMON_ANIM_INDEX,
        DMALL_SANGLOUPMON_ANIM_INDEX,
        DMALL_SCUMON_ANIM_INDEX,
        DMALL_SEADRAMON_ANIM_INDEX,
        DMALL_SEADRAMON_X_ANIM_INDEX,
        DMALL_SEARCHMON_ANIM_INDEX,
        DMALL_SHADRAMON_ANIM_INDEX,
        DMALL_SHEEPMON_ANIM_INDEX,
        DMALL_SHELLMON_ANIM_INDEX,
        DMALL_SHIMA_UNIMON_ANIM_INDEX,
        DMALL_SHOESHOEMON_ANIM_INDEX,
        DMALL_SHOUTMON_X2_ANIM_INDEX,
        DMALL_SHOUTMON_X3_ANIM_INDEX,
        DMALL_SIESAMON_ANIM_INDEX,
        DMALL_SIESAMON_X_ANIM_INDEX,
        DMALL_SISTERMON_NOIR_ANIM_INDEX,
        DMALL_SKULL_KNIGHTMON_ANIM_INDEX,
        DMALL_SNIMON_ANIM_INDEX,
        DMALL_SORCERIMON_ANIM_INDEX,
        DMALL_SOULMON_ANIM_INDEX,
        DMALL_STARMON_ANIM_INDEX,
        DMALL_STINGMON_ANIM_INDEX,
        DMALL_SUNFLOWMON_ANIM_INDEX,
        DMALL_SWANMON_ANIM_INDEX,
        DMALL_TAILMON_ANIM_INDEX,
        DMALL_TAILMON_X_ANIM_INDEX,
        DMALL_TANKMON_ANIM_INDEX,
        DMALL_TARGETMON_ANIM_INDEX,
        DMALL_THUNDERBALLMON_ANIM_INDEX,
        DMALL_TIA_LUDOMON_ANIM_INDEX,
        DMALL_TOBIUMON_ANIM_INDEX,
        DMALL_TOBUCATMON_ANIM_INDEX,
        DMALL_TOGEMON_ANIM_INDEX,
        DMALL_TOGEMON_X_ANIM_INDEX,
        DMALL_TORTAMON_ANIM_INDEX,
        DMALL_TROOPMON_ANIM_INDEX,
        DMALL_TUCHIDARUMON_ANIM_INDEX,
        DMALL_TURUIEMON_ANIM_INDEX,
        DMALL_TUSKMON_ANIM_INDEX,
        DMALL_TUWARMON_ANIM_INDEX,
        DMALL_TYLOMON_X_ANIM_INDEX,
        DMALL_TYRANOMON_ANIM_INDEX,
        DMALL_TYRANOMON_X_ANIM_INDEX,
        DMALL_UNIMON_ANIM_INDEX,
        DMALL_V_DRAMON_BLACK_ANIM_INDEX,
        DMALL_V_DRAMON_ANIM_INDEX,
        DMALL_VEGIMON_ANIM_INDEX,
        DMALL_VELGRMON_ANIM_INDEX,
        DMALL_WASPMON_ANIM_INDEX,
        DMALL_WHAMON_ANIM_INDEX,
        DMALL_WITCHMON_ANIM_INDEX,
        DMALL_WIZARMON_ANIM_INDEX,
        DMALL_WIZARMON_X_ANIM_INDEX,
        DMALL_WOODMON_ANIM_INDEX,
        DMALL_XIQUEMON_ANIM_INDEX,
        DMALL_XV_MON_BLACK_ANIM_INDEX,
        DMALL_XV_MON_ANIM_INDEX,
        DMALL_YANMAMON_ANIM_INDEX,
        DMALL_YOUKOMON_ANIM_INDEX,
        DMALL_YUKIDARUMON_ANIM_INDEX,
        DMALL_ZASSOUMON_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t dmall_evol_stage_perfect_indices[] ASSETS_DMALL_EVOL_DATA_SECTION = {
        DMALL_AERO_V_DRAMON_ANIM_INDEX,
        DMALL_AJATARMON_ANIM_INDEX,
        DMALL_ANDIRAMON_DEVA_ANIM_INDEX,
        DMALL_ANDIRAMON_ANIM_INDEX,
        DMALL_ANDROMON_ANIM_INDEX,
        DMALL_ANGEWOMON_ANIM_INDEX,
        DMALL_ANGEWOMON_X_ANIM_INDEX,
        DMALL_ANOMALOCARIMON_ANIM_INDEX,
        DMALL_ANOMALOCARIMON_X_ANIM_INDEX,
        DMALL_ARCHNEMON_ANIM_INDEX,
        DMALL_ARKADIMON_PERFECT_ANIM_INDEX,
        DMALL_ASTAMON_ANIM_INDEX,
        DMALL_ASURAMON_ANIM_INDEX,
        DMALL_ATLUR_KABUTERIMON_BLUE_ANIM_INDEX,
        DMALL_ATLUR_KABUTERIMON_RED_ANIM_INDEX,
        DMALL_BAALMON_ANIM_INDEX,
        DMALL_BEOWOLFMON_ANIM_INDEX,
        DMALL_BIG_MAMEMON_ANIM_INDEX,
        DMALL_BLACK_KING_NUMEMON_ANIM_INDEX,
        DMALL_BLACK_MACH_GAOGAMON_ANIM_INDEX,
        DMALL_BLACK_MEGALO_GROWMON_ANIM_INDEX,
        DMALL_BLACK_RAPIDMON_ANIM_INDEX,
        DMALL_BLOSSOMON_ANIM_INDEX,
        DMALL_BLUE_MERAMON_ANIM_INDEX,
        DMALL_BOUTMON_ANIM_INDEX,
        DMALL_CANNONBEEMON_ANIM_INDEX,
        DMALL_CATCH_MAMEMON_ANIM_INDEX,
        DMALL_CATURAMON_ANIM_INDEX,
        DMALL_CERBERUMON_X_ANIM_INDEX,
        DMALL_CHAPEROMON_ANIM_INDEX,
        DMALL_CHIMAIRAMON_ANIM_INDEX,
        DMALL_CHO_HAKKAIMON_ANIM_INDEX,
        DMALL_CLIMBMON_ANIM_INDEX,
        DMALL_CRESCEMON_ANIM_INDEX,
        DMALL_CRYS_PALEDRAMON_ANIM_INDEX,
        DMALL_CYBERDRAMON_2010_ANIM_INDEX,
        DMALL_CYBERDRAMON_ANIM_INDEX,
        DMALL_CYBERDRAMON_X_ANIM_INDEX,
        DMALL_DAGOMON_ANIM_INDEX,
        DMALL_DARK_KNIGHTMON_ANIM_INDEX,
        DMALL_DARK_SUPERSTARMON_ANIM_INDEX,
        DMALL_DEATH_MERAMON_ANIM_INDEX,
        DMALL_DELUMON_ANIM_INDEX,
        DMALL_DIGITAMAMON_ANIM_INDEX,
        DMALL_DIVEMON_ANIM_INDEX,
        DMALL_DORUGUREMON_ANIM_INDEX,
        DMALL_DURAMON_ANIM_INDEX,
        DMALL_ENTMON_ANIM_INDEX,
        DMALL_ETEMON_ANIM_INDEX,
        DMALL_EX_TYRANOMON_ANIM_INDEX,
        DMALL_FANTOMON_ANIM_INDEX,
        DMALL_FLAREMON_ANIM_INDEX,
        DMALL_FROZOMON_ANIM_INDEX,
        DMALL_GARUDAMON_ANIM_INDEX,
        DMALL_GARUDAMON_X_ANIM_INDEX,
        DMALL_GERBEMON_ANIM_INDEX,
        DMALL_GHILLIEDHUMON_ANIM_INDEX,
        DMALL_GIGADRAMON_ANIM_INDEX,
        DMALL_GIROMON_ANIM_INDEX,
        DMALL_GOGMAMON_ANIM_INDEX,
        DMALL_GRADEMON_ANIM_INDEX,
        DMALL_GRAPPU_LEOMON_ANIM_INDEX,
        DMALL_GREAT_KING_SCUMON_ANIM_INDEX,
        DMALL_GUSOKUMON_ANIM_INDEX,
        DMALL_GYUKIMON_ANIM_INDEX,
        DMALL_HANGYOMON_ANIM_INDEX,
        DMALL_HISYARYUMON_ANIM_INDEX,
        DMALL_HOLY_ANGEMON_ANIM_INDEX,
        DMALL_HUANKUNMON_ANIM_INDEX,
        DMALL_INFERMON_ANIM_INDEX,
        DMALL_INSEKIMON_ANIM_INDEX,
        DMALL_JAZARICHMON_ANIM_INDEX,
        DMALL_JEWELBEEMON_ANIM_INDEX,
        DMALL_JYAGAMON_ANIM_INDEX,
        DMALL_JYUREIMON_ANIM_INDEX,
        DMALL_KAISER_LEOMON_ANIM_INDEX,
        DMALL_KNIGHTMON_ANIM_INDEX,
        DMALL_KYUKIMON_ANIM_INDEX,
        DMALL_LADY_DEVIMON_ANIM_INDEX,
        DMALL_LADY_DEVIMON_X_ANIM_INDEX,
        DMALL_LAMIAMON_ANIM_INDEX,
        DMALL_LAVOGARITAMON_ANIM_INDEX,
        DMALL_LILAMON_ANIM_INDEX,
        DMALL_LILIMON_ANIM_INDEX,
        DMALL_LILIMON_X_ANIM_INDEX,
        DMALL_LOCOMON_ANIM_INDEX,
        DMALL_LOUDMON_ANIM_INDEX,
        DMALL_LUCEMON_FALLDOWN_MODE_ANIM_INDEX,
        DMALL_MACH_GAOGAMON_ANIM_INDEX,
        DMALL_MAJIRAMON_ANIM_INDEX,
        DMALL_MAMEMON_ANIM_INDEX,
        DMALL_MAMEMON_X_ANIM_INDEX,
        DMALL_MAMETYRAMON_ANIM_INDEX,
        DMALL_MAMMON_ANIM_INDEX,
        DMALL_MAMMON_X_ANIM_INDEX,
        DMALL_MANTICOREMON_ANIM_INDEX,
        DMALL_MARIN_BULLMON_ANIM_INDEX,
        DMALL_MARIN_CHIMAIRAMON_ANIM_INDEX,
        DMALL_MARIN_DEVIMON_ANIM_INDEX,
        DMALL_MASTER_TYRANOMON_ANIM_INDEX,
        DMALL_MEGADRAMON_ANIM_INDEX,
        DMALL_MEGALO_GROWMON_ORANGE_ANIM_INDEX,
        DMALL_MEGALO_GROWMON_ANIM_INDEX,
        DMALL_MEGALO_GROWMON_X_ANIM_INDEX,
        DMALL_MEGA_SEADRAMON_ANIM_INDEX,
        DMALL_MEGA_SEADRAMON_X_ANIM_INDEX,
        DMALL_MEICRACKMON_ANIM_INDEX,
        DMALL_MEICRACKMON_VICIOUS_MODE_ANIM_INDEX,
        DMALL_MEPHISMON_ANIM_INDEX,
        DMALL_MEPHISMON_X_ANIM_INDEX,
        DMALL_MERMAIMON_ANIM_INDEX,
        DMALL_METAL_FANTOMON_ANIM_INDEX,
        DMALL_METAL_GREYMON_ALTEROUS_MODE_ANIM_INDEX,
        DMALL_METAL_GREYMON_ANIM_INDEX,
        DMALL_METAL_GREYMON_VIRUS_ANIM_INDEX,
        DMALL_METAL_GREYMON_VIRUS_X_ANIM_INDEX,
        DMALL_METAL_GREYMON_X_ANIM_INDEX,
        DMALL_METALLIFE_KUWAGAMON_ANIM_INDEX,
        DMALL_METAL_MAMEMON_ANIM_INDEX,
        DMALL_METAL_MAMEMON_X_ANIM_INDEX,
        DMALL_METAL_TYRANOMON_ANIM_INDEX,
        DMALL_METAL_TYRANOMON_X_ANIM_INDEX,
        DMALL_MISTYMON_ANIM_INDEX,
        DMALL_MONARCH_LIZAMON_ANIM_INDEX,
        DMALL_MONZAEMON_ANIM_INDEX,
        DMALL_MONZAEMON_X_ANIM_INDEX,
        DMALL_NANOMON_ANIM_INDEX,
        DMALL_NEO_DEVIMON_ANIM_INDEX,
        DMALL_OBOROMON_ANIM_INDEX,
        DMALL_OKUWAMON_ANIM_INDEX,
        DMALL_OKUWAMON_X_ANIM_INDEX,
        DMALL_OLEAMON_ANIM_INDEX,
        DMALL_OMEGA_SHOUTMON_X_ANIM_INDEX,
        DMALL_OROCHIMON_ANIM_INDEX,
        DMALL_PAILDRAMON_ANIM_INDEX,
        DMALL_PANDAMON_ANIM_INDEX,
        DMALL_PANJYAMON_ANIM_INDEX,
        DMALL_PANJYAMON_X_ANIM_INDEX,
        DMALL_PARROTMON_ANIM_INDEX,
        DMALL_PETALDRAMON_ANIM_INDEX,
        DMALL_PICCOLOMON_ANIM_INDEX,
        DMALL_PIRANIMON_ANIM_INDEX,
        DMALL_PISTMON_ANIM_INDEX,
        DMALL_PUMPMON_ANIM_INDEX,
        DMALL_RAIHIMON_ANIM_INDEX,
        DMALL_RAIJI_LUDOMON_ANIM_INDEX,
        DMALL_RARE_RAREMON_ANIM_INDEX,
        DMALL_REBELLIMON_ANIM_INDEX,
        DMALL_RIZE_GREYMON_ANIM_INDEX,
        DMALL_RIZE_GREYMON_X_ANIM_INDEX,
        DMALL_SAGOMON_ANIM_INDEX,
        DMALL_SAVIOR_HACKMON_ANIM_INDEX,
        DMALL_SCORPIOMON_ANIM_INDEX,
        DMALL_SHAWUJINMON_ANIM_INDEX,
        DMALL_SHOOTMON_ANIM_INDEX,
        DMALL_SILPHYMON_ANIM_INDEX,
        DMALL_SIRENMON_ANIM_INDEX,
        DMALL_SKULL_BALUCHIMON_ANIM_INDEX,
        DMALL_SKULL_GREYMON_ANIM_INDEX,
        DMALL_SKULL_SEADRAMON_ANIM_INDEX,
        DMALL_STIFFILMON_ANIM_INDEX,
        DMALL_SUPERSTARMON_ANIM_INDEX,
        DMALL_TEKKAMON_ANIM_INDEX,
        DMALL_TONOSAMA_GEKOMON_ANIM_INDEX,
        DMALL_TRICERAMON_ANIM_INDEX,
        DMALL_TRICERAMON_X_ANIM_INDEX,
        DMALL_VADEMON_ANIM_INDEX,
        DMALL_VAMDEMON_ANIM_INDEX,
        DMALL_VAMDEMON_X_ANIM_INDEX,
        DMALL_VERMILLIMON_ANIM_INDEX,
        DMALL_VULTUREMON_ANIM_INDEX,
        DMALL_WARU_MONZAEMON_ANIM_INDEX,
        DMALL_WARU_SEADRAMON_ANIM_INDEX,
        DMALL_WERE_GARURUMON_BLACK_ANIM_INDEX,
        DMALL_WERE_GARURUMON_ANIM_INDEX,
        DMALL_WERE_GARURUMON_SAGITTARIUS_MODE_ANIM_INDEX,
        DMALL_WERE_GARURUMON_X_ANIM_INDEX,
        DMALL_YATAGARAMON_2006_ANIM_INDEX,
        DMALL_YATAGARAMON_ANIM_INDEX,
        DMALL_ZAMIELMON_ANIM_INDEX,
        DMALL_ZUDOMON_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t dmall_evol_stage_ultimate_indices[] ASSETS_DMALL_EVOL_DATA_SECTION = {
        DMALL_AEGISDRAMON_ANIM_INDEX,
        DMALL_AGUMON_YUKI_NO_KIZUNA_ANIM_INDEX,
        DMALL_ALGOMON_ULTIMATE_ANIM_INDEX,
        DMALL_ALPHAMON_OURYUKEN_ANIM_INDEX,
        DMALL_ALPHAMON_ANIM_INDEX,
        DMALL_ANCIENT_BEATMON_ANIM_INDEX,
        DMALL_ANCIENT_GARURUMON_ANIM_INDEX,
        DMALL_ANCIENT_MEGATHERIUMON_ANIM_INDEX,
        DMALL_ANCIENT_MERMAIMON_ANIM_INDEX,
        DMALL_ANCIENT_SPHINXMON_ANIM_INDEX,
        DMALL_APOCALYMON_ANIM_INDEX,
        DMALL_APOLLOMON_ANIM_INDEX,
        DMALL_APOLLOMON_WHISPERED_ANIM_INDEX,
        DMALL_ARKADIMON_SUPER_ULTIMATE_ANIM_INDEX,
        DMALL_ARKADIMON_ULTIMATE_ANIM_INDEX,
        DMALL_ARMAGEMON_ANIM_INDEX,
        DMALL_AVENGE_KIDMON_ANIM_INDEX,
        DMALL_BACCHUSMON_ANIM_INDEX,
        DMALL_BAGRAMON_ANIM_INDEX,
        DMALL_BANCHO_LEOMON_ANIM_INDEX,
        DMALL_BANCHO_LILIMON_ANIM_INDEX,
        DMALL_BANCHO_MAMEMON_ANIM_INDEX,
        DMALL_BANCHO_STINGMON_ANIM_INDEX,
        DMALL_BARBAMON_ANIM_INDEX,
        DMALL_BARBAMON_X_ANIM_INDEX,
        DMALL_BEEL_STARMON_ANIM_INDEX,
        DMALL_BEEL_STARMON_X_ANIM_INDEX,
        DMALL_BEELZEBUMON_BLAST_MODE_ANIM_INDEX,
        DMALL_BEELZEBUMON_ANIM_INDEX,
        DMALL_BEELZEBUMON_X_ANIM_INDEX,
        DMALL_BELIAL_VAMDEMON_ANIM_INDEX,
        DMALL_BELPHEMON_RAGE_MODE_ANIM_INDEX,
        DMALL_BELPHEMON_X_ANIM_INDEX,
        DMALL_BLACK_SAINT_GALGOMON_ANIM_INDEX,
        DMALL_BLACK_SERAPHIMON_ANIM_INDEX,
        DMALL_BLACK_WAR_GREYMON_ANIM_INDEX,
        DMALL_BLACK_WAR_GREYMON_X_ANIM_INDEX,
        DMALL_BLITZ_GREYMON_ANIM_INDEX,
        DMALL_BLOOM_LORDMON_ANIM_INDEX,
        DMALL_BOLTMON_ANIM_INDEX,
        DMALL_BRYWELUDRAMON_ANIM_INDEX,
        DMALL_CANNONDRAMON_ANIM_INDEX,
        DMALL_CERESMON_MEDIUM_ANIM_INDEX,
        DMALL_CERESMON_ANIM_INDEX,
        DMALL_CERNUMON_ANIM_INDEX,
        DMALL_CHAOSDRAMON_ANIM_INDEX,
        DMALL_CHAOSDRAMON_X_ANIM_INDEX,
        DMALL_CHAOS_DUKEMON_CORE_ANIM_INDEX,
        DMALL_CHAOS_DUKEMON_ANIM_INDEX,
        DMALL_CHAOSMON_ANIM_INDEX,
        DMALL_CHAOS_SEADRAMON_ANIM_INDEX,
        DMALL_CHERUBIMON_VICE_ANIM_INDEX,
        DMALL_CHERUBIMON_VICE_X_ANIM_INDEX,
        DMALL_CHERUBIMON_VIRTUE_ANIM_INDEX,
        DMALL_CHERUBIMON_VIRTUE_X_ANIM_INDEX,
        DMALL_CRANIUMMON_ANIM_INDEX,
        DMALL_CRANIUMMON_X_ANIM_INDEX,
        DMALL_CRES_GARURUMON_ANIM_INDEX,
        DMALL_CTHYLLAMON_ANIM_INDEX,
        DMALL_DARKDRAMON_ANIM_INDEX,
        DMALL_DARKNESS_BAGRAMON_ANIM_INDEX,
        DMALL_DEATHMON_BLACK_ANIM_INDEX,
        DMALL_DEATHMON_ANIM_INDEX,
        DMALL_DEMON_ANIM_INDEX,
        DMALL_DEMON_SUPER_ULTIMATE_ANIM_INDEX,
        DMALL_DEMON_X_ANIM_INDEX,
        DMALL_DIABLOMON_ANIM_INDEX,
        DMALL_DIABLOMON_X_ANIM_INDEX,
        DMALL_DIANAMON_ANIM_INDEX,
        DMALL_DINOREXMON_ANIM_INDEX,
        DMALL_DINOTIGERMON_ANIM_INDEX,
        DMALL_DORBICKMON_ANIM_INDEX,
        DMALL_DORUGORAMON_ANIM_INDEX,
        DMALL_DUFTMON_ANIM_INDEX,
        DMALL_DUFTMON_X_ANIM_INDEX,
        DMALL_DUKEMON_ANIM_INDEX,
        DMALL_DUKEMON_X_ANIM_INDEX,
        DMALL_DYNASMON_X_ANIM_INDEX,
        DMALL_EBEMON_ANIM_INDEX,
        DMALL_EBEMON_X_ANIM_INDEX,
        DMALL_ERLANGMON_ANIM_INDEX,
        DMALL_EXAMON_X_ANIM_INDEX,
        DMALL_FROS_VELGRMON_ANIM_INDEX,
        DMALL_GAIOUMON_ANIM_INDEX,
        DMALL_GANKOOMON_ANIM_INDEX,
        DMALL_GANKOOMON_X_ANIM_INDEX,
        DMALL_GIGA_SEADRAMON_ANIM_INDEX,
        DMALL_GODDRAMON_ANIM_INDEX,
        DMALL_GODDRAMON_X_ANIM_INDEX,
        DMALL_GOKUMON_ANIM_INDEX,
        DMALL_GRACE_NOVAMON_ANIM_INDEX,
        DMALL_GRAND_DRACUMON_ANIM_INDEX,
        DMALL_GRANDIS_KUWAGAMON_ANIM_INDEX,
        DMALL_GRAND_LOCOMON_ANIM_INDEX,
        DMALL_GRIFFOMON_ANIM_INDEX,
        DMALL_GUNDRAMON_ANIM_INDEX,
        DMALL_HEAVY_LEOMON_ANIM_INDEX,
        DMALL_HEAVY_METALDRAMON_ANIM_INDEX,
        DMALL_HERAKLE_KABUTERIMON_ANIM_INDEX,
        DMALL_HERAKLE_KABUTERIMON_X_ANIM_INDEX,
        DMALL_HEXEBLAUMON_ANIM_INDEX,
        DMALL_HI_ANDROMON_ANIM_INDEX,
        DMALL_HOLY_DIGITAMAMON_ANIM_INDEX,
        DMALL_HOLYDRAMON_ANIM_INDEX,
        DMALL_HOLYDRAMON_X_ANIM_INDEX,
        DMALL_HOUOUMON_ANIM_INDEX,
        DMALL_HOUOUMON_X_ANIM_INDEX,
        DMALL_HUANGLONGMON_ANIM_INDEX,
        DMALL_HYDRAMON_ANIM_INDEX,
        DMALL_IMPERIALDRAMON_DRAGON_MODE_ANIM_INDEX,
        DMALL_IMPERIALDRAMON_FIGHTER_MODE_BLACK_ANIM_INDEX,
        DMALL_IMPERIALDRAMON_FIGHTER_MODE_ANIM_INDEX,
        DMALL_IMPERIALDRAMON_PALADIN_MODE_ANIM_INDEX,
        DMALL_JESMON_GX_ANIM_INDEX,
        DMALL_JESMON_ANIM_INDEX,
        DMALL_JESMON_X_ANIM_INDEX,
        DMALL_JUNOMON_ANIM_INDEX,
        DMALL_JUPITERMON_ANIM_INDEX,
        DMALL_JUSTIMON_X_ANIM_INDEX,
        DMALL_KAISER_GREYMON_ANIM_INDEX,
        DMALL_KAZUCHIMON_ANIM_INDEX,
        DMALL_KING_ETEMON_ANIM_INDEX,
        DMALL_KUZUHAMON_ANIM_INDEX,
        DMALL_LEVIAMON_ANIM_INDEX,
        DMALL_LEVIAMON_X_ANIM_INDEX,
        DMALL_LILITHMON_ANIM_INDEX,
        DMALL_LILITHMON_X_ANIM_INDEX,
        DMALL_LORD_KNIGHTMON_X_ANIM_INDEX,
        DMALL_LOTUSMON_ANIM_INDEX,
        DMALL_LOVELY_ANGEMON_ANIM_INDEX,
        DMALL_LUCEMON_SATAN_MODE_ANIM_INDEX,
        DMALL_LUCEMON_X_ANIM_INDEX,
        DMALL_MAGNA_GARURUMON_ANIM_INDEX,
        DMALL_MAGNA_KIDMON_ANIM_INDEX,
        DMALL_MAGNAMON_X_ANIM_INDEX,
        DMALL_MARIN_ANGEMON_ANIM_INDEX,
        DMALL_MARSMON_ANIM_INDEX,
        DMALL_MASTEMON_ANIM_INDEX,
        DMALL_MEDUSAMON_ANIM_INDEX,
        DMALL_MEGIDRAMON_ANIM_INDEX,
        DMALL_MEGIDRAMON_X_ANIM_INDEX,
        DMALL_MERVAMON_ANIM_INDEX,
        DMALL_METAL_ETEMON_ANIM_INDEX,
        DMALL_METAL_GARURUMON_BLACK_ANIM_INDEX,
        DMALL_METAL_GARURUMON_ANIM_INDEX,
        DMALL_METAL_GARURUMON_X_ANIM_INDEX,
        DMALL_METALLICDRAMON_ANIM_INDEX,
        DMALL_METAL_PIRANIMON_ANIM_INDEX,
        DMALL_METAL_SEADRAMON_ANIM_INDEX,
        DMALL_MILLENNIUMON_ANIM_INDEX,
        DMALL_MINERVAMON_ANIM_INDEX,
        DMALL_MINERVAMON_X_ANIM_INDEX,
        DMALL_MIRAGE_GAOGAMON_ANIM_INDEX,
        DMALL_MITAMAMON_ANIM_INDEX,
        DMALL_MOON_MILLENNIUMON_ANIM_INDEX,
        DMALL_MUGENDRAMON_ANIM_INDEX,
        DMALL_NOBLE_PUMPMON_ANIM_INDEX,
        DMALL_OFANIMON_CORE_ANIM_INDEX,
        DMALL_OFANIMON_FALLDOWN_MODE_ANIM_INDEX,
        DMALL_OFANIMON_ANIM_INDEX,
        DMALL_OFANIMON_X_ANIM_INDEX,
        DMALL_OGUDOMON_ANIM_INDEX,
        DMALL_OGUDOMON_X_ANIM_INDEX,
        DMALL_OMEGAMON_ALTER_S_ANIM_INDEX,
        DMALL_OMEGAMON_ANIM_INDEX,
        DMALL_OMEGAMON_X_ANIM_INDEX,
        DMALL_OMEGAMON_ZWART_DEFEAT_ANIM_INDEX,
        DMALL_OMEGAMON_ZWART_ANIM_INDEX,
        DMALL_ORDINEMON_ANIM_INDEX,
        DMALL_OURYUMON_ANIM_INDEX,
        DMALL_PARALLELMON_ANIM_INDEX,
        DMALL_PIEMON_ANIM_INDEX,
        DMALL_PINOCHIMON_ANIM_INDEX,
        DMALL_PLATINUM_NUMEMON_ANIM_INDEX,
        DMALL_PLESIOMON_ANIM_INDEX,
        DMALL_PLESIOMON_X_ANIM_INDEX,
        DMALL_PLUTOMON_ANIM_INDEX,
        DMALL_PRINCE_MAMEMON_ANIM_INDEX,
        DMALL_PRINCE_MAMEMON_X_ANIM_INDEX,
        DMALL_PUKUMON_ANIM_INDEX,
        DMALL_PYRAMIDIMON_ANIM_INDEX,
        DMALL_QUARTZMON_ANIM_INDEX,
        DMALL_RAFFLESIMON_ANIM_INDEX,
        DMALL_RAGNA_LORDMON_ANIM_INDEX,
        DMALL_RAGUELMON_ANIM_INDEX,
        DMALL_RAIDENMON_ANIM_INDEX,
        DMALL_RAPIDMON_X_ANIM_INDEX,
        DMALL_RASENMON_FURY_MODE_ANIM_INDEX,
        DMALL_RASENMON_ANIM_INDEX,
        DMALL_RASIELMON_ANIM_INDEX,
        DMALL_REAPER_ANIM_INDEX,
        DMALL_REGALECUSMON_ANIM_INDEX,
        DMALL_ROSEMON_BURST_MODE_ANIM_INDEX,
        DMALL_ROSEMON_ANIM_INDEX,
        DMALL_ROSEMON_X_ANIM_INDEX,
        DMALL_RUST_TYRANOMON_ANIM_INDEX,
        DMALL_SABER_LEOMON_ANIM_INDEX,
        DMALL_SAINT_GALGOMON_ANIM_INDEX,
        DMALL_SAKUYAMON_ANIM_INDEX,
        DMALL_SAKUYAMON_X_ANIM_INDEX,
        DMALL_SEITEN_GOKUWMON_ANIM_INDEX,
        DMALL_SERAPHIMON_ANIM_INDEX,
        DMALL_SHINE_GREYMON_BURST_MODE_ANIM_INDEX,
        DMALL_SHINE_GREYMON_ANIM_INDEX,
        DMALL_SHIN_MONZAEMON_ANIM_INDEX,
        DMALL_SHIVAMON_ANIM_INDEX,
        DMALL_SKULL_MAMMON_ANIM_INDEX,
        DMALL_SKULL_MAMMON_X_ANIM_INDEX,
        DMALL_SLEIPMON_X_ANIM_INDEX,
        DMALL_STYRACOMON_ANIM_INDEX,
        DMALL_SUSANOOMON_ANIM_INDEX,
        DMALL_TAOTIEMON_ANIM_INDEX,
        DMALL_TAOWUMON_ANIM_INDEX,
        DMALL_TIGER_VESPAMON_ANIM_INDEX,
        DMALL_TITAMON_ANIM_INDEX,
        DMALL_TYRANT_KABUTERIMON_ANIM_INDEX,
        DMALL_ULFORCE_V_DRAMON_FUTURE_MODE_ANIM_INDEX,
        DMALL_ULFORCE_V_DRAMON_ANIM_INDEX,
        DMALL_ULFORCE_V_DRAMON_X_ANIM_INDEX,
        DMALL_ULTIMATE_BRACHIMON_ANIM_INDEX,
        DMALL_VALDURMON_ANIM_INDEX,
        DMALL_VENOM_VAMDEMON_ANIM_INDEX,
        DMALL_VENUSMON_ANIM_INDEX,
        DMALL_VIKEMON_ANIM_INDEX,
        DMALL_VOLCANICDRAMON_ANIM_INDEX,
        DMALL_VOLTOBAUTAMON_ANIM_INDEX,
        DMALL_VULCANUSMON_ANIM_INDEX,
        DMALL_WAR_GREYMON_G_EROSION_MODE_ANIM_INDEX,
        DMALL_WAR_GREYMON_ANIM_INDEX,
        DMALL_WAR_GREYMON_X_ANIM_INDEX,
        DMALL_XIANGPENGMON_ANIM_INDEX,
        DMALL_YIHUMON_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t dmall_evol_stage_unknown_indices[] ASSETS_DMALL_EVOL_DATA_SECTION = {
        DMALL_BURPMON_ANIM_INDEX,
        DMALL_MOTHER_D_REAPER_ANIM_INDEX,
        DMALL_SHOUTMON_X2_PLUS_M_ANIM_INDEX,
        DMALL_ZEPHAGAMON_ACE_ANIM_INDEX
    };
    animation::animation_evolution_stage_indices_t get_dmall_evolution_stage_indices(animation::animation_dm_evolution_stage_t stage) {
        switch (stage) {
            case animation::animation_dm_evolution_stage_t::BabyI:
                return { dmall_evol_stage_babyi_indices, LEN_ARRAY(dmall_evol_stage_babyi_indices) };
            case animation::animation_dm_evolution_stage_t::BabyII:
                return { dmall_evol_stage_babyii_indices, LEN_ARRAY(dmall_evol_stage_babyii_indices) };
            case animation::animation_dm_evolution_stage_t::Child:
                return { dmall_evol_stage_child_indices, LEN_ARRAY(dmall_evol_stage_child_indices) };
            case animation::animation_dm_evolution_stage_t::Adult:
                return { dmall_evol_stage_adult_indices, LEN_ARRAY(dmall_evol_stage_adult_indices) };
            case animation::animation_dm_evolution_stage_t::Perfect:
                return { dmall_evol_stage_perfect_indices, LEN_ARRAY(dmall_evol_stage_perfect_indices) };
            case animation::animation_dm_evolution_stage_t::Ultimate:
                return { dmall_evol_stage_ultimate_indices, LEN_ARRAY(dmall_evol_stage_ultimate_indices) };
            case animation::animation_dm_evolution_stage_t::Unknown:
                return { dmall_evol_stage_unknown_indices, LEN_ARRAY(dmall_evol_stage_unknown_indices) };
            default:
                break;
        }
        return {};
    }
}

