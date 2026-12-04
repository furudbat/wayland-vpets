#include "embedded_assets/embedded_image.h"
#include "embedded_assets/pkmn/pkmn.hpp"
#include "embedded_assets/pkmn/pkmn_evol.h"
#include "graphics/animation_shared_memory.h"

/// @NOTE: Generated evolution data pkmn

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
    static constexpr compact_evolution_data_t pkmn_evol_data_table[] ASSETS_PKMN_EVOL_DATA_SECTION = {
        // Name: Bulbasaur
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 16 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_IVYSAUR_ANIM_INDEX
            },
        },
        // Name: Ivysaur
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_VENUSAUR_ANIM_INDEX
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
                PKMN_CHARMELEON_ANIM_INDEX
            },
        },
        // Name: Charmeleon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_CHARIZARD_ANIM_INDEX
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
                PKMN_WARTORTLE_ANIM_INDEX
            },
        },
        // Name: Wartortle
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_BLASTOISE_ANIM_INDEX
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
                PKMN_METAPOD_ANIM_INDEX
            },
        },
        // Name: Metapod
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 10 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_BUTTERFREE_ANIM_INDEX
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
                PKMN_KAKUNA_ANIM_INDEX
            },
        },
        // Name: Kakuna
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 10 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_BEEDRILL_ANIM_INDEX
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
                PKMN_PIDGEOTTO_ANIM_INDEX
            },
        },
        // Name: Pidgeotto
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_PIDGEOT_ANIM_INDEX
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
                PKMN_RATICATE_ANIM_INDEX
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
                PKMN_FEAROW_ANIM_INDEX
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
                PKMN_ARBOK_ANIM_INDEX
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
                PKMN_RAICHU_ANIM_INDEX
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
                PKMN_SANDSLASH_ANIM_INDEX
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
                PKMN_NIDORINA_ANIM_INDEX
            },
        },
        // Name: Nidorina
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_NIDOQUEEN_ANIM_INDEX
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
                PKMN_NIDORINO_ANIM_INDEX
            },
        },
        // Name: Nidorino
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_NIDOKING_ANIM_INDEX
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
                PKMN_CLEFABLE_ANIM_INDEX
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
                PKMN_NINETALES_ANIM_INDEX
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
                PKMN_WIGGLYTUFF_ANIM_INDEX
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
                PKMN_GOLBAT_ANIM_INDEX
            },
        },
        // Name: Golbat
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_CROBAT_ANIM_INDEX
            },
        },
        // Name: Oddish
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 21 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_GLOOM_ANIM_INDEX
            },
        },
        // Name: Gloom
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 2,
            .animation_indices = {
                PKMN_VILEPLUME_ANIM_INDEX ,PKMN_BELLOSSOM_ANIM_INDEX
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
                PKMN_PARASECT_ANIM_INDEX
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
                PKMN_VENOMOTH_ANIM_INDEX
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
                PKMN_DUGTRIO_ANIM_INDEX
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
                PKMN_PERSIAN_ANIM_INDEX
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
                PKMN_GOLDUCK_ANIM_INDEX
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
                PKMN_PRIMEAPE_ANIM_INDEX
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
                PKMN_ARCANINE_ANIM_INDEX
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
                PKMN_POLIWHIRL_ANIM_INDEX
            },
        },
        // Name: Poliwhirl
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 2,
            .animation_indices = {
                PKMN_POLIWRATH_ANIM_INDEX ,PKMN_POLITOED_ANIM_INDEX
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
                PKMN_KADABRA_ANIM_INDEX
            },
        },
        // Name: Kadabra
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_ALAKAZAM_ANIM_INDEX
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
                PKMN_MACHOKE_ANIM_INDEX
            },
        },
        // Name: Machoke
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_MACHAMP_ANIM_INDEX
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
                PKMN_WEEPINBELL_ANIM_INDEX
            },
        },
        // Name: Weepinbell
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_VICTREEBEL_ANIM_INDEX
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
                PKMN_TENTACRUEL_ANIM_INDEX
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
                PKMN_GRAVELER_ANIM_INDEX
            },
        },
        // Name: Graveler
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_GOLEM_ANIM_INDEX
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
                PKMN_RAPIDASH_ANIM_INDEX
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
                PKMN_SLOWBRO_ANIM_INDEX ,PKMN_SLOWKING_ANIM_INDEX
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
                PKMN_MAGNETON_ANIM_INDEX
            },
        },
        // Name: Magneton
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_MAGNEZONE_ANIM_INDEX
            },
        },
        // Name: Farfetchd
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Doduo
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 31 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_DODRIO_ANIM_INDEX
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
                PKMN_DEWGONG_ANIM_INDEX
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
                PKMN_MUK_ANIM_INDEX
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
                PKMN_CLOYSTER_ANIM_INDEX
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
                PKMN_HAUNTER_ANIM_INDEX
            },
        },
        // Name: Haunter
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_GENGAR_ANIM_INDEX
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
                PKMN_STEELIX_ANIM_INDEX
            },
        },
        // Name: Drowzee
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 26 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_HYPNO_ANIM_INDEX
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
                PKMN_KINGLER_ANIM_INDEX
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
                PKMN_ELECTRODE_ANIM_INDEX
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
                PKMN_EXEGGUTOR_ANIM_INDEX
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
                PKMN_MAROWAK_ANIM_INDEX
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
                PKMN_LICKILICKY_ANIM_INDEX
            },
        },
        // Name: Koffing
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 35 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_WEEZING_ANIM_INDEX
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
                PKMN_RHYDON_ANIM_INDEX
            },
        },
        // Name: Rhydon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_RHYPERIOR_ANIM_INDEX
            },
        },
        // Name: Chansey
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_BLISSEY_ANIM_INDEX
            },
        },
        // Name: Tangela
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_TANGROWTH_ANIM_INDEX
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
                PKMN_SEADRA_ANIM_INDEX
            },
        },
        // Name: Seadra
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_KINGDRA_ANIM_INDEX
            },
        },
        // Name: Goldeen
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 33 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_SEAKING_ANIM_INDEX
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
                PKMN_STARMIE_ANIM_INDEX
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
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_SCIZOR_ANIM_INDEX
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
                PKMN_ELECTIVIRE_ANIM_INDEX
            },
        },
        // Name: Magmar
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_MAGMORTAR_ANIM_INDEX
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
                PKMN_GYARADOS_ANIM_INDEX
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
            .num_animation_indices = 7,
            .animation_indices = {
                PKMN_VAPOREON_ANIM_INDEX ,PKMN_JOLTEON_ANIM_INDEX ,PKMN_FLAREON_ANIM_INDEX ,PKMN_ESPEON_ANIM_INDEX ,PKMN_UMBREON_ANIM_INDEX ,PKMN_LEAFEON_ANIM_INDEX ,PKMN_GLACEON_ANIM_INDEX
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
                PKMN_PORYGON2_ANIM_INDEX
            },
        },
        // Name: Omanyte
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 40 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_OMASTAR_ANIM_INDEX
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
                PKMN_KABUTOPS_ANIM_INDEX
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
                PKMN_DRAGONAIR_ANIM_INDEX
            },
        },
        // Name: Dragonair
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 55 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_DRAGONITE_ANIM_INDEX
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
                PKMN_BAYLEEF_ANIM_INDEX
            },
        },
        // Name: Bayleef
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_MEGANIUM_ANIM_INDEX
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
                PKMN_QUILAVA_ANIM_INDEX
            },
        },
        // Name: Quilava
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_TYPHLOSION_ANIM_INDEX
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
                PKMN_CROCONAW_ANIM_INDEX
            },
        },
        // Name: Croconaw
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_FERALIGATR_ANIM_INDEX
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
                PKMN_FURRET_ANIM_INDEX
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
                PKMN_NOCTOWL_ANIM_INDEX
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
                PKMN_LEDIAN_ANIM_INDEX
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
                PKMN_ARIADOS_ANIM_INDEX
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
                PKMN_LANTURN_ANIM_INDEX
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
                PKMN_PIKACHU_ANIM_INDEX
            },
        },
        // Name: Cleffa
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_CLEFAIRY_ANIM_INDEX
            },
        },
        // Name: Igglybuff
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_JIGGLYPUFF_ANIM_INDEX
            },
        },
        // Name: Togepi
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_TOGETIC_ANIM_INDEX
            },
        },
        // Name: Togetic
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_TOGEKISS_ANIM_INDEX
            },
        },
        // Name: Natu
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 25 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_XATU_ANIM_INDEX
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
                PKMN_FLAAFFY_ANIM_INDEX
            },
        },
        // Name: Flaaffy
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_AMPHAROS_ANIM_INDEX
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
                PKMN_AZUMARILL_ANIM_INDEX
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
                PKMN_SKIPLOOM_ANIM_INDEX
            },
        },
        // Name: Skiploom
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 27 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_JUMPLUFF_ANIM_INDEX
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
                PKMN_AMBIPOM_ANIM_INDEX
            },
        },
        // Name: Sunkern
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_SUNFLORA_ANIM_INDEX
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
                PKMN_YANMEGA_ANIM_INDEX
            },
        },
        // Name: Wooper
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 20 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_QUAGSIRE_ANIM_INDEX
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
                PKMN_HONCHKROW_ANIM_INDEX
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
                PKMN_MISMAGIUS_ANIM_INDEX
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
                PKMN_FORRETRESS_ANIM_INDEX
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
                PKMN_GLISCOR_ANIM_INDEX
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
                PKMN_GRANBULL_ANIM_INDEX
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
            .num_animation_indices = 0,
            .animation_indices = {
                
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
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_WEAVILE_ANIM_INDEX
            },
        },
        // Name: Teddiursa
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_URSARING_ANIM_INDEX
            },
        },
        // Name: Ursaring
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Slugma
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 38 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_MAGCARGO_ANIM_INDEX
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
                PKMN_PILOSWINE_ANIM_INDEX
            },
        },
        // Name: Piloswine
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_MAMOSWINE_ANIM_INDEX
            },
        },
        // Name: Corsola
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 38 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Remoraid
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 25 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_OCTILLERY_ANIM_INDEX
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
                PKMN_HOUNDOOM_ANIM_INDEX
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
                PKMN_DONPHAN_ANIM_INDEX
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
                PKMN_PORYGON_Z_ANIM_INDEX
            },
        },
        // Name: Stantler
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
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
                PKMN_HITMONLEE_ANIM_INDEX ,PKMN_HITMONCHAN_ANIM_INDEX ,PKMN_HITMONTOP_ANIM_INDEX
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
                PKMN_JYNX_ANIM_INDEX
            },
        },
        // Name: Elekid
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_ELECTABUZZ_ANIM_INDEX
            },
        },
        // Name: Magby
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_MAGMAR_ANIM_INDEX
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
                PKMN_PUPITAR_ANIM_INDEX
            },
        },
        // Name: Pupitar
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 55 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_TYRANITAR_ANIM_INDEX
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
                PKMN_GROVYLE_ANIM_INDEX
            },
        },
        // Name: Grovyle
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_SCEPTILE_ANIM_INDEX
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
                PKMN_COMBUSKEN_ANIM_INDEX
            },
        },
        // Name: Combusken
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_BLAZIKEN_ANIM_INDEX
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
                PKMN_MARSHTOMP_ANIM_INDEX
            },
        },
        // Name: Marshtomp
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_SWAMPERT_ANIM_INDEX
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
                PKMN_MIGHTYENA_ANIM_INDEX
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
                PKMN_LINOONE_ANIM_INDEX
            },
        },
        // Name: Linoone
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 35 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Wurmple
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 7 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 2,
            .animation_indices = {
                PKMN_SILCOON_ANIM_INDEX ,PKMN_CASCOON_ANIM_INDEX
            },
        },
        // Name: Silcoon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 10 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_BEAUTIFLY_ANIM_INDEX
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
                PKMN_DUSTOX_ANIM_INDEX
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
                PKMN_LOMBRE_ANIM_INDEX
            },
        },
        // Name: Lombre
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_LUDICOLO_ANIM_INDEX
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
                PKMN_NUZLEAF_ANIM_INDEX
            },
        },
        // Name: Nuzleaf
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_SHIFTRY_ANIM_INDEX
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
                PKMN_SWELLOW_ANIM_INDEX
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
                PKMN_PELIPPER_ANIM_INDEX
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
                PKMN_KIRLIA_ANIM_INDEX
            },
        },
        // Name: Kirlia
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 2,
            .animation_indices = {
                PKMN_GARDEVOIR_ANIM_INDEX ,PKMN_GALLADE_ANIM_INDEX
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
                PKMN_MASQUERAIN_ANIM_INDEX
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
                PKMN_BRELOOM_ANIM_INDEX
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
                PKMN_VIGOROTH_ANIM_INDEX
            },
        },
        // Name: Vigoroth
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_SLAKING_ANIM_INDEX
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
                PKMN_NINJASK_ANIM_INDEX ,PKMN_SHEDINJA_ANIM_INDEX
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
                PKMN_LOUDRED_ANIM_INDEX
            },
        },
        // Name: Loudred
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 40 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_EXPLOUD_ANIM_INDEX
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
                PKMN_HARIYAMA_ANIM_INDEX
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
                PKMN_MARILL_ANIM_INDEX
            },
        },
        // Name: Nosepass
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_PROBOPASS_ANIM_INDEX
            },
        },
        // Name: Skitty
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_DELCATTY_ANIM_INDEX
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
                PKMN_LAIRON_ANIM_INDEX
            },
        },
        // Name: Lairon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 42 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_AGGRON_ANIM_INDEX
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
                PKMN_MEDICHAM_ANIM_INDEX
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
                PKMN_MANECTRIC_ANIM_INDEX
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
                PKMN_ROSERADE_ANIM_INDEX
            },
        },
        // Name: Gulpin
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 26 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_SWALOT_ANIM_INDEX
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
                PKMN_SHARPEDO_ANIM_INDEX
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
                PKMN_WAILORD_ANIM_INDEX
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
                PKMN_CAMERUPT_ANIM_INDEX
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
                PKMN_GRUMPIG_ANIM_INDEX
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
                PKMN_VIBRAVA_ANIM_INDEX
            },
        },
        // Name: Vibrava
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 45 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_FLYGON_ANIM_INDEX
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
                PKMN_CACTURNE_ANIM_INDEX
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
                PKMN_ALTARIA_ANIM_INDEX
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
                PKMN_WHISCASH_ANIM_INDEX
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
                PKMN_CRAWDAUNT_ANIM_INDEX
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
                PKMN_CLAYDOL_ANIM_INDEX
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
                PKMN_CRADILY_ANIM_INDEX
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
                PKMN_ARMALDO_ANIM_INDEX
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
                PKMN_MILOTIC_ANIM_INDEX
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
                PKMN_BANETTE_ANIM_INDEX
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
                PKMN_DUSCLOPS_ANIM_INDEX
            },
        },
        // Name: Dusclops
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_DUSKNOIR_ANIM_INDEX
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
                PKMN_WOBBUFFET_ANIM_INDEX
            },
        },
        // Name: Snorunt
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 2,
            .animation_indices = {
                PKMN_GLALIE_ANIM_INDEX ,PKMN_FROSLASS_ANIM_INDEX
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
                PKMN_SEALEO_ANIM_INDEX
            },
        },
        // Name: Sealeo
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 44 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_WALREIN_ANIM_INDEX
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
                PKMN_HUNTAIL_ANIM_INDEX ,PKMN_GOREBYSS_ANIM_INDEX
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
                PKMN_SHELGON_ANIM_INDEX
            },
        },
        // Name: Shelgon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 50 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_SALAMENCE_ANIM_INDEX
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
                PKMN_METANG_ANIM_INDEX
            },
        },
        // Name: Metang
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 45 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_METAGROSS_ANIM_INDEX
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
                PKMN_GROTLE_ANIM_INDEX
            },
        },
        // Name: Grotle
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_TORTERRA_ANIM_INDEX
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
                PKMN_MONFERNO_ANIM_INDEX
            },
        },
        // Name: Monferno
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_INFERNAPE_ANIM_INDEX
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
                PKMN_PRINPLUP_ANIM_INDEX
            },
        },
        // Name: Prinplup
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_EMPOLEON_ANIM_INDEX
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
                PKMN_STARAVIA_ANIM_INDEX
            },
        },
        // Name: Staravia
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 34 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_STARAPTOR_ANIM_INDEX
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
                PKMN_BIBAREL_ANIM_INDEX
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
                PKMN_KRICKETUNE_ANIM_INDEX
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
                PKMN_LUXIO_ANIM_INDEX
            },
        },
        // Name: Luxio
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_LUXRAY_ANIM_INDEX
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
                PKMN_ROSELIA_ANIM_INDEX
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
                PKMN_RAMPARDOS_ANIM_INDEX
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
                PKMN_BASTIODON_ANIM_INDEX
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
                PKMN_WORMADAM_ANIM_INDEX ,PKMN_MOTHIM_ANIM_INDEX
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
                PKMN_VESPIQUEN_ANIM_INDEX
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
                PKMN_FLOATZEL_ANIM_INDEX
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
                PKMN_CHERRIM_ANIM_INDEX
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
                PKMN_GASTRODON_ANIM_INDEX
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
                PKMN_DRIFBLIM_ANIM_INDEX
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
                PKMN_LOPUNNY_ANIM_INDEX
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
                PKMN_PURUGLY_ANIM_INDEX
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
                PKMN_CHIMECHO_ANIM_INDEX
            },
        },
        // Name: Stunky
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 34 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_SKUNTANK_ANIM_INDEX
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
                PKMN_BRONZONG_ANIM_INDEX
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
                PKMN_SUDOWOODO_ANIM_INDEX
            },
        },
        // Name: Mime-jr
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_MR_MIME_ANIM_INDEX
            },
        },
        // Name: Happiny
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_CHANSEY_ANIM_INDEX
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
                PKMN_GABITE_ANIM_INDEX
            },
        },
        // Name: Gabite
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 48 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_GARCHOMP_ANIM_INDEX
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
                PKMN_SNORLAX_ANIM_INDEX
            },
        },
        // Name: Riolu
        {
            // Stage: Baby
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::Baby,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_LUCARIO_ANIM_INDEX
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
                PKMN_HIPPOWDON_ANIM_INDEX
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
                PKMN_DRAPION_ANIM_INDEX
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
                PKMN_TOXICROAK_ANIM_INDEX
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
                PKMN_LUMINEON_ANIM_INDEX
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
                PKMN_MANTINE_ANIM_INDEX
            },
        },
        // Name: Snover
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 40 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_ABOMASNOW_ANIM_INDEX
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
                PKMN_MANAPHY_ANIM_INDEX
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
                PKMN_SERVINE_ANIM_INDEX
            },
        },
        // Name: Servine
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_SERPERIOR_ANIM_INDEX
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
                PKMN_PIGNITE_ANIM_INDEX
            },
        },
        // Name: Pignite
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_EMBOAR_ANIM_INDEX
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
                PKMN_DEWOTT_ANIM_INDEX
            },
        },
        // Name: Dewott
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_SAMUROTT_ANIM_INDEX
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
                PKMN_WATCHOG_ANIM_INDEX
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
                PKMN_HERDIER_ANIM_INDEX
            },
        },
        // Name: Herdier
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_STOUTLAND_ANIM_INDEX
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
                PKMN_LIEPARD_ANIM_INDEX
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
                PKMN_SIMISAGE_ANIM_INDEX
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
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_SIMISEAR_ANIM_INDEX
            },
        },
        // Name: Simisear
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Panpour
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_SIMIPOUR_ANIM_INDEX
            },
        },
        // Name: Simipour
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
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
                PKMN_MUSHARNA_ANIM_INDEX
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
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_TRANQUILL_ANIM_INDEX
            },
        },
        // Name: Tranquill
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_UNFEZANT_ANIM_INDEX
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
        // Name: Blitzle
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 27 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_ZEBSTRIKA_ANIM_INDEX
            },
        },
        // Name: Zebstrika
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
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
                PKMN_BOLDORE_ANIM_INDEX
            },
        },
        // Name: Boldore
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_GIGALITH_ANIM_INDEX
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
                PKMN_SWOOBAT_ANIM_INDEX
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
                PKMN_EXCADRILL_ANIM_INDEX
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
                PKMN_GURDURR_ANIM_INDEX
            },
        },
        // Name: Gurdurr
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_CONKELDURR_ANIM_INDEX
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
                PKMN_PALPITOAD_ANIM_INDEX
            },
        },
        // Name: Palpitoad
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 36 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_SEISMITOAD_ANIM_INDEX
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
        // Name: Throh
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sawk
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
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
                PKMN_SWADLOON_ANIM_INDEX
            },
        },
        // Name: Swadloon
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 24 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_LEAVANNY_ANIM_INDEX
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
                PKMN_WHIRLIPEDE_ANIM_INDEX
            },
        },
        // Name: Whirlipede
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 30 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_SCOLIPEDE_ANIM_INDEX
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
                PKMN_WHIMSICOTT_ANIM_INDEX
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
                PKMN_LILLIGANT_ANIM_INDEX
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
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Sandile
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 29 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_KROKOROK_ANIM_INDEX
            },
        },
        // Name: Krokorok
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 40 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_KROOKODILE_ANIM_INDEX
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
                PKMN_DARMANITAN_ANIM_INDEX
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
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_CRUSTLE_ANIM_INDEX
            },
        },
        // Name: Crustle
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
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
                PKMN_SCRAFTY_ANIM_INDEX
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
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_COFAGRIGUS_ANIM_INDEX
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
        // Name: Tirtouga
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 37 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_CARRACOSTA_ANIM_INDEX
            },
        },
        // Name: Carracosta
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
                PKMN_ARCHEOPS_ANIM_INDEX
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
                PKMN_GARBODOR_ANIM_INDEX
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
                PKMN_ZOROARK_ANIM_INDEX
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
                PKMN_CINCCINO_ANIM_INDEX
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
                PKMN_GOTHORITA_ANIM_INDEX
            },
        },
        // Name: Gothorita
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 41 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_GOTHITELLE_ANIM_INDEX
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
                PKMN_DUOSION_ANIM_INDEX
            },
        },
        // Name: Duosion
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 41 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_REUNICLUS_ANIM_INDEX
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
        // Name: Ducklett
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 35 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_SWANNA_ANIM_INDEX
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
                PKMN_VANILLISH_ANIM_INDEX
            },
        },
        // Name: Vanillish
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 47 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_VANILLUXE_ANIM_INDEX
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
                PKMN_SAWSBUCK_ANIM_INDEX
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
                PKMN_ESCAVALIER_ANIM_INDEX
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
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_AMOONGUSS_ANIM_INDEX
            },
        },
        // Name: Amoonguss
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 0,
            .animation_indices = {
                
            },
        },
        // Name: Frillish
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 40 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_JELLICENT_ANIM_INDEX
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
                PKMN_GALVANTULA_ANIM_INDEX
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
                PKMN_FERROTHORN_ANIM_INDEX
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
        // Name: Klink
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 38 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_KLANG_ANIM_INDEX
            },
        },
        // Name: Klang
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 49 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_KLINKLANG_ANIM_INDEX
            },
        },
        // Name: Klinklang
        {
            // Stage: StageIII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageIII,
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
                PKMN_EELEKTRIK_ANIM_INDEX
            },
        },
        // Name: Eelektrik
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_EELEKTROSS_ANIM_INDEX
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
                PKMN_BEHEEYEM_ANIM_INDEX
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
                PKMN_LAMPENT_ANIM_INDEX
            },
        },
        // Name: Lampent
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 32 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_CHANDELURE_ANIM_INDEX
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
                PKMN_FRAXURE_ANIM_INDEX
            },
        },
        // Name: Fraxure
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 48 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_HAXORUS_ANIM_INDEX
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
                PKMN_BEARTIC_ANIM_INDEX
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
        // Name: Shelmet
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 28 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_ACCELGOR_ANIM_INDEX
            },
        },
        // Name: Accelgor
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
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
                PKMN_MIENSHAO_ANIM_INDEX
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
                PKMN_GOLURK_ANIM_INDEX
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
                PKMN_BISHARP_ANIM_INDEX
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
        // Name: Bouffalant
        {
            // Stage: StageI
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = -1 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageI,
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
                PKMN_BRAVIARY_ANIM_INDEX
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
                PKMN_MANDIBUZZ_ANIM_INDEX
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
                PKMN_ZWEILOUS_ANIM_INDEX
            },
        },
        // Name: Zweilous
        {
            // Stage: StageII
            .conditions = { .next_evolution_time_sec = -1, .min_lvl = 64 },
            .stage = animation::animation_pkmn_evolution_stage_t::StageII,
            .num_animation_indices = 1,
            .animation_indices = {
                PKMN_HYDREIGON_ANIM_INDEX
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
                PKMN_VOLCARONA_ANIM_INDEX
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

    };
    static_assert(PKMN_ANIM_COUNT < UINT16_MAX, "anim index does not fit in compact uint16_t");
    animation::animation_evolution_data_t get_pkmn_evolution_data(size_t index) {
        using namespace assets;
        assert(LEN_ARRAY(pkmn_evol_data_table) == PKMN_ANIM_COUNT);
        assert(index < PKMN_ANIM_COUNT);
        auto result = expand_evolution_data(pkmn_evol_data_table[index]);
        return result;
    }

    static constexpr animation::animation_evolution_stage_indices_type_t pkmn_evol_stage_baby_indices[] ASSETS_PKMN_EVOL_DATA_SECTION = {
        PKMN_PICHU_ANIM_INDEX,
        PKMN_CLEFFA_ANIM_INDEX,
        PKMN_IGGLYBUFF_ANIM_INDEX,
        PKMN_TOGEPI_ANIM_INDEX,
        PKMN_TYROGUE_ANIM_INDEX,
        PKMN_SMOOCHUM_ANIM_INDEX,
        PKMN_ELEKID_ANIM_INDEX,
        PKMN_MAGBY_ANIM_INDEX,
        PKMN_AZURILL_ANIM_INDEX,
        PKMN_WYNAUT_ANIM_INDEX,
        PKMN_BUDEW_ANIM_INDEX,
        PKMN_CHINGLING_ANIM_INDEX,
        PKMN_BONSLY_ANIM_INDEX,
        PKMN_MIME_JR_ANIM_INDEX,
        PKMN_HAPPINY_ANIM_INDEX,
        PKMN_MUNCHLAX_ANIM_INDEX,
        PKMN_RIOLU_ANIM_INDEX,
        PKMN_MANTYKE_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t pkmn_evol_stage_stagei_indices[] ASSETS_PKMN_EVOL_DATA_SECTION = {
        PKMN_BULBASAUR_ANIM_INDEX,
        PKMN_CHARMANDER_ANIM_INDEX,
        PKMN_SQUIRTLE_ANIM_INDEX,
        PKMN_CATERPIE_ANIM_INDEX,
        PKMN_WEEDLE_ANIM_INDEX,
        PKMN_PIDGEY_ANIM_INDEX,
        PKMN_RATTATA_ANIM_INDEX,
        PKMN_SPEAROW_ANIM_INDEX,
        PKMN_EKANS_ANIM_INDEX,
        PKMN_PIKACHU_ANIM_INDEX,
        PKMN_SANDSHREW_ANIM_INDEX,
        PKMN_NIDORAN_F_ANIM_INDEX,
        PKMN_NIDORAN_M_ANIM_INDEX,
        PKMN_CLEFAIRY_ANIM_INDEX,
        PKMN_VULPIX_ANIM_INDEX,
        PKMN_JIGGLYPUFF_ANIM_INDEX,
        PKMN_ZUBAT_ANIM_INDEX,
        PKMN_ODDISH_ANIM_INDEX,
        PKMN_PARAS_ANIM_INDEX,
        PKMN_VENONAT_ANIM_INDEX,
        PKMN_DIGLETT_ANIM_INDEX,
        PKMN_MEOWTH_ANIM_INDEX,
        PKMN_PSYDUCK_ANIM_INDEX,
        PKMN_MANKEY_ANIM_INDEX,
        PKMN_GROWLITHE_ANIM_INDEX,
        PKMN_POLIWAG_ANIM_INDEX,
        PKMN_ABRA_ANIM_INDEX,
        PKMN_MACHOP_ANIM_INDEX,
        PKMN_BELLSPROUT_ANIM_INDEX,
        PKMN_TENTACOOL_ANIM_INDEX,
        PKMN_GEODUDE_ANIM_INDEX,
        PKMN_PONYTA_ANIM_INDEX,
        PKMN_SLOWPOKE_ANIM_INDEX,
        PKMN_MAGNEMITE_ANIM_INDEX,
        PKMN_FARFETCHD_ANIM_INDEX,
        PKMN_DODUO_ANIM_INDEX,
        PKMN_SEEL_ANIM_INDEX,
        PKMN_GRIMER_ANIM_INDEX,
        PKMN_SHELLDER_ANIM_INDEX,
        PKMN_GASTLY_ANIM_INDEX,
        PKMN_ONIX_ANIM_INDEX,
        PKMN_DROWZEE_ANIM_INDEX,
        PKMN_KRABBY_ANIM_INDEX,
        PKMN_VOLTORB_ANIM_INDEX,
        PKMN_EXEGGCUTE_ANIM_INDEX,
        PKMN_CUBONE_ANIM_INDEX,
        PKMN_HITMONLEE_ANIM_INDEX,
        PKMN_HITMONCHAN_ANIM_INDEX,
        PKMN_LICKITUNG_ANIM_INDEX,
        PKMN_KOFFING_ANIM_INDEX,
        PKMN_RHYHORN_ANIM_INDEX,
        PKMN_CHANSEY_ANIM_INDEX,
        PKMN_TANGELA_ANIM_INDEX,
        PKMN_KANGASKHAN_ANIM_INDEX,
        PKMN_HORSEA_ANIM_INDEX,
        PKMN_GOLDEEN_ANIM_INDEX,
        PKMN_STARYU_ANIM_INDEX,
        PKMN_MR_MIME_ANIM_INDEX,
        PKMN_SCYTHER_ANIM_INDEX,
        PKMN_JYNX_ANIM_INDEX,
        PKMN_ELECTABUZZ_ANIM_INDEX,
        PKMN_MAGMAR_ANIM_INDEX,
        PKMN_PINSIR_ANIM_INDEX,
        PKMN_TAUROS_ANIM_INDEX,
        PKMN_MAGIKARP_ANIM_INDEX,
        PKMN_LAPRAS_ANIM_INDEX,
        PKMN_DITTO_ANIM_INDEX,
        PKMN_EEVEE_ANIM_INDEX,
        PKMN_PORYGON_ANIM_INDEX,
        PKMN_OMANYTE_ANIM_INDEX,
        PKMN_KABUTO_ANIM_INDEX,
        PKMN_AERODACTYL_ANIM_INDEX,
        PKMN_SNORLAX_ANIM_INDEX,
        PKMN_ARTICUNO_ANIM_INDEX,
        PKMN_ZAPDOS_ANIM_INDEX,
        PKMN_MOLTRES_ANIM_INDEX,
        PKMN_DRATINI_ANIM_INDEX,
        PKMN_MEWTWO_ANIM_INDEX,
        PKMN_MEW_ANIM_INDEX,
        PKMN_CHIKORITA_ANIM_INDEX,
        PKMN_CYNDAQUIL_ANIM_INDEX,
        PKMN_TOTODILE_ANIM_INDEX,
        PKMN_SENTRET_ANIM_INDEX,
        PKMN_HOOTHOOT_ANIM_INDEX,
        PKMN_LEDYBA_ANIM_INDEX,
        PKMN_SPINARAK_ANIM_INDEX,
        PKMN_CHINCHOU_ANIM_INDEX,
        PKMN_TOGETIC_ANIM_INDEX,
        PKMN_NATU_ANIM_INDEX,
        PKMN_MAREEP_ANIM_INDEX,
        PKMN_MARILL_ANIM_INDEX,
        PKMN_SUDOWOODO_ANIM_INDEX,
        PKMN_HOPPIP_ANIM_INDEX,
        PKMN_AIPOM_ANIM_INDEX,
        PKMN_SUNKERN_ANIM_INDEX,
        PKMN_YANMA_ANIM_INDEX,
        PKMN_WOOPER_ANIM_INDEX,
        PKMN_MURKROW_ANIM_INDEX,
        PKMN_MISDREAVUS_ANIM_INDEX,
        PKMN_UNOWN_ANIM_INDEX,
        PKMN_WOBBUFFET_ANIM_INDEX,
        PKMN_GIRAFARIG_ANIM_INDEX,
        PKMN_PINECO_ANIM_INDEX,
        PKMN_DUNSPARCE_ANIM_INDEX,
        PKMN_GLIGAR_ANIM_INDEX,
        PKMN_SNUBBULL_ANIM_INDEX,
        PKMN_QWILFISH_ANIM_INDEX,
        PKMN_SHUCKLE_ANIM_INDEX,
        PKMN_HERACROSS_ANIM_INDEX,
        PKMN_SNEASEL_ANIM_INDEX,
        PKMN_TEDDIURSA_ANIM_INDEX,
        PKMN_SLUGMA_ANIM_INDEX,
        PKMN_SWINUB_ANIM_INDEX,
        PKMN_CORSOLA_ANIM_INDEX,
        PKMN_REMORAID_ANIM_INDEX,
        PKMN_DELIBIRD_ANIM_INDEX,
        PKMN_MANTINE_ANIM_INDEX,
        PKMN_SKARMORY_ANIM_INDEX,
        PKMN_HOUNDOUR_ANIM_INDEX,
        PKMN_PHANPY_ANIM_INDEX,
        PKMN_STANTLER_ANIM_INDEX,
        PKMN_SMEARGLE_ANIM_INDEX,
        PKMN_HITMONTOP_ANIM_INDEX,
        PKMN_MILTANK_ANIM_INDEX,
        PKMN_RAIKOU_ANIM_INDEX,
        PKMN_ENTEI_ANIM_INDEX,
        PKMN_SUICUNE_ANIM_INDEX,
        PKMN_LARVITAR_ANIM_INDEX,
        PKMN_LUGIA_ANIM_INDEX,
        PKMN_HO_OH_ANIM_INDEX,
        PKMN_CELEBI_ANIM_INDEX,
        PKMN_TREECKO_ANIM_INDEX,
        PKMN_TORCHIC_ANIM_INDEX,
        PKMN_MUDKIP_ANIM_INDEX,
        PKMN_POOCHYENA_ANIM_INDEX,
        PKMN_ZIGZAGOON_ANIM_INDEX,
        PKMN_WURMPLE_ANIM_INDEX,
        PKMN_LOTAD_ANIM_INDEX,
        PKMN_SEEDOT_ANIM_INDEX,
        PKMN_TAILLOW_ANIM_INDEX,
        PKMN_WINGULL_ANIM_INDEX,
        PKMN_RALTS_ANIM_INDEX,
        PKMN_SURSKIT_ANIM_INDEX,
        PKMN_SHROOMISH_ANIM_INDEX,
        PKMN_SLAKOTH_ANIM_INDEX,
        PKMN_NINCADA_ANIM_INDEX,
        PKMN_WHISMUR_ANIM_INDEX,
        PKMN_MAKUHITA_ANIM_INDEX,
        PKMN_NOSEPASS_ANIM_INDEX,
        PKMN_SKITTY_ANIM_INDEX,
        PKMN_SABLEYE_ANIM_INDEX,
        PKMN_MAWILE_ANIM_INDEX,
        PKMN_ARON_ANIM_INDEX,
        PKMN_MEDITITE_ANIM_INDEX,
        PKMN_ELECTRIKE_ANIM_INDEX,
        PKMN_PLUSLE_ANIM_INDEX,
        PKMN_MINUN_ANIM_INDEX,
        PKMN_VOLBEAT_ANIM_INDEX,
        PKMN_ILLUMISE_ANIM_INDEX,
        PKMN_ROSELIA_ANIM_INDEX,
        PKMN_GULPIN_ANIM_INDEX,
        PKMN_CARVANHA_ANIM_INDEX,
        PKMN_WAILMER_ANIM_INDEX,
        PKMN_NUMEL_ANIM_INDEX,
        PKMN_TORKOAL_ANIM_INDEX,
        PKMN_SPOINK_ANIM_INDEX,
        PKMN_SPINDA_ANIM_INDEX,
        PKMN_TRAPINCH_ANIM_INDEX,
        PKMN_CACNEA_ANIM_INDEX,
        PKMN_SWABLU_ANIM_INDEX,
        PKMN_ZANGOOSE_ANIM_INDEX,
        PKMN_SEVIPER_ANIM_INDEX,
        PKMN_LUNATONE_ANIM_INDEX,
        PKMN_SOLROCK_ANIM_INDEX,
        PKMN_BARBOACH_ANIM_INDEX,
        PKMN_CORPHISH_ANIM_INDEX,
        PKMN_BALTOY_ANIM_INDEX,
        PKMN_LILEEP_ANIM_INDEX,
        PKMN_ANORITH_ANIM_INDEX,
        PKMN_FEEBAS_ANIM_INDEX,
        PKMN_CASTFORM_ANIM_INDEX,
        PKMN_KECLEON_ANIM_INDEX,
        PKMN_SHUPPET_ANIM_INDEX,
        PKMN_DUSKULL_ANIM_INDEX,
        PKMN_TROPIUS_ANIM_INDEX,
        PKMN_CHIMECHO_ANIM_INDEX,
        PKMN_ABSOL_ANIM_INDEX,
        PKMN_SNORUNT_ANIM_INDEX,
        PKMN_SPHEAL_ANIM_INDEX,
        PKMN_CLAMPERL_ANIM_INDEX,
        PKMN_RELICANTH_ANIM_INDEX,
        PKMN_LUVDISC_ANIM_INDEX,
        PKMN_BAGON_ANIM_INDEX,
        PKMN_BELDUM_ANIM_INDEX,
        PKMN_REGIROCK_ANIM_INDEX,
        PKMN_REGICE_ANIM_INDEX,
        PKMN_REGISTEEL_ANIM_INDEX,
        PKMN_LATIAS_ANIM_INDEX,
        PKMN_LATIOS_ANIM_INDEX,
        PKMN_KYOGRE_ANIM_INDEX,
        PKMN_GROUDON_ANIM_INDEX,
        PKMN_RAYQUAZA_ANIM_INDEX,
        PKMN_JIRACHI_ANIM_INDEX,
        PKMN_DEOXYS_ANIM_INDEX,
        PKMN_TURTWIG_ANIM_INDEX,
        PKMN_CHIMCHAR_ANIM_INDEX,
        PKMN_PIPLUP_ANIM_INDEX,
        PKMN_STARLY_ANIM_INDEX,
        PKMN_BIDOOF_ANIM_INDEX,
        PKMN_KRICKETOT_ANIM_INDEX,
        PKMN_SHINX_ANIM_INDEX,
        PKMN_CRANIDOS_ANIM_INDEX,
        PKMN_SHIELDON_ANIM_INDEX,
        PKMN_BURMY_ANIM_INDEX,
        PKMN_COMBEE_ANIM_INDEX,
        PKMN_PACHIRISU_ANIM_INDEX,
        PKMN_BUIZEL_ANIM_INDEX,
        PKMN_CHERUBI_ANIM_INDEX,
        PKMN_SHELLOS_ANIM_INDEX,
        PKMN_DRIFLOON_ANIM_INDEX,
        PKMN_BUNEARY_ANIM_INDEX,
        PKMN_GLAMEOW_ANIM_INDEX,
        PKMN_STUNKY_ANIM_INDEX,
        PKMN_BRONZOR_ANIM_INDEX,
        PKMN_CHATOT_ANIM_INDEX,
        PKMN_SPIRITOMB_ANIM_INDEX,
        PKMN_GIBLE_ANIM_INDEX,
        PKMN_LUCARIO_ANIM_INDEX,
        PKMN_HIPPOPOTAS_ANIM_INDEX,
        PKMN_SKORUPI_ANIM_INDEX,
        PKMN_CROAGUNK_ANIM_INDEX,
        PKMN_CARNIVINE_ANIM_INDEX,
        PKMN_FINNEON_ANIM_INDEX,
        PKMN_SNOVER_ANIM_INDEX,
        PKMN_ROTOM_ANIM_INDEX,
        PKMN_UXIE_ANIM_INDEX,
        PKMN_MESPRIT_ANIM_INDEX,
        PKMN_AZELF_ANIM_INDEX,
        PKMN_DIALGA_ANIM_INDEX,
        PKMN_PALKIA_ANIM_INDEX,
        PKMN_HEATRAN_ANIM_INDEX,
        PKMN_REGIGIGAS_ANIM_INDEX,
        PKMN_GIRATINA_ANIM_INDEX,
        PKMN_CRESSELIA_ANIM_INDEX,
        PKMN_PHIONE_ANIM_INDEX,
        PKMN_DARKRAI_ANIM_INDEX,
        PKMN_SHAYMIN_ANIM_INDEX,
        PKMN_ARCEUS_ANIM_INDEX,
        PKMN_VICTINI_ANIM_INDEX,
        PKMN_SNIVY_ANIM_INDEX,
        PKMN_TEPIG_ANIM_INDEX,
        PKMN_OSHAWOTT_ANIM_INDEX,
        PKMN_PATRAT_ANIM_INDEX,
        PKMN_LILLIPUP_ANIM_INDEX,
        PKMN_PURRLOIN_ANIM_INDEX,
        PKMN_PANSAGE_ANIM_INDEX,
        PKMN_PANSEAR_ANIM_INDEX,
        PKMN_PANPOUR_ANIM_INDEX,
        PKMN_MUNNA_ANIM_INDEX,
        PKMN_PIDOVE_ANIM_INDEX,
        PKMN_BLITZLE_ANIM_INDEX,
        PKMN_ROGGENROLA_ANIM_INDEX,
        PKMN_WOOBAT_ANIM_INDEX,
        PKMN_DRILBUR_ANIM_INDEX,
        PKMN_AUDINO_ANIM_INDEX,
        PKMN_TIMBURR_ANIM_INDEX,
        PKMN_TYMPOLE_ANIM_INDEX,
        PKMN_THROH_ANIM_INDEX,
        PKMN_SAWK_ANIM_INDEX,
        PKMN_SEWADDLE_ANIM_INDEX,
        PKMN_VENIPEDE_ANIM_INDEX,
        PKMN_COTTONEE_ANIM_INDEX,
        PKMN_PETILIL_ANIM_INDEX,
        PKMN_BASCULIN_ANIM_INDEX,
        PKMN_SANDILE_ANIM_INDEX,
        PKMN_DARUMAKA_ANIM_INDEX,
        PKMN_MARACTUS_ANIM_INDEX,
        PKMN_DWEBBLE_ANIM_INDEX,
        PKMN_SCRAGGY_ANIM_INDEX,
        PKMN_SIGILYPH_ANIM_INDEX,
        PKMN_YAMASK_ANIM_INDEX,
        PKMN_TIRTOUGA_ANIM_INDEX,
        PKMN_ARCHEN_ANIM_INDEX,
        PKMN_TRUBBISH_ANIM_INDEX,
        PKMN_ZORUA_ANIM_INDEX,
        PKMN_MINCCINO_ANIM_INDEX,
        PKMN_GOTHITA_ANIM_INDEX,
        PKMN_SOLOSIS_ANIM_INDEX,
        PKMN_DUCKLETT_ANIM_INDEX,
        PKMN_VANILLITE_ANIM_INDEX,
        PKMN_DEERLING_ANIM_INDEX,
        PKMN_EMOLGA_ANIM_INDEX,
        PKMN_KARRABLAST_ANIM_INDEX,
        PKMN_FOONGUS_ANIM_INDEX,
        PKMN_FRILLISH_ANIM_INDEX,
        PKMN_ALOMOMOLA_ANIM_INDEX,
        PKMN_JOLTIK_ANIM_INDEX,
        PKMN_FERROSEED_ANIM_INDEX,
        PKMN_KLINK_ANIM_INDEX,
        PKMN_TYNAMO_ANIM_INDEX,
        PKMN_ELGYEM_ANIM_INDEX,
        PKMN_LITWICK_ANIM_INDEX,
        PKMN_AXEW_ANIM_INDEX,
        PKMN_CUBCHOO_ANIM_INDEX,
        PKMN_CRYOGONAL_ANIM_INDEX,
        PKMN_SHELMET_ANIM_INDEX,
        PKMN_STUNFISK_ANIM_INDEX,
        PKMN_MIENFOO_ANIM_INDEX,
        PKMN_DRUDDIGON_ANIM_INDEX,
        PKMN_GOLETT_ANIM_INDEX,
        PKMN_PAWNIARD_ANIM_INDEX,
        PKMN_BOUFFALANT_ANIM_INDEX,
        PKMN_RUFFLET_ANIM_INDEX,
        PKMN_VULLABY_ANIM_INDEX,
        PKMN_HEATMOR_ANIM_INDEX,
        PKMN_DURANT_ANIM_INDEX,
        PKMN_DEINO_ANIM_INDEX,
        PKMN_LARVESTA_ANIM_INDEX,
        PKMN_COBALION_ANIM_INDEX,
        PKMN_TERRAKION_ANIM_INDEX,
        PKMN_VIRIZION_ANIM_INDEX,
        PKMN_TORNADUS_ANIM_INDEX,
        PKMN_THUNDURUS_ANIM_INDEX,
        PKMN_RESHIRAM_ANIM_INDEX,
        PKMN_ZEKROM_ANIM_INDEX,
        PKMN_LANDORUS_ANIM_INDEX,
        PKMN_KYUREM_ANIM_INDEX,
        PKMN_KELDEO_ANIM_INDEX,
        PKMN_MELOETTA_ANIM_INDEX,
        PKMN_GENESECT_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t pkmn_evol_stage_stageii_indices[] ASSETS_PKMN_EVOL_DATA_SECTION = {
        PKMN_IVYSAUR_ANIM_INDEX,
        PKMN_CHARMELEON_ANIM_INDEX,
        PKMN_WARTORTLE_ANIM_INDEX,
        PKMN_METAPOD_ANIM_INDEX,
        PKMN_KAKUNA_ANIM_INDEX,
        PKMN_PIDGEOTTO_ANIM_INDEX,
        PKMN_RATICATE_ANIM_INDEX,
        PKMN_FEAROW_ANIM_INDEX,
        PKMN_ARBOK_ANIM_INDEX,
        PKMN_RAICHU_ANIM_INDEX,
        PKMN_SANDSLASH_ANIM_INDEX,
        PKMN_NIDORINA_ANIM_INDEX,
        PKMN_NIDORINO_ANIM_INDEX,
        PKMN_CLEFABLE_ANIM_INDEX,
        PKMN_NINETALES_ANIM_INDEX,
        PKMN_WIGGLYTUFF_ANIM_INDEX,
        PKMN_GOLBAT_ANIM_INDEX,
        PKMN_GLOOM_ANIM_INDEX,
        PKMN_PARASECT_ANIM_INDEX,
        PKMN_VENOMOTH_ANIM_INDEX,
        PKMN_DUGTRIO_ANIM_INDEX,
        PKMN_PERSIAN_ANIM_INDEX,
        PKMN_GOLDUCK_ANIM_INDEX,
        PKMN_PRIMEAPE_ANIM_INDEX,
        PKMN_ARCANINE_ANIM_INDEX,
        PKMN_POLIWHIRL_ANIM_INDEX,
        PKMN_KADABRA_ANIM_INDEX,
        PKMN_MACHOKE_ANIM_INDEX,
        PKMN_WEEPINBELL_ANIM_INDEX,
        PKMN_TENTACRUEL_ANIM_INDEX,
        PKMN_GRAVELER_ANIM_INDEX,
        PKMN_RAPIDASH_ANIM_INDEX,
        PKMN_SLOWBRO_ANIM_INDEX,
        PKMN_MAGNETON_ANIM_INDEX,
        PKMN_DODRIO_ANIM_INDEX,
        PKMN_DEWGONG_ANIM_INDEX,
        PKMN_MUK_ANIM_INDEX,
        PKMN_CLOYSTER_ANIM_INDEX,
        PKMN_HAUNTER_ANIM_INDEX,
        PKMN_HYPNO_ANIM_INDEX,
        PKMN_KINGLER_ANIM_INDEX,
        PKMN_ELECTRODE_ANIM_INDEX,
        PKMN_EXEGGUTOR_ANIM_INDEX,
        PKMN_MAROWAK_ANIM_INDEX,
        PKMN_WEEZING_ANIM_INDEX,
        PKMN_RHYDON_ANIM_INDEX,
        PKMN_SEADRA_ANIM_INDEX,
        PKMN_SEAKING_ANIM_INDEX,
        PKMN_STARMIE_ANIM_INDEX,
        PKMN_GYARADOS_ANIM_INDEX,
        PKMN_VAPOREON_ANIM_INDEX,
        PKMN_JOLTEON_ANIM_INDEX,
        PKMN_FLAREON_ANIM_INDEX,
        PKMN_OMASTAR_ANIM_INDEX,
        PKMN_KABUTOPS_ANIM_INDEX,
        PKMN_DRAGONAIR_ANIM_INDEX,
        PKMN_BAYLEEF_ANIM_INDEX,
        PKMN_QUILAVA_ANIM_INDEX,
        PKMN_CROCONAW_ANIM_INDEX,
        PKMN_FURRET_ANIM_INDEX,
        PKMN_NOCTOWL_ANIM_INDEX,
        PKMN_LEDIAN_ANIM_INDEX,
        PKMN_ARIADOS_ANIM_INDEX,
        PKMN_LANTURN_ANIM_INDEX,
        PKMN_XATU_ANIM_INDEX,
        PKMN_FLAAFFY_ANIM_INDEX,
        PKMN_AZUMARILL_ANIM_INDEX,
        PKMN_SKIPLOOM_ANIM_INDEX,
        PKMN_SUNFLORA_ANIM_INDEX,
        PKMN_QUAGSIRE_ANIM_INDEX,
        PKMN_ESPEON_ANIM_INDEX,
        PKMN_UMBREON_ANIM_INDEX,
        PKMN_SLOWKING_ANIM_INDEX,
        PKMN_FORRETRESS_ANIM_INDEX,
        PKMN_STEELIX_ANIM_INDEX,
        PKMN_GRANBULL_ANIM_INDEX,
        PKMN_SCIZOR_ANIM_INDEX,
        PKMN_URSARING_ANIM_INDEX,
        PKMN_MAGCARGO_ANIM_INDEX,
        PKMN_PILOSWINE_ANIM_INDEX,
        PKMN_OCTILLERY_ANIM_INDEX,
        PKMN_HOUNDOOM_ANIM_INDEX,
        PKMN_DONPHAN_ANIM_INDEX,
        PKMN_PORYGON2_ANIM_INDEX,
        PKMN_BLISSEY_ANIM_INDEX,
        PKMN_PUPITAR_ANIM_INDEX,
        PKMN_GROVYLE_ANIM_INDEX,
        PKMN_COMBUSKEN_ANIM_INDEX,
        PKMN_MARSHTOMP_ANIM_INDEX,
        PKMN_MIGHTYENA_ANIM_INDEX,
        PKMN_LINOONE_ANIM_INDEX,
        PKMN_SILCOON_ANIM_INDEX,
        PKMN_CASCOON_ANIM_INDEX,
        PKMN_LOMBRE_ANIM_INDEX,
        PKMN_NUZLEAF_ANIM_INDEX,
        PKMN_SWELLOW_ANIM_INDEX,
        PKMN_PELIPPER_ANIM_INDEX,
        PKMN_KIRLIA_ANIM_INDEX,
        PKMN_MASQUERAIN_ANIM_INDEX,
        PKMN_BRELOOM_ANIM_INDEX,
        PKMN_VIGOROTH_ANIM_INDEX,
        PKMN_NINJASK_ANIM_INDEX,
        PKMN_SHEDINJA_ANIM_INDEX,
        PKMN_LOUDRED_ANIM_INDEX,
        PKMN_HARIYAMA_ANIM_INDEX,
        PKMN_DELCATTY_ANIM_INDEX,
        PKMN_LAIRON_ANIM_INDEX,
        PKMN_MEDICHAM_ANIM_INDEX,
        PKMN_MANECTRIC_ANIM_INDEX,
        PKMN_SWALOT_ANIM_INDEX,
        PKMN_SHARPEDO_ANIM_INDEX,
        PKMN_WAILORD_ANIM_INDEX,
        PKMN_CAMERUPT_ANIM_INDEX,
        PKMN_GRUMPIG_ANIM_INDEX,
        PKMN_VIBRAVA_ANIM_INDEX,
        PKMN_CACTURNE_ANIM_INDEX,
        PKMN_ALTARIA_ANIM_INDEX,
        PKMN_WHISCASH_ANIM_INDEX,
        PKMN_CRAWDAUNT_ANIM_INDEX,
        PKMN_CLAYDOL_ANIM_INDEX,
        PKMN_CRADILY_ANIM_INDEX,
        PKMN_ARMALDO_ANIM_INDEX,
        PKMN_MILOTIC_ANIM_INDEX,
        PKMN_BANETTE_ANIM_INDEX,
        PKMN_DUSCLOPS_ANIM_INDEX,
        PKMN_GLALIE_ANIM_INDEX,
        PKMN_SEALEO_ANIM_INDEX,
        PKMN_HUNTAIL_ANIM_INDEX,
        PKMN_GOREBYSS_ANIM_INDEX,
        PKMN_SHELGON_ANIM_INDEX,
        PKMN_METANG_ANIM_INDEX,
        PKMN_GROTLE_ANIM_INDEX,
        PKMN_MONFERNO_ANIM_INDEX,
        PKMN_PRINPLUP_ANIM_INDEX,
        PKMN_STARAVIA_ANIM_INDEX,
        PKMN_BIBAREL_ANIM_INDEX,
        PKMN_KRICKETUNE_ANIM_INDEX,
        PKMN_LUXIO_ANIM_INDEX,
        PKMN_ROSERADE_ANIM_INDEX,
        PKMN_RAMPARDOS_ANIM_INDEX,
        PKMN_BASTIODON_ANIM_INDEX,
        PKMN_WORMADAM_ANIM_INDEX,
        PKMN_MOTHIM_ANIM_INDEX,
        PKMN_VESPIQUEN_ANIM_INDEX,
        PKMN_FLOATZEL_ANIM_INDEX,
        PKMN_CHERRIM_ANIM_INDEX,
        PKMN_GASTRODON_ANIM_INDEX,
        PKMN_AMBIPOM_ANIM_INDEX,
        PKMN_DRIFBLIM_ANIM_INDEX,
        PKMN_LOPUNNY_ANIM_INDEX,
        PKMN_MISMAGIUS_ANIM_INDEX,
        PKMN_HONCHKROW_ANIM_INDEX,
        PKMN_PURUGLY_ANIM_INDEX,
        PKMN_SKUNTANK_ANIM_INDEX,
        PKMN_BRONZONG_ANIM_INDEX,
        PKMN_GABITE_ANIM_INDEX,
        PKMN_HIPPOWDON_ANIM_INDEX,
        PKMN_DRAPION_ANIM_INDEX,
        PKMN_TOXICROAK_ANIM_INDEX,
        PKMN_LUMINEON_ANIM_INDEX,
        PKMN_ABOMASNOW_ANIM_INDEX,
        PKMN_WEAVILE_ANIM_INDEX,
        PKMN_LICKILICKY_ANIM_INDEX,
        PKMN_TANGROWTH_ANIM_INDEX,
        PKMN_ELECTIVIRE_ANIM_INDEX,
        PKMN_MAGMORTAR_ANIM_INDEX,
        PKMN_TOGEKISS_ANIM_INDEX,
        PKMN_YANMEGA_ANIM_INDEX,
        PKMN_LEAFEON_ANIM_INDEX,
        PKMN_GLACEON_ANIM_INDEX,
        PKMN_GLISCOR_ANIM_INDEX,
        PKMN_PROBOPASS_ANIM_INDEX,
        PKMN_FROSLASS_ANIM_INDEX,
        PKMN_MANAPHY_ANIM_INDEX,
        PKMN_SERVINE_ANIM_INDEX,
        PKMN_PIGNITE_ANIM_INDEX,
        PKMN_DEWOTT_ANIM_INDEX,
        PKMN_WATCHOG_ANIM_INDEX,
        PKMN_HERDIER_ANIM_INDEX,
        PKMN_LIEPARD_ANIM_INDEX,
        PKMN_SIMISAGE_ANIM_INDEX,
        PKMN_SIMISEAR_ANIM_INDEX,
        PKMN_SIMIPOUR_ANIM_INDEX,
        PKMN_MUSHARNA_ANIM_INDEX,
        PKMN_TRANQUILL_ANIM_INDEX,
        PKMN_ZEBSTRIKA_ANIM_INDEX,
        PKMN_BOLDORE_ANIM_INDEX,
        PKMN_SWOOBAT_ANIM_INDEX,
        PKMN_EXCADRILL_ANIM_INDEX,
        PKMN_GURDURR_ANIM_INDEX,
        PKMN_PALPITOAD_ANIM_INDEX,
        PKMN_SWADLOON_ANIM_INDEX,
        PKMN_WHIRLIPEDE_ANIM_INDEX,
        PKMN_WHIMSICOTT_ANIM_INDEX,
        PKMN_LILLIGANT_ANIM_INDEX,
        PKMN_KROKOROK_ANIM_INDEX,
        PKMN_DARMANITAN_ANIM_INDEX,
        PKMN_CRUSTLE_ANIM_INDEX,
        PKMN_SCRAFTY_ANIM_INDEX,
        PKMN_COFAGRIGUS_ANIM_INDEX,
        PKMN_CARRACOSTA_ANIM_INDEX,
        PKMN_ARCHEOPS_ANIM_INDEX,
        PKMN_GARBODOR_ANIM_INDEX,
        PKMN_ZOROARK_ANIM_INDEX,
        PKMN_CINCCINO_ANIM_INDEX,
        PKMN_GOTHORITA_ANIM_INDEX,
        PKMN_DUOSION_ANIM_INDEX,
        PKMN_SWANNA_ANIM_INDEX,
        PKMN_VANILLISH_ANIM_INDEX,
        PKMN_SAWSBUCK_ANIM_INDEX,
        PKMN_ESCAVALIER_ANIM_INDEX,
        PKMN_AMOONGUSS_ANIM_INDEX,
        PKMN_JELLICENT_ANIM_INDEX,
        PKMN_GALVANTULA_ANIM_INDEX,
        PKMN_FERROTHORN_ANIM_INDEX,
        PKMN_KLANG_ANIM_INDEX,
        PKMN_EELEKTRIK_ANIM_INDEX,
        PKMN_BEHEEYEM_ANIM_INDEX,
        PKMN_LAMPENT_ANIM_INDEX,
        PKMN_FRAXURE_ANIM_INDEX,
        PKMN_BEARTIC_ANIM_INDEX,
        PKMN_ACCELGOR_ANIM_INDEX,
        PKMN_MIENSHAO_ANIM_INDEX,
        PKMN_GOLURK_ANIM_INDEX,
        PKMN_BISHARP_ANIM_INDEX,
        PKMN_BRAVIARY_ANIM_INDEX,
        PKMN_MANDIBUZZ_ANIM_INDEX,
        PKMN_ZWEILOUS_ANIM_INDEX,
        PKMN_VOLCARONA_ANIM_INDEX
    };
    static constexpr animation::animation_evolution_stage_indices_type_t pkmn_evol_stage_stageiii_indices[] ASSETS_PKMN_EVOL_DATA_SECTION = {
        PKMN_VENUSAUR_ANIM_INDEX,
        PKMN_CHARIZARD_ANIM_INDEX,
        PKMN_BLASTOISE_ANIM_INDEX,
        PKMN_BUTTERFREE_ANIM_INDEX,
        PKMN_BEEDRILL_ANIM_INDEX,
        PKMN_PIDGEOT_ANIM_INDEX,
        PKMN_NIDOQUEEN_ANIM_INDEX,
        PKMN_NIDOKING_ANIM_INDEX,
        PKMN_VILEPLUME_ANIM_INDEX,
        PKMN_POLIWRATH_ANIM_INDEX,
        PKMN_ALAKAZAM_ANIM_INDEX,
        PKMN_MACHAMP_ANIM_INDEX,
        PKMN_VICTREEBEL_ANIM_INDEX,
        PKMN_GOLEM_ANIM_INDEX,
        PKMN_GENGAR_ANIM_INDEX,
        PKMN_DRAGONITE_ANIM_INDEX,
        PKMN_MEGANIUM_ANIM_INDEX,
        PKMN_TYPHLOSION_ANIM_INDEX,
        PKMN_FERALIGATR_ANIM_INDEX,
        PKMN_CROBAT_ANIM_INDEX,
        PKMN_AMPHAROS_ANIM_INDEX,
        PKMN_BELLOSSOM_ANIM_INDEX,
        PKMN_POLITOED_ANIM_INDEX,
        PKMN_JUMPLUFF_ANIM_INDEX,
        PKMN_KINGDRA_ANIM_INDEX,
        PKMN_TYRANITAR_ANIM_INDEX,
        PKMN_SCEPTILE_ANIM_INDEX,
        PKMN_BLAZIKEN_ANIM_INDEX,
        PKMN_SWAMPERT_ANIM_INDEX,
        PKMN_BEAUTIFLY_ANIM_INDEX,
        PKMN_DUSTOX_ANIM_INDEX,
        PKMN_LUDICOLO_ANIM_INDEX,
        PKMN_SHIFTRY_ANIM_INDEX,
        PKMN_GARDEVOIR_ANIM_INDEX,
        PKMN_SLAKING_ANIM_INDEX,
        PKMN_EXPLOUD_ANIM_INDEX,
        PKMN_AGGRON_ANIM_INDEX,
        PKMN_FLYGON_ANIM_INDEX,
        PKMN_WALREIN_ANIM_INDEX,
        PKMN_SALAMENCE_ANIM_INDEX,
        PKMN_METAGROSS_ANIM_INDEX,
        PKMN_TORTERRA_ANIM_INDEX,
        PKMN_INFERNAPE_ANIM_INDEX,
        PKMN_EMPOLEON_ANIM_INDEX,
        PKMN_STARAPTOR_ANIM_INDEX,
        PKMN_LUXRAY_ANIM_INDEX,
        PKMN_GARCHOMP_ANIM_INDEX,
        PKMN_MAGNEZONE_ANIM_INDEX,
        PKMN_RHYPERIOR_ANIM_INDEX,
        PKMN_MAMOSWINE_ANIM_INDEX,
        PKMN_PORYGON_Z_ANIM_INDEX,
        PKMN_GALLADE_ANIM_INDEX,
        PKMN_DUSKNOIR_ANIM_INDEX,
        PKMN_SERPERIOR_ANIM_INDEX,
        PKMN_EMBOAR_ANIM_INDEX,
        PKMN_SAMUROTT_ANIM_INDEX,
        PKMN_STOUTLAND_ANIM_INDEX,
        PKMN_UNFEZANT_ANIM_INDEX,
        PKMN_GIGALITH_ANIM_INDEX,
        PKMN_CONKELDURR_ANIM_INDEX,
        PKMN_SEISMITOAD_ANIM_INDEX,
        PKMN_LEAVANNY_ANIM_INDEX,
        PKMN_SCOLIPEDE_ANIM_INDEX,
        PKMN_KROOKODILE_ANIM_INDEX,
        PKMN_GOTHITELLE_ANIM_INDEX,
        PKMN_REUNICLUS_ANIM_INDEX,
        PKMN_VANILLUXE_ANIM_INDEX,
        PKMN_KLINKLANG_ANIM_INDEX,
        PKMN_EELEKTROSS_ANIM_INDEX,
        PKMN_CHANDELURE_ANIM_INDEX,
        PKMN_HAXORUS_ANIM_INDEX,
        PKMN_HYDREIGON_ANIM_INDEX
    };
    animation::animation_evolution_stage_indices_t get_pkmn_evolution_stage_indices(animation::animation_pkmn_evolution_stage_t stage) {
        switch (stage) {
            case animation::animation_pkmn_evolution_stage_t::Baby:
                return { pkmn_evol_stage_baby_indices, LEN_ARRAY(pkmn_evol_stage_baby_indices) };
            case animation::animation_pkmn_evolution_stage_t::StageI:
                return { pkmn_evol_stage_stagei_indices, LEN_ARRAY(pkmn_evol_stage_stagei_indices) };
            case animation::animation_pkmn_evolution_stage_t::StageII:
                return { pkmn_evol_stage_stageii_indices, LEN_ARRAY(pkmn_evol_stage_stageii_indices) };
            case animation::animation_pkmn_evolution_stage_t::StageIII:
                return { pkmn_evol_stage_stageiii_indices, LEN_ARRAY(pkmn_evol_stage_stageiii_indices) };
            default:
                break;
        }
        return {};
    }
}

