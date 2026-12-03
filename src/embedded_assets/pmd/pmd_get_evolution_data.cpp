#include "embedded_assets/embedded_image.h"
#include "embedded_assets/pmd/pmd.hpp"
#include "embedded_assets/pmd/pmd_evol.h"
#include "graphics/animation_shared_memory.h"

/// @NOTE: Generated evolution data pmd

namespace bongocat::assets {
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
    static constexpr compact_evolution_data_t pmd_evol_data_table[] ASSETS_PMD_EVOL_DATA_SECTION = {
        // Name: Bulbasaur
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_IVYSAUR_ANIM_INDEX
            },
        },
        // Name: Ivysaur
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_VENUSAUR_ANIM_INDEX
            },
        },
        // Name: Venusaur
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Charmander
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CHARMELEON_ANIM_INDEX
            },
        },
        // Name: Charmeleon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CHARIZARD_ANIM_INDEX
            },
        },
        // Name: Charizard
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Squirtle
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_WARTORTLE_ANIM_INDEX
            },
        },
        // Name: Wartortle
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BLASTOISE_ANIM_INDEX
            },
        },
        // Name: Blastoise
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Caterpie
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 7 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_METAPOD_ANIM_INDEX
            },
        },
        // Name: Metapod
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 10 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BUTTERFREE_ANIM_INDEX
            },
        },
        // Name: Butterfree
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Weedle
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 7 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_KAKUNA_ANIM_INDEX
            },
        },
        // Name: Kakuna
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 10 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BEEDRILL_ANIM_INDEX
            },
        },
        // Name: Beedrill
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pidgey
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 18 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PIDGEOTTO_ANIM_INDEX
            },
        },
        // Name: Pidgeotto
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PIDGEOT_ANIM_INDEX
            },
        },
        // Name: Pidgeot
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Rattata
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_RATICATE_ANIM_INDEX
            },
        },
        // Name: Raticate
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Spearow
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_FEAROW_ANIM_INDEX
            },
        },
        // Name: Fearow
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ekans
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 22 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ARBOK_ANIM_INDEX
            },
        },
        // Name: Arbok
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pikachu
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_RAICHU_ANIM_INDEX
            },
        },
        // Name: Raichu
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sandshrew
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 22 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SANDSLASH_ANIM_INDEX
            },
        },
        // Name: Sandslash
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Nidoran-f
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_NIDORINA_ANIM_INDEX
            },
        },
        // Name: Nidorina
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_NIDOQUEEN_ANIM_INDEX
            },
        },
        // Name: Nidoqueen
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Nidoran-m
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_NIDORINO_ANIM_INDEX
            },
        },
        // Name: Nidorino
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_NIDOKING_ANIM_INDEX
            },
        },
        // Name: Nidoking
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Clefairy
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CLEFABLE_ANIM_INDEX
            },
        },
        // Name: Clefable
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Vulpix
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_NINETALES_ANIM_INDEX
            },
        },
        // Name: Ninetales
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Jigglypuff
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_WIGGLYTUFF_ANIM_INDEX
            },
        },
        // Name: Wigglytuff
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Zubat
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 22 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GOLBAT_ANIM_INDEX
            },
        },
        // Name: Golbat
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CROBAT_ANIM_INDEX
            },
        },
        // Name: Oddish
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 21 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GLOOM_ANIM_INDEX
            },
        },
        // Name: Gloom
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 2,
            .animation_indices = {
                PMD_VILEPLUME_ANIM_INDEX ,PMD_BELLOSSOM_ANIM_INDEX
            },
        },
        // Name: Vileplume
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Paras
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PARASECT_ANIM_INDEX
            },
        },
        // Name: Parasect
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Venonat
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 31 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_VENOMOTH_ANIM_INDEX
            },
        },
        // Name: Venomoth
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Diglett
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 26 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DUGTRIO_ANIM_INDEX
            },
        },
        // Name: Dugtrio
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Meowth
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PERSIAN_ANIM_INDEX
            },
        },
        // Name: Persian
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Psyduck
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 33 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GOLDUCK_ANIM_INDEX
            },
        },
        // Name: Golduck
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mankey
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PRIMEAPE_ANIM_INDEX
            },
        },
        // Name: Primeape
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Growlithe
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ARCANINE_ANIM_INDEX
            },
        },
        // Name: Arcanine
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Poliwag
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 25 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_POLIWHIRL_ANIM_INDEX
            },
        },
        // Name: Poliwhirl
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 2,
            .animation_indices = {
                PMD_POLIWRATH_ANIM_INDEX ,PMD_POLITOED_ANIM_INDEX
            },
        },
        // Name: Poliwrath
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Abra
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_KADABRA_ANIM_INDEX
            },
        },
        // Name: Kadabra
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ALAKAZAM_ANIM_INDEX
            },
        },
        // Name: Alakazam
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Machop
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MACHOKE_ANIM_INDEX
            },
        },
        // Name: Machoke
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MACHAMP_ANIM_INDEX
            },
        },
        // Name: Machamp
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Bellsprout
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 21 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_WEEPINBELL_ANIM_INDEX
            },
        },
        // Name: Weepinbell
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_VICTREEBEL_ANIM_INDEX
            },
        },
        // Name: Victreebel
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Tentacool
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_TENTACRUEL_ANIM_INDEX
            },
        },
        // Name: Tentacruel
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Geodude
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 25 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GRAVELER_ANIM_INDEX
            },
        },
        // Name: Graveler
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GOLEM_ANIM_INDEX
            },
        },
        // Name: Golem
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ponyta
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 40 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_RAPIDASH_ANIM_INDEX
            },
        },
        // Name: Rapidash
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Slowpoke
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 2,
            .animation_indices = {
                PMD_SLOWBRO_ANIM_INDEX ,PMD_SLOWKING_ANIM_INDEX
            },
        },
        // Name: Slowbro
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Magnemite
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MAGNETON_ANIM_INDEX
            },
        },
        // Name: Magneton
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MAGNEZONE_ANIM_INDEX
            },
        },
        // Name: Farfetchd
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SIRFETCHD_ANIM_INDEX
            },
        },
        // Name: Doduo
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 31 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DODRIO_ANIM_INDEX
            },
        },
        // Name: Dodrio
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Seel
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 34 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DEWGONG_ANIM_INDEX
            },
        },
        // Name: Dewgong
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Grimer
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 38 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MUK_ANIM_INDEX
            },
        },
        // Name: Muk
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Shellder
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CLOYSTER_ANIM_INDEX
            },
        },
        // Name: Cloyster
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Gastly
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 25 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_HAUNTER_ANIM_INDEX
            },
        },
        // Name: Haunter
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GENGAR_ANIM_INDEX
            },
        },
        // Name: Gengar
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Onix
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_STEELIX_ANIM_INDEX
            },
        },
        // Name: Drowzee
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 26 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_HYPNO_ANIM_INDEX
            },
        },
        // Name: Hypno
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Krabby
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_KINGLER_ANIM_INDEX
            },
        },
        // Name: Kingler
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Voltorb
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ELECTRODE_ANIM_INDEX
            },
        },
        // Name: Electrode
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Exeggcute
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_EXEGGUTOR_ANIM_INDEX
            },
        },
        // Name: Exeggutor
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cubone
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MAROWAK_ANIM_INDEX
            },
        },
        // Name: Marowak
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Hitmonlee
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Hitmonchan
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Lickitung
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LICKILICKY_ANIM_INDEX
            },
        },
        // Name: Koffing
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 35 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_WEEZING_ANIM_INDEX
            },
        },
        // Name: Weezing
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Rhyhorn
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 42 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_RHYDON_ANIM_INDEX
            },
        },
        // Name: Rhydon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_RHYPERIOR_ANIM_INDEX
            },
        },
        // Name: Chansey
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BLISSEY_ANIM_INDEX
            },
        },
        // Name: Tangela
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_TANGROWTH_ANIM_INDEX
            },
        },
        // Name: Kangaskhan
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Horsea
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SEADRA_ANIM_INDEX
            },
        },
        // Name: Seadra
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_KINGDRA_ANIM_INDEX
            },
        },
        // Name: Goldeen
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 33 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SEAKING_ANIM_INDEX
            },
        },
        // Name: Seaking
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Staryu
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_STARMIE_ANIM_INDEX
            },
        },
        // Name: Starmie
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mr-mime
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 42 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Scyther
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 2,
            .animation_indices = {
                PMD_SCIZOR_ANIM_INDEX ,PMD_KLEAVOR_ANIM_INDEX
            },
        },
        // Name: Jynx
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Electabuzz
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ELECTIVIRE_ANIM_INDEX
            },
        },
        // Name: Magmar
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MAGMORTAR_ANIM_INDEX
            },
        },
        // Name: Pinsir
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Tauros
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Magikarp
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GYARADOS_ANIM_INDEX
            },
        },
        // Name: Gyarados
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Lapras
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ditto
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Eevee
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 8,
            .animation_indices = {
                PMD_VAPOREON_ANIM_INDEX ,PMD_JOLTEON_ANIM_INDEX ,PMD_FLAREON_ANIM_INDEX ,PMD_ESPEON_ANIM_INDEX ,PMD_UMBREON_ANIM_INDEX ,PMD_LEAFEON_ANIM_INDEX ,PMD_GLACEON_ANIM_INDEX ,PMD_SYLVEON_ANIM_INDEX
            },
        },
        // Name: Vaporeon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Jolteon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Flareon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Porygon
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PORYGON2_ANIM_INDEX
            },
        },
        // Name: Omanyte
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 40 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_OMASTAR_ANIM_INDEX
            },
        },
        // Name: Omastar
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Kabuto
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 40 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_KABUTOPS_ANIM_INDEX
            },
        },
        // Name: Kabutops
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Aerodactyl
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Snorlax
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Articuno
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Zapdos
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Moltres
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Dratini
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DRAGONAIR_ANIM_INDEX
            },
        },
        // Name: Dragonair
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 55 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DRAGONITE_ANIM_INDEX
            },
        },
        // Name: Dragonite
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mewtwo
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mew
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Chikorita
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BAYLEEF_ANIM_INDEX
            },
        },
        // Name: Bayleef
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MEGANIUM_ANIM_INDEX
            },
        },
        // Name: Meganium
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cyndaquil
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 14 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_QUILAVA_ANIM_INDEX
            },
        },
        // Name: Quilava
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_TYPHLOSION_ANIM_INDEX
            },
        },
        // Name: Typhlosion
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Totodile
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 18 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CROCONAW_ANIM_INDEX
            },
        },
        // Name: Croconaw
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_FERALIGATR_ANIM_INDEX
            },
        },
        // Name: Feraligatr
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sentret
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 15 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_FURRET_ANIM_INDEX
            },
        },
        // Name: Furret
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Hoothoot
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_NOCTOWL_ANIM_INDEX
            },
        },
        // Name: Noctowl
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ledyba
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 18 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LEDIAN_ANIM_INDEX
            },
        },
        // Name: Ledian
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Spinarak
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 22 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ARIADOS_ANIM_INDEX
            },
        },
        // Name: Ariados
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Crobat
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Chinchou
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 27 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LANTURN_ANIM_INDEX
            },
        },
        // Name: Lanturn
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pichu
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PIKACHU_ANIM_INDEX
            },
        },
        // Name: Cleffa
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CLEFAIRY_ANIM_INDEX
            },
        },
        // Name: Igglybuff
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_JIGGLYPUFF_ANIM_INDEX
            },
        },
        // Name: Togepi
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_TOGETIC_ANIM_INDEX
            },
        },
        // Name: Togetic
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_TOGEKISS_ANIM_INDEX
            },
        },
        // Name: Natu
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 25 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_XATU_ANIM_INDEX
            },
        },
        // Name: Xatu
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mareep
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 15 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_FLAAFFY_ANIM_INDEX
            },
        },
        // Name: Flaaffy
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_AMPHAROS_ANIM_INDEX
            },
        },
        // Name: Ampharos
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Bellossom
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Marill
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 18 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_AZUMARILL_ANIM_INDEX
            },
        },
        // Name: Azumarill
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sudowoodo
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Politoed
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Hoppip
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 18 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SKIPLOOM_ANIM_INDEX
            },
        },
        // Name: Skiploom
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 27 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_JUMPLUFF_ANIM_INDEX
            },
        },
        // Name: Jumpluff
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Aipom
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_AMBIPOM_ANIM_INDEX
            },
        },
        // Name: Sunkern
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SUNFLORA_ANIM_INDEX
            },
        },
        // Name: Sunflora
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Yanma
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_YANMEGA_ANIM_INDEX
            },
        },
        // Name: Wooper
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_QUAGSIRE_ANIM_INDEX
            },
        },
        // Name: Quagsire
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Espeon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Umbreon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Murkrow
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_HONCHKROW_ANIM_INDEX
            },
        },
        // Name: Slowking
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Misdreavus
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MISMAGIUS_ANIM_INDEX
            },
        },
        // Name: Unown
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Wobbuffet
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Girafarig
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pineco
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 31 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_FORRETRESS_ANIM_INDEX
            },
        },
        // Name: Forretress
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Dunsparce
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Gligar
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GLISCOR_ANIM_INDEX
            },
        },
        // Name: Steelix
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Snubbull
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 23 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GRANBULL_ANIM_INDEX
            },
        },
        // Name: Granbull
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Qwilfish
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_OVERQWIL_ANIM_INDEX
            },
        },
        // Name: Scizor
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Shuckle
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Heracross
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sneasel
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 2,
            .animation_indices = {
                PMD_WEAVILE_ANIM_INDEX ,PMD_SNEASLER_ANIM_INDEX
            },
        },
        // Name: Teddiursa
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_URSARING_ANIM_INDEX
            },
        },
        // Name: Ursaring
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_URSALUNA_ANIM_INDEX
            },
        },
        // Name: Slugma
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 38 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MAGCARGO_ANIM_INDEX
            },
        },
        // Name: Magcargo
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Swinub
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 33 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PILOSWINE_ANIM_INDEX
            },
        },
        // Name: Piloswine
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MAMOSWINE_ANIM_INDEX
            },
        },
        // Name: Corsola
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 38 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CURSOLA_ANIM_INDEX
            },
        },
        // Name: Remoraid
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 25 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_OCTILLERY_ANIM_INDEX
            },
        },
        // Name: Octillery
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Delibird
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mantine
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Skarmory
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Houndour
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_HOUNDOOM_ANIM_INDEX
            },
        },
        // Name: Houndoom
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Kingdra
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Phanpy
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 25 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DONPHAN_ANIM_INDEX
            },
        },
        // Name: Donphan
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Porygon2
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PORYGON_Z_ANIM_INDEX
            },
        },
        // Name: Stantler
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_WYRDEER_ANIM_INDEX
            },
        },
        // Name: Smeargle
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Tyrogue
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 3,
            .animation_indices = {
                PMD_HITMONLEE_ANIM_INDEX ,PMD_HITMONCHAN_ANIM_INDEX ,PMD_HITMONTOP_ANIM_INDEX
            },
        },
        // Name: Hitmontop
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Smoochum
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_JYNX_ANIM_INDEX
            },
        },
        // Name: Elekid
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ELECTABUZZ_ANIM_INDEX
            },
        },
        // Name: Magby
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MAGMAR_ANIM_INDEX
            },
        },
        // Name: Miltank
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Blissey
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Raikou
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Entei
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Suicune
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Larvitar
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PUPITAR_ANIM_INDEX
            },
        },
        // Name: Pupitar
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 55 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_TYRANITAR_ANIM_INDEX
            },
        },
        // Name: Tyranitar
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Lugia
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ho-oh
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Celebi
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Treecko
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GROVYLE_ANIM_INDEX
            },
        },
        // Name: Grovyle
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SCEPTILE_ANIM_INDEX
            },
        },
        // Name: Sceptile
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Torchic
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_COMBUSKEN_ANIM_INDEX
            },
        },
        // Name: Combusken
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BLAZIKEN_ANIM_INDEX
            },
        },
        // Name: Blaziken
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mudkip
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MARSHTOMP_ANIM_INDEX
            },
        },
        // Name: Marshtomp
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SWAMPERT_ANIM_INDEX
            },
        },
        // Name: Swampert
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Poochyena
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 18 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MIGHTYENA_ANIM_INDEX
            },
        },
        // Name: Mightyena
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Zigzagoon
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LINOONE_ANIM_INDEX
            },
        },
        // Name: Linoone
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 35 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_OBSTAGOON_ANIM_INDEX
            },
        },
        // Name: Wurmple
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 7 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 2,
            .animation_indices = {
                PMD_SILCOON_ANIM_INDEX ,PMD_CASCOON_ANIM_INDEX
            },
        },
        // Name: Silcoon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 10 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BEAUTIFLY_ANIM_INDEX
            },
        },
        // Name: Beautifly
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cascoon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 10 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DUSTOX_ANIM_INDEX
            },
        },
        // Name: Dustox
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Lotad
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 14 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LOMBRE_ANIM_INDEX
            },
        },
        // Name: Lombre
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LUDICOLO_ANIM_INDEX
            },
        },
        // Name: Ludicolo
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Seedot
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 14 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_NUZLEAF_ANIM_INDEX
            },
        },
        // Name: Nuzleaf
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SHIFTRY_ANIM_INDEX
            },
        },
        // Name: Shiftry
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Taillow
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 22 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SWELLOW_ANIM_INDEX
            },
        },
        // Name: Swellow
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Wingull
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 25 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PELIPPER_ANIM_INDEX
            },
        },
        // Name: Pelipper
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ralts
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_KIRLIA_ANIM_INDEX
            },
        },
        // Name: Kirlia
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 2,
            .animation_indices = {
                PMD_GARDEVOIR_ANIM_INDEX ,PMD_GALLADE_ANIM_INDEX
            },
        },
        // Name: Gardevoir
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Surskit
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 22 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MASQUERAIN_ANIM_INDEX
            },
        },
        // Name: Masquerain
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Shroomish
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 23 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BRELOOM_ANIM_INDEX
            },
        },
        // Name: Breloom
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Slakoth
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 18 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_VIGOROTH_ANIM_INDEX
            },
        },
        // Name: Vigoroth
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SLAKING_ANIM_INDEX
            },
        },
        // Name: Slaking
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Nincada
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 2,
            .animation_indices = {
                PMD_NINJASK_ANIM_INDEX ,PMD_SHEDINJA_ANIM_INDEX
            },
        },
        // Name: Ninjask
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Shedinja
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Whismur
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LOUDRED_ANIM_INDEX
            },
        },
        // Name: Loudred
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 40 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_EXPLOUD_ANIM_INDEX
            },
        },
        // Name: Exploud
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Makuhita
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_HARIYAMA_ANIM_INDEX
            },
        },
        // Name: Hariyama
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Azurill
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MARILL_ANIM_INDEX
            },
        },
        // Name: Nosepass
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PROBOPASS_ANIM_INDEX
            },
        },
        // Name: Skitty
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DELCATTY_ANIM_INDEX
            },
        },
        // Name: Delcatty
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sableye
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mawile
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Aron
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LAIRON_ANIM_INDEX
            },
        },
        // Name: Lairon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 42 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_AGGRON_ANIM_INDEX
            },
        },
        // Name: Aggron
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Meditite
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 37 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MEDICHAM_ANIM_INDEX
            },
        },
        // Name: Medicham
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Electrike
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 26 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MANECTRIC_ANIM_INDEX
            },
        },
        // Name: Manectric
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Plusle
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Minun
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Volbeat
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Illumise
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Roselia
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ROSERADE_ANIM_INDEX
            },
        },
        // Name: Gulpin
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 26 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SWALOT_ANIM_INDEX
            },
        },
        // Name: Swalot
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Carvanha
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SHARPEDO_ANIM_INDEX
            },
        },
        // Name: Sharpedo
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Wailmer
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 40 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_WAILORD_ANIM_INDEX
            },
        },
        // Name: Wailord
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Numel
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 33 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CAMERUPT_ANIM_INDEX
            },
        },
        // Name: Camerupt
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Torkoal
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Spoink
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GRUMPIG_ANIM_INDEX
            },
        },
        // Name: Grumpig
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Spinda
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Trapinch
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 35 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_VIBRAVA_ANIM_INDEX
            },
        },
        // Name: Vibrava
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 45 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_FLYGON_ANIM_INDEX
            },
        },
        // Name: Flygon
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cacnea
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CACTURNE_ANIM_INDEX
            },
        },
        // Name: Cacturne
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Swablu
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 35 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ALTARIA_ANIM_INDEX
            },
        },
        // Name: Altaria
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Zangoose
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Seviper
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Lunatone
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Solrock
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Barboach
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_WHISCASH_ANIM_INDEX
            },
        },
        // Name: Whiscash
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Corphish
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CRAWDAUNT_ANIM_INDEX
            },
        },
        // Name: Crawdaunt
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Baltoy
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CLAYDOL_ANIM_INDEX
            },
        },
        // Name: Claydol
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Lileep
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 40 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CRADILY_ANIM_INDEX
            },
        },
        // Name: Cradily
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Anorith
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 40 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ARMALDO_ANIM_INDEX
            },
        },
        // Name: Armaldo
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Feebas
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MILOTIC_ANIM_INDEX
            },
        },
        // Name: Milotic
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Castform
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Kecleon
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Shuppet
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 37 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BANETTE_ANIM_INDEX
            },
        },
        // Name: Banette
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Duskull
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 37 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DUSCLOPS_ANIM_INDEX
            },
        },
        // Name: Dusclops
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DUSKNOIR_ANIM_INDEX
            },
        },
        // Name: Tropius
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Chimecho
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Absol
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Wynaut
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 15 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_WOBBUFFET_ANIM_INDEX
            },
        },
        // Name: Snorunt
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 2,
            .animation_indices = {
                PMD_GLALIE_ANIM_INDEX ,PMD_FROSLASS_ANIM_INDEX
            },
        },
        // Name: Glalie
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Spheal
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SEALEO_ANIM_INDEX
            },
        },
        // Name: Sealeo
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 44 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_WALREIN_ANIM_INDEX
            },
        },
        // Name: Walrein
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Clamperl
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 2,
            .animation_indices = {
                PMD_HUNTAIL_ANIM_INDEX ,PMD_GOREBYSS_ANIM_INDEX
            },
        },
        // Name: Huntail
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Gorebyss
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Relicanth
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Luvdisc
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Bagon
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SHELGON_ANIM_INDEX
            },
        },
        // Name: Shelgon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 50 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SALAMENCE_ANIM_INDEX
            },
        },
        // Name: Salamence
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Beldum
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_METANG_ANIM_INDEX
            },
        },
        // Name: Metang
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 45 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_METAGROSS_ANIM_INDEX
            },
        },
        // Name: Metagross
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Regirock
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Regice
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Registeel
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Latias
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Latios
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Kyogre
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Groudon
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Rayquaza
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Jirachi
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Deoxys
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Turtwig
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 18 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GROTLE_ANIM_INDEX
            },
        },
        // Name: Grotle
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_TORTERRA_ANIM_INDEX
            },
        },
        // Name: Torterra
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Chimchar
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 14 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MONFERNO_ANIM_INDEX
            },
        },
        // Name: Monferno
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_INFERNAPE_ANIM_INDEX
            },
        },
        // Name: Infernape
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Piplup
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PRINPLUP_ANIM_INDEX
            },
        },
        // Name: Prinplup
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_EMPOLEON_ANIM_INDEX
            },
        },
        // Name: Empoleon
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Starly
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 14 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_STARAVIA_ANIM_INDEX
            },
        },
        // Name: Staravia
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 34 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_STARAPTOR_ANIM_INDEX
            },
        },
        // Name: Staraptor
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Bidoof
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 15 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BIBAREL_ANIM_INDEX
            },
        },
        // Name: Bibarel
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Kricketot
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 10 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_KRICKETUNE_ANIM_INDEX
            },
        },
        // Name: Kricketune
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Shinx
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 15 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LUXIO_ANIM_INDEX
            },
        },
        // Name: Luxio
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LUXRAY_ANIM_INDEX
            },
        },
        // Name: Luxray
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Budew
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ROSELIA_ANIM_INDEX
            },
        },
        // Name: Roserade
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cranidos
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_RAMPARDOS_ANIM_INDEX
            },
        },
        // Name: Rampardos
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Shieldon
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BASTIODON_ANIM_INDEX
            },
        },
        // Name: Bastiodon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Burmy
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 2,
            .animation_indices = {
                PMD_WORMADAM_ANIM_INDEX ,PMD_MOTHIM_ANIM_INDEX
            },
        },
        // Name: Wormadam
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mothim
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Combee
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 21 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_VESPIQUEN_ANIM_INDEX
            },
        },
        // Name: Vespiquen
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pachirisu
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Buizel
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 26 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_FLOATZEL_ANIM_INDEX
            },
        },
        // Name: Floatzel
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cherubi
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 25 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CHERRIM_ANIM_INDEX
            },
        },
        // Name: Cherrim
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Shellos
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GASTRODON_ANIM_INDEX
            },
        },
        // Name: Gastrodon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ambipom
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Drifloon
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DRIFBLIM_ANIM_INDEX
            },
        },
        // Name: Drifblim
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Buneary
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LOPUNNY_ANIM_INDEX
            },
        },
        // Name: Lopunny
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mismagius
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Honchkrow
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Glameow
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 38 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PURUGLY_ANIM_INDEX
            },
        },
        // Name: Purugly
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Chingling
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CHIMECHO_ANIM_INDEX
            },
        },
        // Name: Stunky
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 34 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SKUNTANK_ANIM_INDEX
            },
        },
        // Name: Skuntank
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Bronzor
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 33 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BRONZONG_ANIM_INDEX
            },
        },
        // Name: Bronzong
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Bonsly
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SUDOWOODO_ANIM_INDEX
            },
        },
        // Name: Mime-jr
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MR_MIME_ANIM_INDEX
            },
        },
        // Name: Happiny
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CHANSEY_ANIM_INDEX
            },
        },
        // Name: Chatot
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Spiritomb
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Gible
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GABITE_ANIM_INDEX
            },
        },
        // Name: Gabite
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 48 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GARCHOMP_ANIM_INDEX
            },
        },
        // Name: Garchomp
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Munchlax
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SNORLAX_ANIM_INDEX
            },
        },
        // Name: Riolu
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LUCARIO_ANIM_INDEX
            },
        },
        // Name: Lucario
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Hippopotas
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 34 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_HIPPOWDON_ANIM_INDEX
            },
        },
        // Name: Hippowdon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Skorupi
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 40 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DRAPION_ANIM_INDEX
            },
        },
        // Name: Drapion
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Croagunk
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 37 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_TOXICROAK_ANIM_INDEX
            },
        },
        // Name: Toxicroak
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Carnivine
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Finneon
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 31 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LUMINEON_ANIM_INDEX
            },
        },
        // Name: Lumineon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mantyke
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MANTINE_ANIM_INDEX
            },
        },
        // Name: Snover
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 40 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ABOMASNOW_ANIM_INDEX
            },
        },
        // Name: Abomasnow
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Weavile
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Magnezone
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Lickilicky
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Rhyperior
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Tangrowth
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Electivire
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Magmortar
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Togekiss
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Yanmega
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Leafeon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Glaceon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Gliscor
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mamoswine
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Porygon-z
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Gallade
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Probopass
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Dusknoir
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Froslass
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Rotom
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Uxie
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mesprit
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Azelf
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Dialga
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Palkia
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Heatran
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Regigigas
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Giratina
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cresselia
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Phione
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MANAPHY_ANIM_INDEX
            },
        },
        // Name: Manaphy
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Darkrai
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Shaymin
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Arceus
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Victini
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Snivy
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 17 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SERVINE_ANIM_INDEX
            },
        },
        // Name: Servine
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SERPERIOR_ANIM_INDEX
            },
        },
        // Name: Serperior
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Tepig
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 17 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PIGNITE_ANIM_INDEX
            },
        },
        // Name: Pignite
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_EMBOAR_ANIM_INDEX
            },
        },
        // Name: Emboar
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Oshawott
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 17 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DEWOTT_ANIM_INDEX
            },
        },
        // Name: Dewott
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SAMUROTT_ANIM_INDEX
            },
        },
        // Name: Samurott
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Patrat
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_WATCHOG_ANIM_INDEX
            },
        },
        // Name: Watchog
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Lillipup
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_HERDIER_ANIM_INDEX
            },
        },
        // Name: Herdier
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_STOUTLAND_ANIM_INDEX
            },
        },
        // Name: Stoutland
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Purrloin
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LIEPARD_ANIM_INDEX
            },
        },
        // Name: Liepard
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pansage
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SIMISAGE_ANIM_INDEX
            },
        },
        // Name: Simisage
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pansear
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Panpour
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Munna
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MUSHARNA_ANIM_INDEX
            },
        },
        // Name: Musharna
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pidove
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 21 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Unfezant
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Roggenrola
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 25 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BOLDORE_ANIM_INDEX
            },
        },
        // Name: Boldore
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GIGALITH_ANIM_INDEX
            },
        },
        // Name: Gigalith
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Woobat
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SWOOBAT_ANIM_INDEX
            },
        },
        // Name: Swoobat
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Drilbur
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 31 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_EXCADRILL_ANIM_INDEX
            },
        },
        // Name: Excadrill
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Audino
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Timburr
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 25 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GURDURR_ANIM_INDEX
            },
        },
        // Name: Gurdurr
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CONKELDURR_ANIM_INDEX
            },
        },
        // Name: Conkeldurr
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Tympole
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 25 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PALPITOAD_ANIM_INDEX
            },
        },
        // Name: Palpitoad
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SEISMITOAD_ANIM_INDEX
            },
        },
        // Name: Seismitoad
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sewaddle
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SWADLOON_ANIM_INDEX
            },
        },
        // Name: Swadloon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LEAVANNY_ANIM_INDEX
            },
        },
        // Name: Leavanny
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Venipede
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 22 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_WHIRLIPEDE_ANIM_INDEX
            },
        },
        // Name: Whirlipede
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SCOLIPEDE_ANIM_INDEX
            },
        },
        // Name: Scolipede
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cottonee
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_WHIMSICOTT_ANIM_INDEX
            },
        },
        // Name: Whimsicott
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Petilil
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LILLIGANT_ANIM_INDEX
            },
        },
        // Name: Lilligant
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Basculin
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BASCULEGION_ANIM_INDEX
            },
        },
        // Name: Sandile
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 29 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_KROKOROK_ANIM_INDEX
            },
        },
        // Name: Krokorok
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 40 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_KROOKODILE_ANIM_INDEX
            },
        },
        // Name: Krookodile
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Darumaka
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DARMANITAN_ANIM_INDEX
            },
        },
        // Name: Darmanitan
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Maractus
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Dwebble
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 34 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Scraggy
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 39 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SCRAFTY_ANIM_INDEX
            },
        },
        // Name: Scrafty
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sigilyph
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Yamask
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 2,
            .animation_indices = {
                PMD_COFAGRIGUS_ANIM_INDEX ,PMD_RUNERIGUS_ANIM_INDEX
            },
        },
        // Name: Cofagrigus
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Archen
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 37 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ARCHEOPS_ANIM_INDEX
            },
        },
        // Name: Archeops
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Trubbish
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GARBODOR_ANIM_INDEX
            },
        },
        // Name: Garbodor
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Zorua
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ZOROARK_ANIM_INDEX
            },
        },
        // Name: Zoroark
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Minccino
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CINCCINO_ANIM_INDEX
            },
        },
        // Name: Cinccino
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Gothita
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GOTHORITA_ANIM_INDEX
            },
        },
        // Name: Gothorita
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 41 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GOTHITELLE_ANIM_INDEX
            },
        },
        // Name: Gothitelle
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Solosis
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DUOSION_ANIM_INDEX
            },
        },
        // Name: Duosion
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 41 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_REUNICLUS_ANIM_INDEX
            },
        },
        // Name: Reuniclus
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Swanna
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Vanillite
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 35 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_VANILLISH_ANIM_INDEX
            },
        },
        // Name: Vanillish
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 47 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_VANILLUXE_ANIM_INDEX
            },
        },
        // Name: Vanilluxe
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Deerling
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 34 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SAWSBUCK_ANIM_INDEX
            },
        },
        // Name: Sawsbuck
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Emolga
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Karrablast
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ESCAVALIER_ANIM_INDEX
            },
        },
        // Name: Escavalier
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Foongus
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 39 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Jellicent
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Alomomola
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Joltik
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GALVANTULA_ANIM_INDEX
            },
        },
        // Name: Galvantula
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ferroseed
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 40 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_FERROTHORN_ANIM_INDEX
            },
        },
        // Name: Ferrothorn
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Tynamo
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 39 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_EELEKTRIK_ANIM_INDEX
            },
        },
        // Name: Eelektrik
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_EELEKTROSS_ANIM_INDEX
            },
        },
        // Name: Eelektross
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Elgyem
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 42 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BEHEEYEM_ANIM_INDEX
            },
        },
        // Name: Beheeyem
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Litwick
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 41 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LAMPENT_ANIM_INDEX
            },
        },
        // Name: Lampent
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CHANDELURE_ANIM_INDEX
            },
        },
        // Name: Chandelure
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Axew
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 38 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_FRAXURE_ANIM_INDEX
            },
        },
        // Name: Fraxure
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 48 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_HAXORUS_ANIM_INDEX
            },
        },
        // Name: Haxorus
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cubchoo
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 37 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BEARTIC_ANIM_INDEX
            },
        },
        // Name: Beartic
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cryogonal
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Stunfisk
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mienfoo
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 50 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MIENSHAO_ANIM_INDEX
            },
        },
        // Name: Mienshao
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Druddigon
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Golett
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 43 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GOLURK_ANIM_INDEX
            },
        },
        // Name: Golurk
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pawniard
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 52 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BISHARP_ANIM_INDEX
            },
        },
        // Name: Bisharp
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Rufflet
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 54 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BRAVIARY_ANIM_INDEX
            },
        },
        // Name: Braviary
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Vullaby
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 54 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MANDIBUZZ_ANIM_INDEX
            },
        },
        // Name: Mandibuzz
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Heatmor
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Durant
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Deino
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 50 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ZWEILOUS_ANIM_INDEX
            },
        },
        // Name: Zweilous
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 64 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_HYDREIGON_ANIM_INDEX
            },
        },
        // Name: Hydreigon
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Larvesta
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 59 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_VOLCARONA_ANIM_INDEX
            },
        },
        // Name: Volcarona
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cobalion
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Terrakion
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Virizion
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Tornadus
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Thundurus
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Reshiram
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Zekrom
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Landorus
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Kyurem
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Keldeo
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Meloetta
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Genesect
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Chespin
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_QUILLADIN_ANIM_INDEX
            },
        },
        // Name: Quilladin
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CHESNAUGHT_ANIM_INDEX
            },
        },
        // Name: Chesnaught
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Fennekin
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BRAIXEN_ANIM_INDEX
            },
        },
        // Name: Braixen
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DELPHOX_ANIM_INDEX
            },
        },
        // Name: Delphox
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Froakie
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_FROGADIER_ANIM_INDEX
            },
        },
        // Name: Frogadier
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GRENINJA_ANIM_INDEX
            },
        },
        // Name: Greninja
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Bunnelby
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Fletchling
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 17 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_FLETCHINDER_ANIM_INDEX
            },
        },
        // Name: Fletchinder
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 35 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_TALONFLAME_ANIM_INDEX
            },
        },
        // Name: Talonflame
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Scatterbug
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 9 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SPEWPA_ANIM_INDEX
            },
        },
        // Name: Spewpa
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 12 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_VIVILLON_ANIM_INDEX
            },
        },
        // Name: Vivillon
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Litleo
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 35 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Flabebe
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 19 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_FLOETTE_ANIM_INDEX
            },
        },
        // Name: Floette
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_FLORGES_ANIM_INDEX
            },
        },
        // Name: Florges
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Skiddo
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GOGOAT_ANIM_INDEX
            },
        },
        // Name: Gogoat
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pancham
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PANGORO_ANIM_INDEX
            },
        },
        // Name: Pangoro
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Furfrou
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Espurr
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 25 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MEOWSTIC_ANIM_INDEX
            },
        },
        // Name: Meowstic
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Honedge
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 35 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DOUBLADE_ANIM_INDEX
            },
        },
        // Name: Doublade
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_AEGISLASH_ANIM_INDEX
            },
        },
        // Name: Aegislash
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Spritzee
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_AROMATISSE_ANIM_INDEX
            },
        },
        // Name: Aromatisse
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Swirlix
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SLURPUFF_ANIM_INDEX
            },
        },
        // Name: Slurpuff
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Inkay
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MALAMAR_ANIM_INDEX
            },
        },
        // Name: Malamar
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Binacle
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 39 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BARBARACLE_ANIM_INDEX
            },
        },
        // Name: Barbaracle
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Skrelp
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 48 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DRAGALGE_ANIM_INDEX
            },
        },
        // Name: Dragalge
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Clauncher
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 37 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CLAWITZER_ANIM_INDEX
            },
        },
        // Name: Clawitzer
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Helioptile
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_HELIOLISK_ANIM_INDEX
            },
        },
        // Name: Heliolisk
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Tyrunt
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 39 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_TYRANTRUM_ANIM_INDEX
            },
        },
        // Name: Tyrantrum
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Amaura
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 39 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_AURORUS_ANIM_INDEX
            },
        },
        // Name: Aurorus
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sylveon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Hawlucha
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Dedenne
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Carbink
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Goomy
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 40 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SLIGGOO_ANIM_INDEX
            },
        },
        // Name: Sliggoo
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 50 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GOODRA_ANIM_INDEX
            },
        },
        // Name: Goodra
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Klefki
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Phantump
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_TREVENANT_ANIM_INDEX
            },
        },
        // Name: Trevenant
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pumpkaboo
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GOURGEIST_ANIM_INDEX
            },
        },
        // Name: Gourgeist
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Bergmite
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 37 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Noibat
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 48 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_NOIVERN_ANIM_INDEX
            },
        },
        // Name: Noivern
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Xerneas
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Yveltal
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Zygarde
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Diancie
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Hoopa
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Volcanion
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Rowlet
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 17 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DARTRIX_ANIM_INDEX
            },
        },
        // Name: Dartrix
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 34 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DECIDUEYE_ANIM_INDEX
            },
        },
        // Name: Decidueye
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Litten
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 17 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_TORRACAT_ANIM_INDEX
            },
        },
        // Name: Torracat
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 34 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_INCINEROAR_ANIM_INDEX
            },
        },
        // Name: Incineroar
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Popplio
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 17 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BRIONNE_ANIM_INDEX
            },
        },
        // Name: Brionne
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 34 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PRIMARINA_ANIM_INDEX
            },
        },
        // Name: Primarina
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Toucannon
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Grubbin
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CHARJABUG_ANIM_INDEX
            },
        },
        // Name: Charjabug
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_VIKAVOLT_ANIM_INDEX
            },
        },
        // Name: Vikavolt
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Crabrawler
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CRABOMINABLE_ANIM_INDEX
            },
        },
        // Name: Crabominable
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cutiefly
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 25 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_RIBOMBEE_ANIM_INDEX
            },
        },
        // Name: Ribombee
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Rockruff
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 25 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LYCANROC_ANIM_INDEX
            },
        },
        // Name: Lycanroc
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Wishiwashi
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mareanie
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 38 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mudbray
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MUDSDALE_ANIM_INDEX
            },
        },
        // Name: Mudsdale
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Dewpider
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 22 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ARAQUANID_ANIM_INDEX
            },
        },
        // Name: Araquanid
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Fomantis
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 34 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_LURANTIS_ANIM_INDEX
            },
        },
        // Name: Lurantis
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Morelull
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Salandit
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 33 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SALAZZLE_ANIM_INDEX
            },
        },
        // Name: Salazzle
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Stufful
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 27 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_BEWEAR_ANIM_INDEX
            },
        },
        // Name: Bewear
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Bounsweet
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 18 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_STEENEE_ANIM_INDEX
            },
        },
        // Name: Steenee
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_TSAREENA_ANIM_INDEX
            },
        },
        // Name: Tsareena
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Comfey
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Passimian
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Wimpod
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GOLISOPOD_ANIM_INDEX
            },
        },
        // Name: Golisopod
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sandygast
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 42 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_PALOSSAND_ANIM_INDEX
            },
        },
        // Name: Palossand
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pyukumuku
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Type-null
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SILVALLY_ANIM_INDEX
            },
        },
        // Name: Silvally
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Minior
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Komala
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Turtonator
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Togedemaru
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Mimikyu
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Bruxish
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Drampa
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Dhelmise
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Jangmo-o
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 35 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_HAKAMO_O_ANIM_INDEX
            },
        },
        // Name: Hakamo-o
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 45 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_KOMMO_O_ANIM_INDEX
            },
        },
        // Name: Kommo-o
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Tapu-koko
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Tapu-lele
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Tapu-bulu
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Tapu-fini
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cosmog
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 43 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_COSMOEM_ANIM_INDEX
            },
        },
        // Name: Cosmoem
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 53 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 2,
            .animation_indices = {
                PMD_SOLGALEO_ANIM_INDEX ,PMD_LUNALA_ANIM_INDEX
            },
        },
        // Name: Solgaleo
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Lunala
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Nihilego
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Buzzwole
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pheromosa
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Xurkitree
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Celesteela
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Kartana
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Guzzlord
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Necrozma
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Magearna
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Marshadow
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Poipole
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_NAGANADEL_ANIM_INDEX
            },
        },
        // Name: Naganadel
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Stakataka
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Blacephalon
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Zeraora
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Meltan
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MELMETAL_ANIM_INDEX
            },
        },
        // Name: Melmetal
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Grookey
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_THWACKEY_ANIM_INDEX
            },
        },
        // Name: Thwackey
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 35 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_RILLABOOM_ANIM_INDEX
            },
        },
        // Name: Rillaboom
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Scorbunny
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_RABOOT_ANIM_INDEX
            },
        },
        // Name: Raboot
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 35 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CINDERACE_ANIM_INDEX
            },
        },
        // Name: Cinderace
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sobble
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DRIZZILE_ANIM_INDEX
            },
        },
        // Name: Drizzile
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 35 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_INTELEON_ANIM_INDEX
            },
        },
        // Name: Inteleon
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Skwovet
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Rookidee
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 18 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CORVISQUIRE_ANIM_INDEX
            },
        },
        // Name: Corvisquire
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 38 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CORVIKNIGHT_ANIM_INDEX
            },
        },
        // Name: Corviknight
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Blipbug
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 10 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DOTTLER_ANIM_INDEX
            },
        },
        // Name: Dottler
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ORBEETLE_ANIM_INDEX
            },
        },
        // Name: Orbeetle
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Nickit
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 18 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_THIEVUL_ANIM_INDEX
            },
        },
        // Name: Thievul
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Gossifleur
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ELDEGOSS_ANIM_INDEX
            },
        },
        // Name: Eldegoss
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Wooloo
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Chewtle
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 22 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DREDNAW_ANIM_INDEX
            },
        },
        // Name: Drednaw
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Yamper
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 25 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Applin
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 2,
            .animation_indices = {
                PMD_FLAPPLE_ANIM_INDEX ,PMD_APPLETUN_ANIM_INDEX
            },
        },
        // Name: Flapple
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Appletun
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Silicobra
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_SANDACONDA_ANIM_INDEX
            },
        },
        // Name: Sandaconda
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cramorant
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Arrokuda
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 26 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Toxel
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_TOXTRICITY_ANIM_INDEX
            },
        },
        // Name: Toxtricity
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sizzlipede
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_CENTISKORCH_ANIM_INDEX
            },
        },
        // Name: Centiskorch
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Clobbopus
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GRAPPLOCT_ANIM_INDEX
            },
        },
        // Name: Grapploct
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sinistea
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_POLTEAGEIST_ANIM_INDEX
            },
        },
        // Name: Polteageist
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Hatenna
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_HATTREM_ANIM_INDEX
            },
        },
        // Name: Hattrem
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 42 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_HATTERENE_ANIM_INDEX
            },
        },
        // Name: Hatterene
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Impidimp
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_MORGREM_ANIM_INDEX
            },
        },
        // Name: Morgrem
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 42 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_GRIMMSNARL_ANIM_INDEX
            },
        },
        // Name: Grimmsnarl
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Obstagoon
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Cursola
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sirfetchd
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Runerigus
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Milcery
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_ALCREMIE_ANIM_INDEX
            },
        },
        // Name: Alcremie
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Pincurchin
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Snom
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_FROSMOTH_ANIM_INDEX
            },
        },
        // Name: Frosmoth
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Stonjourner
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Eiscue
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Indeedee
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Morpeko
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Copperajah
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Dracozolt
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Arctozolt
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Dracovish
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Arctovish
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Duraludon
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Dreepy
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 50 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DRAKLOAK_ANIM_INDEX
            },
        },
        // Name: Drakloak
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 60 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_DRAGAPULT_ANIM_INDEX
            },
        },
        // Name: Dragapult
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Zacian
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Eternatus
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Kubfu
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PMD_URSHIFU_ANIM_INDEX
            },
        },
        // Name: Urshifu
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Regieleki
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Regidrago
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Spectrier
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Calyrex
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Wyrdeer
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Kleavor
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Ursaluna
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Basculegion
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sneasler
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Overqwil
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Enamorus
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },

    };
    static_assert(PMD_ANIM_COUNT < UINT16_MAX, "anim index does not fit in compact uint16_t");
    animation::animation_evolution_data_t get_pmd_evolution_data(size_t index) {
        using namespace assets;
        assert(LEN_ARRAY(pmd_evol_data_table) == PMD_ANIM_COUNT);
        assert(index < PMD_ANIM_COUNT);
        auto result = expand_evolution_data(pmd_evol_data_table[index]);
        return result;
    }

    static constexpr animation::animation_evolution_stage_indices_type_t pmd_evol_stage_baby_indices[] ASSETS_PMD_EVOL_DATA_SECTION = {
        PMD_PICHU_ANIM_INDEX,
        PMD_CLEFFA_ANIM_INDEX,
        PMD_IGGLYBUFF_ANIM_INDEX,
        PMD_TOGEPI_ANIM_INDEX,
        PMD_TYROGUE_ANIM_INDEX,
        PMD_SMOOCHUM_ANIM_INDEX,
        PMD_ELEKID_ANIM_INDEX,
        PMD_MAGBY_ANIM_INDEX,
        PMD_AZURILL_ANIM_INDEX,
        PMD_WYNAUT_ANIM_INDEX,
        PMD_BUDEW_ANIM_INDEX,
        PMD_CHINGLING_ANIM_INDEX,
        PMD_BONSLY_ANIM_INDEX,
        PMD_MIME_JR_ANIM_INDEX,
        PMD_HAPPINY_ANIM_INDEX,
        PMD_MUNCHLAX_ANIM_INDEX,
        PMD_RIOLU_ANIM_INDEX,
        PMD_MANTYKE_ANIM_INDEX,
        PMD_TOXEL_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t pmd_evol_stage_stagei_indices[] ASSETS_PMD_EVOL_DATA_SECTION = {
        PMD_BULBASAUR_ANIM_INDEX,
        PMD_CHARMANDER_ANIM_INDEX,
        PMD_SQUIRTLE_ANIM_INDEX,
        PMD_CATERPIE_ANIM_INDEX,
        PMD_WEEDLE_ANIM_INDEX,
        PMD_PIDGEY_ANIM_INDEX,
        PMD_RATTATA_ANIM_INDEX,
        PMD_SPEAROW_ANIM_INDEX,
        PMD_EKANS_ANIM_INDEX,
        PMD_PIKACHU_ANIM_INDEX,
        PMD_SANDSHREW_ANIM_INDEX,
        PMD_NIDORAN_F_ANIM_INDEX,
        PMD_NIDORAN_M_ANIM_INDEX,
        PMD_CLEFAIRY_ANIM_INDEX,
        PMD_VULPIX_ANIM_INDEX,
        PMD_JIGGLYPUFF_ANIM_INDEX,
        PMD_ZUBAT_ANIM_INDEX,
        PMD_ODDISH_ANIM_INDEX,
        PMD_PARAS_ANIM_INDEX,
        PMD_VENONAT_ANIM_INDEX,
        PMD_DIGLETT_ANIM_INDEX,
        PMD_MEOWTH_ANIM_INDEX,
        PMD_PSYDUCK_ANIM_INDEX,
        PMD_MANKEY_ANIM_INDEX,
        PMD_GROWLITHE_ANIM_INDEX,
        PMD_POLIWAG_ANIM_INDEX,
        PMD_ABRA_ANIM_INDEX,
        PMD_MACHOP_ANIM_INDEX,
        PMD_BELLSPROUT_ANIM_INDEX,
        PMD_TENTACOOL_ANIM_INDEX,
        PMD_GEODUDE_ANIM_INDEX,
        PMD_PONYTA_ANIM_INDEX,
        PMD_SLOWPOKE_ANIM_INDEX,
        PMD_MAGNEMITE_ANIM_INDEX,
        PMD_FARFETCHD_ANIM_INDEX,
        PMD_DODUO_ANIM_INDEX,
        PMD_SEEL_ANIM_INDEX,
        PMD_GRIMER_ANIM_INDEX,
        PMD_SHELLDER_ANIM_INDEX,
        PMD_GASTLY_ANIM_INDEX,
        PMD_ONIX_ANIM_INDEX,
        PMD_DROWZEE_ANIM_INDEX,
        PMD_KRABBY_ANIM_INDEX,
        PMD_VOLTORB_ANIM_INDEX,
        PMD_EXEGGCUTE_ANIM_INDEX,
        PMD_CUBONE_ANIM_INDEX,
        PMD_HITMONLEE_ANIM_INDEX,
        PMD_HITMONCHAN_ANIM_INDEX,
        PMD_LICKITUNG_ANIM_INDEX,
        PMD_KOFFING_ANIM_INDEX,
        PMD_RHYHORN_ANIM_INDEX,
        PMD_CHANSEY_ANIM_INDEX,
        PMD_TANGELA_ANIM_INDEX,
        PMD_KANGASKHAN_ANIM_INDEX,
        PMD_HORSEA_ANIM_INDEX,
        PMD_GOLDEEN_ANIM_INDEX,
        PMD_STARYU_ANIM_INDEX,
        PMD_MR_MIME_ANIM_INDEX,
        PMD_SCYTHER_ANIM_INDEX,
        PMD_JYNX_ANIM_INDEX,
        PMD_ELECTABUZZ_ANIM_INDEX,
        PMD_MAGMAR_ANIM_INDEX,
        PMD_PINSIR_ANIM_INDEX,
        PMD_TAUROS_ANIM_INDEX,
        PMD_MAGIKARP_ANIM_INDEX,
        PMD_LAPRAS_ANIM_INDEX,
        PMD_DITTO_ANIM_INDEX,
        PMD_EEVEE_ANIM_INDEX,
        PMD_PORYGON_ANIM_INDEX,
        PMD_OMANYTE_ANIM_INDEX,
        PMD_KABUTO_ANIM_INDEX,
        PMD_AERODACTYL_ANIM_INDEX,
        PMD_SNORLAX_ANIM_INDEX,
        PMD_ARTICUNO_ANIM_INDEX,
        PMD_ZAPDOS_ANIM_INDEX,
        PMD_MOLTRES_ANIM_INDEX,
        PMD_DRATINI_ANIM_INDEX,
        PMD_MEWTWO_ANIM_INDEX,
        PMD_MEW_ANIM_INDEX,
        PMD_CHIKORITA_ANIM_INDEX,
        PMD_CYNDAQUIL_ANIM_INDEX,
        PMD_TOTODILE_ANIM_INDEX,
        PMD_SENTRET_ANIM_INDEX,
        PMD_HOOTHOOT_ANIM_INDEX,
        PMD_LEDYBA_ANIM_INDEX,
        PMD_SPINARAK_ANIM_INDEX,
        PMD_CHINCHOU_ANIM_INDEX,
        PMD_TOGETIC_ANIM_INDEX,
        PMD_NATU_ANIM_INDEX,
        PMD_MAREEP_ANIM_INDEX,
        PMD_MARILL_ANIM_INDEX,
        PMD_SUDOWOODO_ANIM_INDEX,
        PMD_HOPPIP_ANIM_INDEX,
        PMD_AIPOM_ANIM_INDEX,
        PMD_SUNKERN_ANIM_INDEX,
        PMD_YANMA_ANIM_INDEX,
        PMD_WOOPER_ANIM_INDEX,
        PMD_MURKROW_ANIM_INDEX,
        PMD_MISDREAVUS_ANIM_INDEX,
        PMD_UNOWN_ANIM_INDEX,
        PMD_WOBBUFFET_ANIM_INDEX,
        PMD_GIRAFARIG_ANIM_INDEX,
        PMD_PINECO_ANIM_INDEX,
        PMD_DUNSPARCE_ANIM_INDEX,
        PMD_GLIGAR_ANIM_INDEX,
        PMD_SNUBBULL_ANIM_INDEX,
        PMD_QWILFISH_ANIM_INDEX,
        PMD_SHUCKLE_ANIM_INDEX,
        PMD_HERACROSS_ANIM_INDEX,
        PMD_SNEASEL_ANIM_INDEX,
        PMD_TEDDIURSA_ANIM_INDEX,
        PMD_SLUGMA_ANIM_INDEX,
        PMD_SWINUB_ANIM_INDEX,
        PMD_CORSOLA_ANIM_INDEX,
        PMD_REMORAID_ANIM_INDEX,
        PMD_DELIBIRD_ANIM_INDEX,
        PMD_MANTINE_ANIM_INDEX,
        PMD_SKARMORY_ANIM_INDEX,
        PMD_HOUNDOUR_ANIM_INDEX,
        PMD_PHANPY_ANIM_INDEX,
        PMD_STANTLER_ANIM_INDEX,
        PMD_SMEARGLE_ANIM_INDEX,
        PMD_HITMONTOP_ANIM_INDEX,
        PMD_MILTANK_ANIM_INDEX,
        PMD_RAIKOU_ANIM_INDEX,
        PMD_ENTEI_ANIM_INDEX,
        PMD_SUICUNE_ANIM_INDEX,
        PMD_LARVITAR_ANIM_INDEX,
        PMD_LUGIA_ANIM_INDEX,
        PMD_HO_OH_ANIM_INDEX,
        PMD_CELEBI_ANIM_INDEX,
        PMD_TREECKO_ANIM_INDEX,
        PMD_TORCHIC_ANIM_INDEX,
        PMD_MUDKIP_ANIM_INDEX,
        PMD_POOCHYENA_ANIM_INDEX,
        PMD_ZIGZAGOON_ANIM_INDEX,
        PMD_WURMPLE_ANIM_INDEX,
        PMD_LOTAD_ANIM_INDEX,
        PMD_SEEDOT_ANIM_INDEX,
        PMD_TAILLOW_ANIM_INDEX,
        PMD_WINGULL_ANIM_INDEX,
        PMD_RALTS_ANIM_INDEX,
        PMD_SURSKIT_ANIM_INDEX,
        PMD_SHROOMISH_ANIM_INDEX,
        PMD_SLAKOTH_ANIM_INDEX,
        PMD_NINCADA_ANIM_INDEX,
        PMD_WHISMUR_ANIM_INDEX,
        PMD_MAKUHITA_ANIM_INDEX,
        PMD_NOSEPASS_ANIM_INDEX,
        PMD_SKITTY_ANIM_INDEX,
        PMD_SABLEYE_ANIM_INDEX,
        PMD_MAWILE_ANIM_INDEX,
        PMD_ARON_ANIM_INDEX,
        PMD_MEDITITE_ANIM_INDEX,
        PMD_ELECTRIKE_ANIM_INDEX,
        PMD_PLUSLE_ANIM_INDEX,
        PMD_MINUN_ANIM_INDEX,
        PMD_VOLBEAT_ANIM_INDEX,
        PMD_ILLUMISE_ANIM_INDEX,
        PMD_ROSELIA_ANIM_INDEX,
        PMD_GULPIN_ANIM_INDEX,
        PMD_CARVANHA_ANIM_INDEX,
        PMD_WAILMER_ANIM_INDEX,
        PMD_NUMEL_ANIM_INDEX,
        PMD_TORKOAL_ANIM_INDEX,
        PMD_SPOINK_ANIM_INDEX,
        PMD_SPINDA_ANIM_INDEX,
        PMD_TRAPINCH_ANIM_INDEX,
        PMD_CACNEA_ANIM_INDEX,
        PMD_SWABLU_ANIM_INDEX,
        PMD_ZANGOOSE_ANIM_INDEX,
        PMD_SEVIPER_ANIM_INDEX,
        PMD_LUNATONE_ANIM_INDEX,
        PMD_SOLROCK_ANIM_INDEX,
        PMD_BARBOACH_ANIM_INDEX,
        PMD_CORPHISH_ANIM_INDEX,
        PMD_BALTOY_ANIM_INDEX,
        PMD_LILEEP_ANIM_INDEX,
        PMD_ANORITH_ANIM_INDEX,
        PMD_FEEBAS_ANIM_INDEX,
        PMD_CASTFORM_ANIM_INDEX,
        PMD_KECLEON_ANIM_INDEX,
        PMD_SHUPPET_ANIM_INDEX,
        PMD_DUSKULL_ANIM_INDEX,
        PMD_TROPIUS_ANIM_INDEX,
        PMD_CHIMECHO_ANIM_INDEX,
        PMD_ABSOL_ANIM_INDEX,
        PMD_SNORUNT_ANIM_INDEX,
        PMD_SPHEAL_ANIM_INDEX,
        PMD_CLAMPERL_ANIM_INDEX,
        PMD_RELICANTH_ANIM_INDEX,
        PMD_LUVDISC_ANIM_INDEX,
        PMD_BAGON_ANIM_INDEX,
        PMD_BELDUM_ANIM_INDEX,
        PMD_REGIROCK_ANIM_INDEX,
        PMD_REGICE_ANIM_INDEX,
        PMD_REGISTEEL_ANIM_INDEX,
        PMD_LATIAS_ANIM_INDEX,
        PMD_LATIOS_ANIM_INDEX,
        PMD_KYOGRE_ANIM_INDEX,
        PMD_GROUDON_ANIM_INDEX,
        PMD_RAYQUAZA_ANIM_INDEX,
        PMD_JIRACHI_ANIM_INDEX,
        PMD_DEOXYS_ANIM_INDEX,
        PMD_TURTWIG_ANIM_INDEX,
        PMD_CHIMCHAR_ANIM_INDEX,
        PMD_PIPLUP_ANIM_INDEX,
        PMD_STARLY_ANIM_INDEX,
        PMD_BIDOOF_ANIM_INDEX,
        PMD_KRICKETOT_ANIM_INDEX,
        PMD_SHINX_ANIM_INDEX,
        PMD_CRANIDOS_ANIM_INDEX,
        PMD_SHIELDON_ANIM_INDEX,
        PMD_BURMY_ANIM_INDEX,
        PMD_COMBEE_ANIM_INDEX,
        PMD_PACHIRISU_ANIM_INDEX,
        PMD_BUIZEL_ANIM_INDEX,
        PMD_CHERUBI_ANIM_INDEX,
        PMD_SHELLOS_ANIM_INDEX,
        PMD_DRIFLOON_ANIM_INDEX,
        PMD_BUNEARY_ANIM_INDEX,
        PMD_GLAMEOW_ANIM_INDEX,
        PMD_STUNKY_ANIM_INDEX,
        PMD_BRONZOR_ANIM_INDEX,
        PMD_CHATOT_ANIM_INDEX,
        PMD_SPIRITOMB_ANIM_INDEX,
        PMD_GIBLE_ANIM_INDEX,
        PMD_LUCARIO_ANIM_INDEX,
        PMD_HIPPOPOTAS_ANIM_INDEX,
        PMD_SKORUPI_ANIM_INDEX,
        PMD_CROAGUNK_ANIM_INDEX,
        PMD_CARNIVINE_ANIM_INDEX,
        PMD_FINNEON_ANIM_INDEX,
        PMD_SNOVER_ANIM_INDEX,
        PMD_ROTOM_ANIM_INDEX,
        PMD_UXIE_ANIM_INDEX,
        PMD_MESPRIT_ANIM_INDEX,
        PMD_AZELF_ANIM_INDEX,
        PMD_DIALGA_ANIM_INDEX,
        PMD_PALKIA_ANIM_INDEX,
        PMD_HEATRAN_ANIM_INDEX,
        PMD_REGIGIGAS_ANIM_INDEX,
        PMD_GIRATINA_ANIM_INDEX,
        PMD_CRESSELIA_ANIM_INDEX,
        PMD_PHIONE_ANIM_INDEX,
        PMD_DARKRAI_ANIM_INDEX,
        PMD_SHAYMIN_ANIM_INDEX,
        PMD_ARCEUS_ANIM_INDEX,
        PMD_VICTINI_ANIM_INDEX,
        PMD_SNIVY_ANIM_INDEX,
        PMD_TEPIG_ANIM_INDEX,
        PMD_OSHAWOTT_ANIM_INDEX,
        PMD_PATRAT_ANIM_INDEX,
        PMD_LILLIPUP_ANIM_INDEX,
        PMD_PURRLOIN_ANIM_INDEX,
        PMD_PANSAGE_ANIM_INDEX,
        PMD_PANSEAR_ANIM_INDEX,
        PMD_PANPOUR_ANIM_INDEX,
        PMD_MUNNA_ANIM_INDEX,
        PMD_PIDOVE_ANIM_INDEX,
        PMD_ROGGENROLA_ANIM_INDEX,
        PMD_WOOBAT_ANIM_INDEX,
        PMD_DRILBUR_ANIM_INDEX,
        PMD_AUDINO_ANIM_INDEX,
        PMD_TIMBURR_ANIM_INDEX,
        PMD_TYMPOLE_ANIM_INDEX,
        PMD_SEWADDLE_ANIM_INDEX,
        PMD_VENIPEDE_ANIM_INDEX,
        PMD_COTTONEE_ANIM_INDEX,
        PMD_PETILIL_ANIM_INDEX,
        PMD_BASCULIN_ANIM_INDEX,
        PMD_SANDILE_ANIM_INDEX,
        PMD_DARUMAKA_ANIM_INDEX,
        PMD_MARACTUS_ANIM_INDEX,
        PMD_DWEBBLE_ANIM_INDEX,
        PMD_SCRAGGY_ANIM_INDEX,
        PMD_SIGILYPH_ANIM_INDEX,
        PMD_YAMASK_ANIM_INDEX,
        PMD_ARCHEN_ANIM_INDEX,
        PMD_TRUBBISH_ANIM_INDEX,
        PMD_ZORUA_ANIM_INDEX,
        PMD_MINCCINO_ANIM_INDEX,
        PMD_GOTHITA_ANIM_INDEX,
        PMD_SOLOSIS_ANIM_INDEX,
        PMD_VANILLITE_ANIM_INDEX,
        PMD_DEERLING_ANIM_INDEX,
        PMD_EMOLGA_ANIM_INDEX,
        PMD_KARRABLAST_ANIM_INDEX,
        PMD_FOONGUS_ANIM_INDEX,
        PMD_ALOMOMOLA_ANIM_INDEX,
        PMD_JOLTIK_ANIM_INDEX,
        PMD_FERROSEED_ANIM_INDEX,
        PMD_TYNAMO_ANIM_INDEX,
        PMD_ELGYEM_ANIM_INDEX,
        PMD_LITWICK_ANIM_INDEX,
        PMD_AXEW_ANIM_INDEX,
        PMD_CUBCHOO_ANIM_INDEX,
        PMD_CRYOGONAL_ANIM_INDEX,
        PMD_STUNFISK_ANIM_INDEX,
        PMD_MIENFOO_ANIM_INDEX,
        PMD_DRUDDIGON_ANIM_INDEX,
        PMD_GOLETT_ANIM_INDEX,
        PMD_PAWNIARD_ANIM_INDEX,
        PMD_RUFFLET_ANIM_INDEX,
        PMD_VULLABY_ANIM_INDEX,
        PMD_HEATMOR_ANIM_INDEX,
        PMD_DURANT_ANIM_INDEX,
        PMD_DEINO_ANIM_INDEX,
        PMD_LARVESTA_ANIM_INDEX,
        PMD_COBALION_ANIM_INDEX,
        PMD_TERRAKION_ANIM_INDEX,
        PMD_VIRIZION_ANIM_INDEX,
        PMD_TORNADUS_ANIM_INDEX,
        PMD_THUNDURUS_ANIM_INDEX,
        PMD_RESHIRAM_ANIM_INDEX,
        PMD_ZEKROM_ANIM_INDEX,
        PMD_LANDORUS_ANIM_INDEX,
        PMD_KYUREM_ANIM_INDEX,
        PMD_KELDEO_ANIM_INDEX,
        PMD_MELOETTA_ANIM_INDEX,
        PMD_GENESECT_ANIM_INDEX,
        PMD_CHESPIN_ANIM_INDEX,
        PMD_FENNEKIN_ANIM_INDEX,
        PMD_FROAKIE_ANIM_INDEX,
        PMD_BUNNELBY_ANIM_INDEX,
        PMD_FLETCHLING_ANIM_INDEX,
        PMD_SCATTERBUG_ANIM_INDEX,
        PMD_LITLEO_ANIM_INDEX,
        PMD_FLABEBE_ANIM_INDEX,
        PMD_SKIDDO_ANIM_INDEX,
        PMD_PANCHAM_ANIM_INDEX,
        PMD_FURFROU_ANIM_INDEX,
        PMD_ESPURR_ANIM_INDEX,
        PMD_HONEDGE_ANIM_INDEX,
        PMD_SPRITZEE_ANIM_INDEX,
        PMD_SWIRLIX_ANIM_INDEX,
        PMD_INKAY_ANIM_INDEX,
        PMD_BINACLE_ANIM_INDEX,
        PMD_SKRELP_ANIM_INDEX,
        PMD_CLAUNCHER_ANIM_INDEX,
        PMD_HELIOPTILE_ANIM_INDEX,
        PMD_TYRUNT_ANIM_INDEX,
        PMD_AMAURA_ANIM_INDEX,
        PMD_HAWLUCHA_ANIM_INDEX,
        PMD_DEDENNE_ANIM_INDEX,
        PMD_CARBINK_ANIM_INDEX,
        PMD_GOOMY_ANIM_INDEX,
        PMD_KLEFKI_ANIM_INDEX,
        PMD_PHANTUMP_ANIM_INDEX,
        PMD_PUMPKABOO_ANIM_INDEX,
        PMD_BERGMITE_ANIM_INDEX,
        PMD_NOIBAT_ANIM_INDEX,
        PMD_XERNEAS_ANIM_INDEX,
        PMD_YVELTAL_ANIM_INDEX,
        PMD_ZYGARDE_ANIM_INDEX,
        PMD_DIANCIE_ANIM_INDEX,
        PMD_HOOPA_ANIM_INDEX,
        PMD_VOLCANION_ANIM_INDEX,
        PMD_ROWLET_ANIM_INDEX,
        PMD_LITTEN_ANIM_INDEX,
        PMD_POPPLIO_ANIM_INDEX,
        PMD_GRUBBIN_ANIM_INDEX,
        PMD_CRABRAWLER_ANIM_INDEX,
        PMD_CUTIEFLY_ANIM_INDEX,
        PMD_ROCKRUFF_ANIM_INDEX,
        PMD_WISHIWASHI_ANIM_INDEX,
        PMD_MAREANIE_ANIM_INDEX,
        PMD_MUDBRAY_ANIM_INDEX,
        PMD_DEWPIDER_ANIM_INDEX,
        PMD_FOMANTIS_ANIM_INDEX,
        PMD_MORELULL_ANIM_INDEX,
        PMD_SALANDIT_ANIM_INDEX,
        PMD_STUFFUL_ANIM_INDEX,
        PMD_BOUNSWEET_ANIM_INDEX,
        PMD_COMFEY_ANIM_INDEX,
        PMD_PASSIMIAN_ANIM_INDEX,
        PMD_WIMPOD_ANIM_INDEX,
        PMD_SANDYGAST_ANIM_INDEX,
        PMD_PYUKUMUKU_ANIM_INDEX,
        PMD_TYPE_NULL_ANIM_INDEX,
        PMD_MINIOR_ANIM_INDEX,
        PMD_KOMALA_ANIM_INDEX,
        PMD_TURTONATOR_ANIM_INDEX,
        PMD_TOGEDEMARU_ANIM_INDEX,
        PMD_MIMIKYU_ANIM_INDEX,
        PMD_BRUXISH_ANIM_INDEX,
        PMD_DRAMPA_ANIM_INDEX,
        PMD_DHELMISE_ANIM_INDEX,
        PMD_JANGMO_O_ANIM_INDEX,
        PMD_TAPU_KOKO_ANIM_INDEX,
        PMD_TAPU_LELE_ANIM_INDEX,
        PMD_TAPU_BULU_ANIM_INDEX,
        PMD_TAPU_FINI_ANIM_INDEX,
        PMD_COSMOG_ANIM_INDEX,
        PMD_NIHILEGO_ANIM_INDEX,
        PMD_BUZZWOLE_ANIM_INDEX,
        PMD_PHEROMOSA_ANIM_INDEX,
        PMD_XURKITREE_ANIM_INDEX,
        PMD_CELESTEELA_ANIM_INDEX,
        PMD_KARTANA_ANIM_INDEX,
        PMD_GUZZLORD_ANIM_INDEX,
        PMD_NECROZMA_ANIM_INDEX,
        PMD_MAGEARNA_ANIM_INDEX,
        PMD_MARSHADOW_ANIM_INDEX,
        PMD_POIPOLE_ANIM_INDEX,
        PMD_STAKATAKA_ANIM_INDEX,
        PMD_BLACEPHALON_ANIM_INDEX,
        PMD_ZERAORA_ANIM_INDEX,
        PMD_MELTAN_ANIM_INDEX,
        PMD_GROOKEY_ANIM_INDEX,
        PMD_SCORBUNNY_ANIM_INDEX,
        PMD_SOBBLE_ANIM_INDEX,
        PMD_SKWOVET_ANIM_INDEX,
        PMD_ROOKIDEE_ANIM_INDEX,
        PMD_BLIPBUG_ANIM_INDEX,
        PMD_NICKIT_ANIM_INDEX,
        PMD_GOSSIFLEUR_ANIM_INDEX,
        PMD_WOOLOO_ANIM_INDEX,
        PMD_CHEWTLE_ANIM_INDEX,
        PMD_YAMPER_ANIM_INDEX,
        PMD_APPLIN_ANIM_INDEX,
        PMD_SILICOBRA_ANIM_INDEX,
        PMD_CRAMORANT_ANIM_INDEX,
        PMD_ARROKUDA_ANIM_INDEX,
        PMD_TOXTRICITY_ANIM_INDEX,
        PMD_SIZZLIPEDE_ANIM_INDEX,
        PMD_CLOBBOPUS_ANIM_INDEX,
        PMD_SINISTEA_ANIM_INDEX,
        PMD_HATENNA_ANIM_INDEX,
        PMD_IMPIDIMP_ANIM_INDEX,
        PMD_MILCERY_ANIM_INDEX,
        PMD_PINCURCHIN_ANIM_INDEX,
        PMD_SNOM_ANIM_INDEX,
        PMD_STONJOURNER_ANIM_INDEX,
        PMD_EISCUE_ANIM_INDEX,
        PMD_INDEEDEE_ANIM_INDEX,
        PMD_MORPEKO_ANIM_INDEX,
        PMD_DRACOZOLT_ANIM_INDEX,
        PMD_ARCTOZOLT_ANIM_INDEX,
        PMD_DRACOVISH_ANIM_INDEX,
        PMD_ARCTOVISH_ANIM_INDEX,
        PMD_DURALUDON_ANIM_INDEX,
        PMD_DREEPY_ANIM_INDEX,
        PMD_ZACIAN_ANIM_INDEX,
        PMD_ETERNATUS_ANIM_INDEX,
        PMD_KUBFU_ANIM_INDEX,
        PMD_REGIELEKI_ANIM_INDEX,
        PMD_REGIDRAGO_ANIM_INDEX,
        PMD_SPECTRIER_ANIM_INDEX,
        PMD_CALYREX_ANIM_INDEX,
        PMD_ENAMORUS_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t pmd_evol_stage_stageii_indices[] ASSETS_PMD_EVOL_DATA_SECTION = {
        PMD_IVYSAUR_ANIM_INDEX,
        PMD_CHARMELEON_ANIM_INDEX,
        PMD_WARTORTLE_ANIM_INDEX,
        PMD_METAPOD_ANIM_INDEX,
        PMD_KAKUNA_ANIM_INDEX,
        PMD_PIDGEOTTO_ANIM_INDEX,
        PMD_RATICATE_ANIM_INDEX,
        PMD_FEAROW_ANIM_INDEX,
        PMD_ARBOK_ANIM_INDEX,
        PMD_RAICHU_ANIM_INDEX,
        PMD_SANDSLASH_ANIM_INDEX,
        PMD_NIDORINA_ANIM_INDEX,
        PMD_NIDORINO_ANIM_INDEX,
        PMD_CLEFABLE_ANIM_INDEX,
        PMD_NINETALES_ANIM_INDEX,
        PMD_WIGGLYTUFF_ANIM_INDEX,
        PMD_GOLBAT_ANIM_INDEX,
        PMD_GLOOM_ANIM_INDEX,
        PMD_PARASECT_ANIM_INDEX,
        PMD_VENOMOTH_ANIM_INDEX,
        PMD_DUGTRIO_ANIM_INDEX,
        PMD_PERSIAN_ANIM_INDEX,
        PMD_GOLDUCK_ANIM_INDEX,
        PMD_PRIMEAPE_ANIM_INDEX,
        PMD_ARCANINE_ANIM_INDEX,
        PMD_POLIWHIRL_ANIM_INDEX,
        PMD_KADABRA_ANIM_INDEX,
        PMD_MACHOKE_ANIM_INDEX,
        PMD_WEEPINBELL_ANIM_INDEX,
        PMD_TENTACRUEL_ANIM_INDEX,
        PMD_GRAVELER_ANIM_INDEX,
        PMD_RAPIDASH_ANIM_INDEX,
        PMD_SLOWBRO_ANIM_INDEX,
        PMD_MAGNETON_ANIM_INDEX,
        PMD_DODRIO_ANIM_INDEX,
        PMD_DEWGONG_ANIM_INDEX,
        PMD_MUK_ANIM_INDEX,
        PMD_CLOYSTER_ANIM_INDEX,
        PMD_HAUNTER_ANIM_INDEX,
        PMD_HYPNO_ANIM_INDEX,
        PMD_KINGLER_ANIM_INDEX,
        PMD_ELECTRODE_ANIM_INDEX,
        PMD_EXEGGUTOR_ANIM_INDEX,
        PMD_MAROWAK_ANIM_INDEX,
        PMD_WEEZING_ANIM_INDEX,
        PMD_RHYDON_ANIM_INDEX,
        PMD_SEADRA_ANIM_INDEX,
        PMD_SEAKING_ANIM_INDEX,
        PMD_STARMIE_ANIM_INDEX,
        PMD_GYARADOS_ANIM_INDEX,
        PMD_VAPOREON_ANIM_INDEX,
        PMD_JOLTEON_ANIM_INDEX,
        PMD_FLAREON_ANIM_INDEX,
        PMD_OMASTAR_ANIM_INDEX,
        PMD_KABUTOPS_ANIM_INDEX,
        PMD_DRAGONAIR_ANIM_INDEX,
        PMD_BAYLEEF_ANIM_INDEX,
        PMD_QUILAVA_ANIM_INDEX,
        PMD_CROCONAW_ANIM_INDEX,
        PMD_FURRET_ANIM_INDEX,
        PMD_NOCTOWL_ANIM_INDEX,
        PMD_LEDIAN_ANIM_INDEX,
        PMD_ARIADOS_ANIM_INDEX,
        PMD_LANTURN_ANIM_INDEX,
        PMD_XATU_ANIM_INDEX,
        PMD_FLAAFFY_ANIM_INDEX,
        PMD_AZUMARILL_ANIM_INDEX,
        PMD_SKIPLOOM_ANIM_INDEX,
        PMD_SUNFLORA_ANIM_INDEX,
        PMD_QUAGSIRE_ANIM_INDEX,
        PMD_ESPEON_ANIM_INDEX,
        PMD_UMBREON_ANIM_INDEX,
        PMD_SLOWKING_ANIM_INDEX,
        PMD_FORRETRESS_ANIM_INDEX,
        PMD_STEELIX_ANIM_INDEX,
        PMD_GRANBULL_ANIM_INDEX,
        PMD_SCIZOR_ANIM_INDEX,
        PMD_URSARING_ANIM_INDEX,
        PMD_MAGCARGO_ANIM_INDEX,
        PMD_PILOSWINE_ANIM_INDEX,
        PMD_OCTILLERY_ANIM_INDEX,
        PMD_HOUNDOOM_ANIM_INDEX,
        PMD_DONPHAN_ANIM_INDEX,
        PMD_PORYGON2_ANIM_INDEX,
        PMD_BLISSEY_ANIM_INDEX,
        PMD_PUPITAR_ANIM_INDEX,
        PMD_GROVYLE_ANIM_INDEX,
        PMD_COMBUSKEN_ANIM_INDEX,
        PMD_MARSHTOMP_ANIM_INDEX,
        PMD_MIGHTYENA_ANIM_INDEX,
        PMD_LINOONE_ANIM_INDEX,
        PMD_SILCOON_ANIM_INDEX,
        PMD_CASCOON_ANIM_INDEX,
        PMD_LOMBRE_ANIM_INDEX,
        PMD_NUZLEAF_ANIM_INDEX,
        PMD_SWELLOW_ANIM_INDEX,
        PMD_PELIPPER_ANIM_INDEX,
        PMD_KIRLIA_ANIM_INDEX,
        PMD_MASQUERAIN_ANIM_INDEX,
        PMD_BRELOOM_ANIM_INDEX,
        PMD_VIGOROTH_ANIM_INDEX,
        PMD_NINJASK_ANIM_INDEX,
        PMD_SHEDINJA_ANIM_INDEX,
        PMD_LOUDRED_ANIM_INDEX,
        PMD_HARIYAMA_ANIM_INDEX,
        PMD_DELCATTY_ANIM_INDEX,
        PMD_LAIRON_ANIM_INDEX,
        PMD_MEDICHAM_ANIM_INDEX,
        PMD_MANECTRIC_ANIM_INDEX,
        PMD_SWALOT_ANIM_INDEX,
        PMD_SHARPEDO_ANIM_INDEX,
        PMD_WAILORD_ANIM_INDEX,
        PMD_CAMERUPT_ANIM_INDEX,
        PMD_GRUMPIG_ANIM_INDEX,
        PMD_VIBRAVA_ANIM_INDEX,
        PMD_CACTURNE_ANIM_INDEX,
        PMD_ALTARIA_ANIM_INDEX,
        PMD_WHISCASH_ANIM_INDEX,
        PMD_CRAWDAUNT_ANIM_INDEX,
        PMD_CLAYDOL_ANIM_INDEX,
        PMD_CRADILY_ANIM_INDEX,
        PMD_ARMALDO_ANIM_INDEX,
        PMD_MILOTIC_ANIM_INDEX,
        PMD_BANETTE_ANIM_INDEX,
        PMD_DUSCLOPS_ANIM_INDEX,
        PMD_GLALIE_ANIM_INDEX,
        PMD_SEALEO_ANIM_INDEX,
        PMD_HUNTAIL_ANIM_INDEX,
        PMD_GOREBYSS_ANIM_INDEX,
        PMD_SHELGON_ANIM_INDEX,
        PMD_METANG_ANIM_INDEX,
        PMD_GROTLE_ANIM_INDEX,
        PMD_MONFERNO_ANIM_INDEX,
        PMD_PRINPLUP_ANIM_INDEX,
        PMD_STARAVIA_ANIM_INDEX,
        PMD_BIBAREL_ANIM_INDEX,
        PMD_KRICKETUNE_ANIM_INDEX,
        PMD_LUXIO_ANIM_INDEX,
        PMD_ROSERADE_ANIM_INDEX,
        PMD_RAMPARDOS_ANIM_INDEX,
        PMD_BASTIODON_ANIM_INDEX,
        PMD_WORMADAM_ANIM_INDEX,
        PMD_MOTHIM_ANIM_INDEX,
        PMD_VESPIQUEN_ANIM_INDEX,
        PMD_FLOATZEL_ANIM_INDEX,
        PMD_CHERRIM_ANIM_INDEX,
        PMD_GASTRODON_ANIM_INDEX,
        PMD_AMBIPOM_ANIM_INDEX,
        PMD_DRIFBLIM_ANIM_INDEX,
        PMD_LOPUNNY_ANIM_INDEX,
        PMD_MISMAGIUS_ANIM_INDEX,
        PMD_HONCHKROW_ANIM_INDEX,
        PMD_PURUGLY_ANIM_INDEX,
        PMD_SKUNTANK_ANIM_INDEX,
        PMD_BRONZONG_ANIM_INDEX,
        PMD_GABITE_ANIM_INDEX,
        PMD_HIPPOWDON_ANIM_INDEX,
        PMD_DRAPION_ANIM_INDEX,
        PMD_TOXICROAK_ANIM_INDEX,
        PMD_LUMINEON_ANIM_INDEX,
        PMD_ABOMASNOW_ANIM_INDEX,
        PMD_WEAVILE_ANIM_INDEX,
        PMD_LICKILICKY_ANIM_INDEX,
        PMD_TANGROWTH_ANIM_INDEX,
        PMD_ELECTIVIRE_ANIM_INDEX,
        PMD_MAGMORTAR_ANIM_INDEX,
        PMD_TOGEKISS_ANIM_INDEX,
        PMD_YANMEGA_ANIM_INDEX,
        PMD_LEAFEON_ANIM_INDEX,
        PMD_GLACEON_ANIM_INDEX,
        PMD_GLISCOR_ANIM_INDEX,
        PMD_PROBOPASS_ANIM_INDEX,
        PMD_FROSLASS_ANIM_INDEX,
        PMD_MANAPHY_ANIM_INDEX,
        PMD_SERVINE_ANIM_INDEX,
        PMD_PIGNITE_ANIM_INDEX,
        PMD_DEWOTT_ANIM_INDEX,
        PMD_WATCHOG_ANIM_INDEX,
        PMD_HERDIER_ANIM_INDEX,
        PMD_LIEPARD_ANIM_INDEX,
        PMD_SIMISAGE_ANIM_INDEX,
        PMD_MUSHARNA_ANIM_INDEX,
        PMD_BOLDORE_ANIM_INDEX,
        PMD_SWOOBAT_ANIM_INDEX,
        PMD_EXCADRILL_ANIM_INDEX,
        PMD_GURDURR_ANIM_INDEX,
        PMD_PALPITOAD_ANIM_INDEX,
        PMD_SWADLOON_ANIM_INDEX,
        PMD_WHIRLIPEDE_ANIM_INDEX,
        PMD_WHIMSICOTT_ANIM_INDEX,
        PMD_LILLIGANT_ANIM_INDEX,
        PMD_KROKOROK_ANIM_INDEX,
        PMD_DARMANITAN_ANIM_INDEX,
        PMD_SCRAFTY_ANIM_INDEX,
        PMD_COFAGRIGUS_ANIM_INDEX,
        PMD_ARCHEOPS_ANIM_INDEX,
        PMD_GARBODOR_ANIM_INDEX,
        PMD_ZOROARK_ANIM_INDEX,
        PMD_CINCCINO_ANIM_INDEX,
        PMD_GOTHORITA_ANIM_INDEX,
        PMD_DUOSION_ANIM_INDEX,
        PMD_SWANNA_ANIM_INDEX,
        PMD_VANILLISH_ANIM_INDEX,
        PMD_SAWSBUCK_ANIM_INDEX,
        PMD_ESCAVALIER_ANIM_INDEX,
        PMD_JELLICENT_ANIM_INDEX,
        PMD_GALVANTULA_ANIM_INDEX,
        PMD_FERROTHORN_ANIM_INDEX,
        PMD_EELEKTRIK_ANIM_INDEX,
        PMD_BEHEEYEM_ANIM_INDEX,
        PMD_LAMPENT_ANIM_INDEX,
        PMD_FRAXURE_ANIM_INDEX,
        PMD_BEARTIC_ANIM_INDEX,
        PMD_MIENSHAO_ANIM_INDEX,
        PMD_GOLURK_ANIM_INDEX,
        PMD_BISHARP_ANIM_INDEX,
        PMD_BRAVIARY_ANIM_INDEX,
        PMD_MANDIBUZZ_ANIM_INDEX,
        PMD_ZWEILOUS_ANIM_INDEX,
        PMD_VOLCARONA_ANIM_INDEX,
        PMD_QUILLADIN_ANIM_INDEX,
        PMD_BRAIXEN_ANIM_INDEX,
        PMD_FROGADIER_ANIM_INDEX,
        PMD_FLETCHINDER_ANIM_INDEX,
        PMD_SPEWPA_ANIM_INDEX,
        PMD_FLOETTE_ANIM_INDEX,
        PMD_GOGOAT_ANIM_INDEX,
        PMD_PANGORO_ANIM_INDEX,
        PMD_MEOWSTIC_ANIM_INDEX,
        PMD_DOUBLADE_ANIM_INDEX,
        PMD_AROMATISSE_ANIM_INDEX,
        PMD_SLURPUFF_ANIM_INDEX,
        PMD_MALAMAR_ANIM_INDEX,
        PMD_BARBARACLE_ANIM_INDEX,
        PMD_DRAGALGE_ANIM_INDEX,
        PMD_CLAWITZER_ANIM_INDEX,
        PMD_HELIOLISK_ANIM_INDEX,
        PMD_TYRANTRUM_ANIM_INDEX,
        PMD_AURORUS_ANIM_INDEX,
        PMD_SYLVEON_ANIM_INDEX,
        PMD_SLIGGOO_ANIM_INDEX,
        PMD_TREVENANT_ANIM_INDEX,
        PMD_GOURGEIST_ANIM_INDEX,
        PMD_NOIVERN_ANIM_INDEX,
        PMD_DARTRIX_ANIM_INDEX,
        PMD_TORRACAT_ANIM_INDEX,
        PMD_BRIONNE_ANIM_INDEX,
        PMD_CHARJABUG_ANIM_INDEX,
        PMD_CRABOMINABLE_ANIM_INDEX,
        PMD_RIBOMBEE_ANIM_INDEX,
        PMD_LYCANROC_ANIM_INDEX,
        PMD_MUDSDALE_ANIM_INDEX,
        PMD_ARAQUANID_ANIM_INDEX,
        PMD_LURANTIS_ANIM_INDEX,
        PMD_SALAZZLE_ANIM_INDEX,
        PMD_BEWEAR_ANIM_INDEX,
        PMD_STEENEE_ANIM_INDEX,
        PMD_GOLISOPOD_ANIM_INDEX,
        PMD_PALOSSAND_ANIM_INDEX,
        PMD_SILVALLY_ANIM_INDEX,
        PMD_HAKAMO_O_ANIM_INDEX,
        PMD_COSMOEM_ANIM_INDEX,
        PMD_NAGANADEL_ANIM_INDEX,
        PMD_MELMETAL_ANIM_INDEX,
        PMD_THWACKEY_ANIM_INDEX,
        PMD_RABOOT_ANIM_INDEX,
        PMD_DRIZZILE_ANIM_INDEX,
        PMD_CORVISQUIRE_ANIM_INDEX,
        PMD_DOTTLER_ANIM_INDEX,
        PMD_THIEVUL_ANIM_INDEX,
        PMD_ELDEGOSS_ANIM_INDEX,
        PMD_DREDNAW_ANIM_INDEX,
        PMD_FLAPPLE_ANIM_INDEX,
        PMD_APPLETUN_ANIM_INDEX,
        PMD_SANDACONDA_ANIM_INDEX,
        PMD_CENTISKORCH_ANIM_INDEX,
        PMD_GRAPPLOCT_ANIM_INDEX,
        PMD_POLTEAGEIST_ANIM_INDEX,
        PMD_HATTREM_ANIM_INDEX,
        PMD_MORGREM_ANIM_INDEX,
        PMD_CURSOLA_ANIM_INDEX,
        PMD_SIRFETCHD_ANIM_INDEX,
        PMD_RUNERIGUS_ANIM_INDEX,
        PMD_ALCREMIE_ANIM_INDEX,
        PMD_FROSMOTH_ANIM_INDEX,
        PMD_COPPERAJAH_ANIM_INDEX,
        PMD_DRAKLOAK_ANIM_INDEX,
        PMD_URSHIFU_ANIM_INDEX,
        PMD_WYRDEER_ANIM_INDEX,
        PMD_KLEAVOR_ANIM_INDEX,
        PMD_BASCULEGION_ANIM_INDEX,
        PMD_SNEASLER_ANIM_INDEX,
        PMD_OVERQWIL_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t pmd_evol_stage_stageiii_indices[] ASSETS_PMD_EVOL_DATA_SECTION = {
        PMD_VENUSAUR_ANIM_INDEX,
        PMD_CHARIZARD_ANIM_INDEX,
        PMD_BLASTOISE_ANIM_INDEX,
        PMD_BUTTERFREE_ANIM_INDEX,
        PMD_BEEDRILL_ANIM_INDEX,
        PMD_PIDGEOT_ANIM_INDEX,
        PMD_NIDOQUEEN_ANIM_INDEX,
        PMD_NIDOKING_ANIM_INDEX,
        PMD_VILEPLUME_ANIM_INDEX,
        PMD_POLIWRATH_ANIM_INDEX,
        PMD_ALAKAZAM_ANIM_INDEX,
        PMD_MACHAMP_ANIM_INDEX,
        PMD_VICTREEBEL_ANIM_INDEX,
        PMD_GOLEM_ANIM_INDEX,
        PMD_GENGAR_ANIM_INDEX,
        PMD_DRAGONITE_ANIM_INDEX,
        PMD_MEGANIUM_ANIM_INDEX,
        PMD_TYPHLOSION_ANIM_INDEX,
        PMD_FERALIGATR_ANIM_INDEX,
        PMD_CROBAT_ANIM_INDEX,
        PMD_AMPHAROS_ANIM_INDEX,
        PMD_BELLOSSOM_ANIM_INDEX,
        PMD_POLITOED_ANIM_INDEX,
        PMD_JUMPLUFF_ANIM_INDEX,
        PMD_KINGDRA_ANIM_INDEX,
        PMD_TYRANITAR_ANIM_INDEX,
        PMD_SCEPTILE_ANIM_INDEX,
        PMD_BLAZIKEN_ANIM_INDEX,
        PMD_SWAMPERT_ANIM_INDEX,
        PMD_BEAUTIFLY_ANIM_INDEX,
        PMD_DUSTOX_ANIM_INDEX,
        PMD_LUDICOLO_ANIM_INDEX,
        PMD_SHIFTRY_ANIM_INDEX,
        PMD_GARDEVOIR_ANIM_INDEX,
        PMD_SLAKING_ANIM_INDEX,
        PMD_EXPLOUD_ANIM_INDEX,
        PMD_AGGRON_ANIM_INDEX,
        PMD_FLYGON_ANIM_INDEX,
        PMD_WALREIN_ANIM_INDEX,
        PMD_SALAMENCE_ANIM_INDEX,
        PMD_METAGROSS_ANIM_INDEX,
        PMD_TORTERRA_ANIM_INDEX,
        PMD_INFERNAPE_ANIM_INDEX,
        PMD_EMPOLEON_ANIM_INDEX,
        PMD_STARAPTOR_ANIM_INDEX,
        PMD_LUXRAY_ANIM_INDEX,
        PMD_GARCHOMP_ANIM_INDEX,
        PMD_MAGNEZONE_ANIM_INDEX,
        PMD_RHYPERIOR_ANIM_INDEX,
        PMD_MAMOSWINE_ANIM_INDEX,
        PMD_PORYGON_Z_ANIM_INDEX,
        PMD_GALLADE_ANIM_INDEX,
        PMD_DUSKNOIR_ANIM_INDEX,
        PMD_SERPERIOR_ANIM_INDEX,
        PMD_EMBOAR_ANIM_INDEX,
        PMD_SAMUROTT_ANIM_INDEX,
        PMD_STOUTLAND_ANIM_INDEX,
        PMD_UNFEZANT_ANIM_INDEX,
        PMD_GIGALITH_ANIM_INDEX,
        PMD_CONKELDURR_ANIM_INDEX,
        PMD_SEISMITOAD_ANIM_INDEX,
        PMD_LEAVANNY_ANIM_INDEX,
        PMD_SCOLIPEDE_ANIM_INDEX,
        PMD_KROOKODILE_ANIM_INDEX,
        PMD_GOTHITELLE_ANIM_INDEX,
        PMD_REUNICLUS_ANIM_INDEX,
        PMD_VANILLUXE_ANIM_INDEX,
        PMD_EELEKTROSS_ANIM_INDEX,
        PMD_CHANDELURE_ANIM_INDEX,
        PMD_HAXORUS_ANIM_INDEX,
        PMD_HYDREIGON_ANIM_INDEX,
        PMD_CHESNAUGHT_ANIM_INDEX,
        PMD_DELPHOX_ANIM_INDEX,
        PMD_GRENINJA_ANIM_INDEX,
        PMD_TALONFLAME_ANIM_INDEX,
        PMD_VIVILLON_ANIM_INDEX,
        PMD_FLORGES_ANIM_INDEX,
        PMD_AEGISLASH_ANIM_INDEX,
        PMD_GOODRA_ANIM_INDEX,
        PMD_DECIDUEYE_ANIM_INDEX,
        PMD_INCINEROAR_ANIM_INDEX,
        PMD_PRIMARINA_ANIM_INDEX,
        PMD_TOUCANNON_ANIM_INDEX,
        PMD_VIKAVOLT_ANIM_INDEX,
        PMD_TSAREENA_ANIM_INDEX,
        PMD_KOMMO_O_ANIM_INDEX,
        PMD_SOLGALEO_ANIM_INDEX,
        PMD_LUNALA_ANIM_INDEX,
        PMD_RILLABOOM_ANIM_INDEX,
        PMD_CINDERACE_ANIM_INDEX,
        PMD_INTELEON_ANIM_INDEX,
        PMD_CORVIKNIGHT_ANIM_INDEX,
        PMD_ORBEETLE_ANIM_INDEX,
        PMD_HATTERENE_ANIM_INDEX,
        PMD_GRIMMSNARL_ANIM_INDEX,
        PMD_OBSTAGOON_ANIM_INDEX,
        PMD_DRAGAPULT_ANIM_INDEX,
        PMD_URSALUNA_ANIM_INDEX
    };
    animation::animation_evolution_stage_indices_t get_pmd_evolution_stage_indices(animation::animation_pkmn_evolution_stage_t stage) {
        switch (stage) {
            case animation::animation_pkmn_evolution_stage_t::Baby:
                return { pmd_evol_stage_baby_indices, LEN_ARRAY(pmd_evol_stage_baby_indices) };
            case animation::animation_pkmn_evolution_stage_t::StageI:
                return { pmd_evol_stage_stagei_indices, LEN_ARRAY(pmd_evol_stage_stagei_indices) };
            case animation::animation_pkmn_evolution_stage_t::StageII:
                return { pmd_evol_stage_stageii_indices, LEN_ARRAY(pmd_evol_stage_stageii_indices) };
            case animation::animation_pkmn_evolution_stage_t::StageIII:
                return { pmd_evol_stage_stageiii_indices, LEN_ARRAY(pmd_evol_stage_stageiii_indices) };
            default:
                break;
        }
        return {};
    }
}

