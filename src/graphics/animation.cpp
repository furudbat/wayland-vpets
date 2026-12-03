#include "graphics/animation.h"

#include "embedded_assets/bongocat/assets_bongocat_features.h"
#include "embedded_assets/bongocat/bongocat.h"
#include "embedded_assets/bongocat/bongocat.hpp"
#include "embedded_assets/min_dm/min_dm_evol.h"
#include "embedded_assets/min_dm/min_dm_sprite.h"
#include "embedded_assets/misc/misc_sprite.h"
#include "embedded_assets/ms_agent/ms_agent_sprite.h"
#include "embedded_assets/pkmn/pkmn_evol.h"
#include "embedded_assets/pkmn/pkmn_sprite.h"
#include "graphics/animation_thread_context.h"
#include "graphics/drawing.h"
#include "graphics/embedded_assets_dms.h"
#include "graphics/embedded_assets_misc.h"
#include "graphics/embedded_assets_ms_agent.h"
#include "graphics/embedded_assets_pkmn.h"
#include "image_loader/bongocat/load_images_bongocat.h"
#include "image_loader/custom/load_custom.h"
#include "image_loader/custom/load_custom_features.h"
#include "platform/wayland.h"
#include "utils/system_error.h"
#include "utils/time.h"
#ifdef FEATURE_CUSTOM_SPRITE_SHEETS
#  include "embedded_assets/custom/custom_sprite.h"
#endif

#include <cassert>
#include <climits>
#include <ctime>
#include <poll.h>
#include <pthread.h>
#include <sys/stat.h>
#include <unistd.h>

#if defined(FEATURE_CUSTOM_SPRITE_SHEETS) || defined(FEATURE_MISC_EMBEDDED_ASSETS)
#  define FEATURE_CUSTOM_SPRITE_SHEETS_ANIMATION
#endif

namespace bongocat::animation {
// =============================================================================
// GLOBAL STATE AND CONFIGURATION
// =============================================================================

static constexpr platform::time_ms_t POOL_MIN_TIMEOUT_MS = 5;
static constexpr platform::time_ms_t POOL_MAX_TIMEOUT_MS = 1000;
static constexpr int MAX_ATTEMPTS = 2048;
static_assert(POOL_MAX_TIMEOUT_MS >= POOL_MIN_TIMEOUT_MS);

static constexpr platform::time_ms_t COND_RELOAD_CONFIGS_TIMEOUT_MS = 5000;

static constexpr int CHANCE_FOR_SKIPPING_MOVEMENT_PERCENT = 30;  // in percent
struct max_distance_per_movement_part_t {
  int max_distance;
  float part;
};
static constexpr max_distance_per_movement_part_t SMALL_MAX_DISTANCE_PER_MOVEMENT_PART = {
    // 1/2 of movement_radius (for very small areas)
    .max_distance = 100,
    .part = 2,
};
static constexpr max_distance_per_movement_part_t SMALL_MAX_DISTANCE_PER_MOVEMENT_PARTS[] = {
    /// @NOTE: keep in order, keep the longest distance at the top
    {.max_distance = 300, .part = 4  }, // 1/4 of movement_radius
    {.max_distance = 200, .part = 3  }, // 1/3 of movement_radius (for small areas)
    {.max_distance = 128, .part = 2.5}, // 1/2 of movement_radius (for very small areas)
};
static constexpr int DEFAULT_MAX_DISTANCE_PER_MOVEMENT_PART = 5;
static constexpr int MAX_DISTANCE_PER_MOVEMENT_PART = 5;
static_assert(SMALL_MAX_DISTANCE_PER_MOVEMENT_PART.part > 0);
static_assert(DEFAULT_MAX_DISTANCE_PER_MOVEMENT_PART > 0);
static constexpr int FLIP_DIRECTION_NEAR_WALL_PERCENT = 70;
static constexpr int SMALL_FLIP_DIRECTION_NEAR_WALL_PERCENT = 40;

static constexpr int SLEEP_BORING_PART = 2;  // 1/2 of sleep time for triggering boring animation

static constexpr double EVOLUTION_LEVEL_PER_SEC = (60 * 60) / 2.0;  // 2 levels per hour

// =============================================================================
// ANIMATION STATE MANAGEMENT MODULE
// =============================================================================

static bool is_sleep_time(const config::config_t& config) {
  time_t raw_time;
  tm time_info{};
  time(&raw_time);
  localtime_r(&raw_time, &time_info);

  const int now_minutes = (time_info.tm_hour * 60) + time_info.tm_min;
  const int begin = (config.sleep_begin.hour * 60) + config.sleep_begin.min;
  const int end = (config.sleep_end.hour * 60) + config.sleep_end.min;

  // Normal range (e.g., 10:00–22:00): begin < end && (now_minutes >= begin && now_minutes < end)
  // Overnight range (e.g., 22:00–06:00): begin > end && (now_minutes >= begin || now_minutes < end)

  return (begin == end) ||
         (begin < end ? (now_minutes >= begin && now_minutes < end) : (now_minutes >= begin || now_minutes < end));
}

static platform::timestamp_ms_t get_last_activity_timestamp(const platform::input::input_shared_memory_t *input_shm,
                                                            const animation_state_t& state) {
  const platform::timestamp_ms_t last_key_pressed_timestamp =
      input_shm ? input_shm->last_key_pressed_timestamp : state.start_activity_ms;
  return state.last_audio_activity_ms > last_key_pressed_timestamp ? state.last_audio_activity_ms
                                                                   : last_key_pressed_timestamp;
}

struct anim_next_frame_result_t {
  bool moved{false};
  bool frame_changed{false};
  bool rerender{false};
  int32_t new_col{0};
  int32_t new_row{0};
};

struct animation_trigger_t {
  trigger_animation_cause_mask_t anim_cause{trigger_animation_cause_mask_t::NONE};
  int any_key_press_counter{0};
};
struct anim_handle_key_press_result_t {
  animation_trigger_t trigger;
  anim_next_frame_result_t update_frame_result;
};

/// beat sync (audio): one dance frame per beat
/// on a beat (AudioUpdate) the frame advances (the audio beat clock guarantees >= 75% beat interval between beats,
/// so half an interval is safe against double steps and tolerates trigger jitter/render lag at fast tempos);
/// without a beat the frame only advances when a beat is missing -> dance frames are locked to the beat
static constexpr double AUDIO_BEAT_SYNC_ON_BEAT = 0.5;
static constexpr double AUDIO_BEAT_SYNC_NO_BEAT = 1.25;

enum class process_idle_animation_t : int8_t {
  None,
  Idle,
  Dancing,
};
static_assert(sizeof(process_idle_animation_t) == sizeof(bool));
struct anim_conditions_t {
  platform::timestamp_ms_t last_key_pressed_timestamp{0};

  // trigger (start animation)
  bool any_key_pressed{false};
  bool trigger_test_animation{false};
  bool check_for_idle_sleep{false};
  bool process_movement{false};
  bool start_evolving{false};

  // trigger (back to idle)
  bool release_test_frame{false};
  bool release_frame_after_press{false};
  bool left_release_frame_after_press{false};
  bool right_release_frame_after_press{false};
  bool release_frame_after_update{false};

  // for continues animations
  process_idle_animation_t process_idle_animation{process_idle_animation_t::None};
  bool process_movement_animation{false};
  bool process_working_animation{false};
  bool process_evolving_animation{false};
  bool process_running_animation{false};
  bool go_next_frame{false};
  bool go_next_frame_running{false};
  bool release_frame_for_non_idle{false};
  bool left_release_frame_for_non_idle{false};
  bool right_release_frame_for_non_idle{false};
  bool continues_animation{false};

  // current animation
  bool is_writing{false};
  bool is_moving{false};
  bool is_working{false};
  bool is_running{false};
  bool is_dancing{false};
  bool stop_dancing{false};
  bool continue_writing{false};
  bool left_continue_writing{false};
  bool right_continue_writing{false};
  bool is_idle_sleep{false};
  bool is_full_sleep{false};
  bool ready_to_work{false};
  bool is_evolving{false};
};
static anim_conditions_t get_anim_conditions([[maybe_unused]] const animation_thread_context_t& ctx,
                                             [[maybe_unused]] const platform::input::input_context_t *input,
                                             [[maybe_unused]] const platform::update::update_context_t *upd,
                                             [[maybe_unused]] const platform::audio::audio_context_t *audio,
                                             const animation_state_t& current_state, const animation_evolution_t& evol,
                                             const animation_trigger_t& trigger,
                                             const config::config_t& current_config) {
  // assert(input.shm);
  // assert(upd.shm);
  const auto *input_shm = input ? input->shm.ptr : BONGOCAT_NULLPTR;
  const auto *update_shm = upd ? upd->shm.ptr : BONGOCAT_NULLPTR;
  const auto *audio_shm = audio ? audio->shm.ptr : BONGOCAT_NULLPTR;

  const auto now = platform::get_current_time_ms();
  const platform::timestamp_ms_t last_key_pressed_timestamp = get_last_activity_timestamp(input_shm, current_state);
  const platform::timestamp_ms_t fps_ms = 1000 / current_config.fps;

  const bool any_key_pressed =
      has_flag(trigger.anim_cause, trigger_animation_cause_mask_t::KeyPress) && trigger.any_key_press_counter > 0;

  /// @TODO: refactor animation time process, based on ??? animation_speed ? vs fps vs other times like movement_speed

  // audio (BPM) speed factor for idle animations; > 1.0 = faster
  const double audio_speed_factor = current_state.audio_speed_factor > 0.0 ? current_state.audio_speed_factor : 1.0;
  // dance frame time (one frame per beat when tempo is known), with beat sync tolerance
  const auto dance_frame_reached = [&](double base_frame_ms) {
    assert(audio_speed_factor > 0.0);
    const double dance_frame_ms = base_frame_ms / audio_speed_factor;
    const double sync = [&] {
      if (!current_state.audio_beat_sync) {
        return 1.0;
      }
      return has_flag(trigger.anim_cause, trigger_animation_cause_mask_t::AudioUpdate)
                 ? AUDIO_BEAT_SYNC_ON_BEAT   // beat: advance now
                 : AUDIO_BEAT_SYNC_NO_BEAT;  // no beat: only when beat is missing
    }();
    const platform::timestamp_ms_t elapsed_ms = now - current_state.last_dance_frame_ms;
    return static_cast<double>(elapsed_ms) >= dance_frame_ms * sync;
  };
  const process_idle_animation_t process_idle_animation = [&] {
    if (current_config.enable_audio) {
      if (audio_shm && audio_shm->active) {
        // by animation_speed
        assert(audio_speed_factor > 0.0);
        if (current_config.animation_speed_ms > 0) {
          return dance_frame_reached(static_cast<double>(current_config.animation_speed_ms))
                     ? process_idle_animation_t::Dancing
                     : process_idle_animation_t::None;
        }

        // by fps
        return dance_frame_reached(static_cast<double>(fps_ms)) ? process_idle_animation_t::Dancing
                                                                : process_idle_animation_t::None;
      }
    }

    if (current_config.idle_animation) {
      // by animation_speed
      assert(audio_speed_factor > 0.0);
      if (current_config.animation_speed_ms > 0) {
        return static_cast<double>(current_state.frame_delta_ms_counter) >
                       static_cast<double>(current_config.animation_speed_ms)
                   ? process_idle_animation_t::Idle
                   : process_idle_animation_t::None;
      }

      // by fps
      assert(audio_speed_factor > 0.0);
      return current_config.animation_speed_ms <= 0 &&
                     static_cast<double>(current_state.frame_delta_ms_counter) >= static_cast<double>(fps_ms)
                 ? process_idle_animation_t::Idle
                 : process_idle_animation_t::None;
    }

    return process_idle_animation_t::None;
  }();
  const bool continues_animation = [&] {
    if (current_config.idle_animation) {
      // by animation_speed
      assert(audio_speed_factor > 0.0);
      if (current_config.animation_speed_ms > 0) {
        return static_cast<double>(current_state.frame_delta_ms_counter) >
               static_cast<double>(current_config.animation_speed_ms);
      }

      // by fps
      assert(audio_speed_factor > 0.0);
      return current_config.animation_speed_ms <= 0 &&
             static_cast<double>(current_state.frame_delta_ms_counter) >= static_cast<double>(fps_ms);
    }

    return false;
  }();
  const bool is_dancing = current_config.enable_audio && (audio_shm && audio_shm->active);
  const bool stop_dancing =
      current_config.enable_audio && (has_flag(trigger.anim_cause, trigger_animation_cause_mask_t::AudioStop) ||
                                      (current_state.was_dancing && !is_dancing));

  const bool release_frame_for_non_idle = [&] {
    if (!current_config.idle_animation) {
      // by animation_speed
      if (current_config.animation_speed_ms > 0) {
        return current_state.hold_frame_ms >= current_config.animation_speed_ms;
      }

      // by fps
      return current_state.hold_frame_ms >= fps_ms;
    }

    return false;
  }();
  const bool left_release_frame_for_non_idle = [&] {
    if (!current_config.idle_animation) {
      // by animation_speed
      if (current_config.animation_speed_ms > 0) {
        return current_state.left_hold_frame_ms >= current_config.animation_speed_ms;
      }

      // by fps
      return current_state.left_hold_frame_ms >= fps_ms;
    }

    return false;
  }();
  const bool right_release_frame_for_non_idle = [&] {
    if (!current_config.idle_animation) {
      // by animation_speed
      if (current_config.animation_speed_ms > 0) {
        return current_state.right_hold_frame_ms >= current_config.animation_speed_ms;
      }

      // by fps
      return current_state.right_hold_frame_ms >= fps_ms;
    }

    return false;
  }();

  const bool go_next_frame = [&] {
    // audio speed factor (one frame per beat) only applies to dancing
    if (current_state.row_state == animation_state_row_t::Idle && is_dancing) {
      return dance_frame_reached(current_config.animation_speed_ms > 0
                                     ? static_cast<double>(current_config.animation_speed_ms)
                                     : static_cast<double>(fps_ms));
    }
    const double speed_factor = 1.0;
    if (current_config.animation_speed_ms > 0) {
      // by animation_speed
      return static_cast<double>(current_state.frame_delta_ms_counter) >=
             static_cast<double>(current_config.animation_speed_ms) / speed_factor;
    }

    // by fps
    return static_cast<double>(current_state.frame_delta_ms_counter) >= static_cast<double>(fps_ms) / speed_factor;
  }();

  const bool process_movement_animation = [&] {
    if (current_config.movement_radius > 0 && current_config.movement_speed > 0) {
      // by animation_speed
      if (current_config.movement_speed > 0 && current_config.animation_speed_ms > 0) {
        return current_state.frame_delta_ms_counter >= current_config.animation_speed_ms;
      }

      // by fps
      return current_state.frame_delta_ms_counter > fps_ms;
    }

    return false;
  }();

  const bool process_working_animation = [&] {
    if (current_config.cpu_running_factor < 1.0 && current_config.cpu_threshold > 0 &&
        current_config.update_rate_ms > 0) {
      // by animation_speed
      if (current_config.animation_speed_ms > 0) {
        return current_state.frame_delta_ms_counter > current_config.animation_speed_ms;
      }

      // by fps
      return current_state.frame_delta_ms_counter >= fps_ms;
    }

    return false;
  }();

  const bool process_running_animation = [&] {
    if (current_config.cpu_running_factor >= 1.0 && current_config.cpu_threshold > 0 &&
        current_config.update_rate_ms > 0) {
      // by animation_speed
      if (current_config.animation_speed_ms > 0) {
        return current_state.frame_delta_ms_counter >= current_config.animation_speed_ms;
      }

      // by fps
      return current_state.frame_delta_ms_counter >= fps_ms;
    }

    return false;
  }();

  const bool process_movement = [&] {
    if (current_config.movement_speed > 0 && current_config.movement_radius > 0) {
      // by animation_speed
      if (current_config.animation_speed_ms > 0) {
        return current_state.update_delta_ms_counter >= current_config.animation_speed_ms;
      }

      // by fps
      return current_state.update_delta_ms_counter >= fps_ms;
    }

    return false;
  }();

  const bool is_writing = current_state.row_state == animation_state_row_t::StartWriting ||
                          current_state.row_state == animation_state_row_t::Writing ||
                          current_state.row_state == animation_state_row_t::EndWriting;
  const bool release_frame_after_press = [&] {
    if (!current_state._hold_write_animation_started) {
      if (!any_key_pressed) {
        // by keypress_duration
        if (current_config.keypress_duration_ms > 0) {
          return current_state.hold_frame_ms >= current_config.keypress_duration_ms;
        }

        // by animation_speed
        if (current_config.animation_speed_ms > 0) {
          return current_state.hold_frame_ms >= current_config.animation_speed_ms;
        }

        // by fps
        return current_state.hold_frame_ms >= fps_ms;
      }

      if (!current_state.hold_frame_after_release && !any_key_pressed) {
        return false;
      }
    }

    return false;
  }();
  const bool left_release_frame_after_press = [&] {
    if (!current_state._hold_write_animation_started) {
      if (!any_key_pressed) {
        // by keypress_duration
        if (current_config.keypress_duration_ms > 0) {
          return current_state.left_hold_frame_ms >= current_config.keypress_duration_ms;
        }

        // by animation_speed
        if (current_config.animation_speed_ms > 0) {
          return current_state.left_hold_frame_ms >= current_config.animation_speed_ms;
        }

        // by fps
        return current_state.left_hold_frame_ms >= fps_ms;
      }

      if (!current_state.hold_frame_after_release && !any_key_pressed) {
        return false;
      }
    }

    return false;
  }();
  const bool right_release_frame_after_press = [&] {
    if (!current_state._hold_write_animation_started) {
      if (!any_key_pressed) {
        // by keypress_duration
        if (current_config.keypress_duration_ms > 0) {
          return current_state.right_hold_frame_ms >= current_config.keypress_duration_ms;
        }

        // by animation_speed
        if (current_config.animation_speed_ms > 0) {
          return current_state.right_hold_frame_ms >= current_config.animation_speed_ms;
        }

        // by fps
        return current_state.right_hold_frame_ms >= fps_ms;
      }

      if (!current_state.hold_frame_after_release && !any_key_pressed) {
        return false;
      }
    }

    return false;
  }();

  const bool continue_writing = [&] {
    if (is_writing) {
      if (!any_key_pressed) {
        // by keypress_duration
        if (current_config.keypress_duration_ms > 0) {
          return current_state.hold_frame_ms < current_config.keypress_duration_ms;
        }

        // by animation_speed
        if (current_config.animation_speed_ms > 0) {
          return current_state.hold_frame_ms < current_config.animation_speed_ms;
        }

        // by fps
        return current_state.hold_frame_ms < fps_ms;
      }

      return !release_frame_after_press;
    }

    return false;
  }();
  const bool left_continue_writing = [&] {
    if (is_writing) {
      if (!any_key_pressed) {
        // by keypress_duration
        if (current_config.keypress_duration_ms > 0) {
          return current_state.left_hold_frame_ms < current_config.keypress_duration_ms;
        }

        // by animation_speed
        if (current_config.animation_speed_ms > 0) {
          return current_state.left_hold_frame_ms < current_config.animation_speed_ms;
        }

        // by fps
        return current_state.left_hold_frame_ms < fps_ms;
      }

      return !left_release_frame_after_press;
    }

    return false;
  }();
  const bool right_continue_writing = [&] {
    if (is_writing) {
      if (!any_key_pressed) {
        // by keypress_duration
        if (current_config.keypress_duration_ms > 0) {
          return current_state.right_hold_frame_ms < current_config.keypress_duration_ms;
        }

        // by animation_speed
        if (current_config.animation_speed_ms > 0) {
          return current_state.right_hold_frame_ms < current_config.animation_speed_ms;
        }

        // by fps
        return current_state.right_hold_frame_ms < fps_ms;
      }

      return !right_release_frame_after_press;
    }

    return false;
  }();

  const bool is_running = current_state.row_state == animation_state_row_t::StartRunning ||
                          current_state.row_state == animation_state_row_t::Running;
  const double running_animation_speed_factor = [&] {
    if (current_config.cpu_running_factor >= 1.0 && update_shm && update_shm->cpu_active) {
      if (update_shm->avg_cpu_usage > 0) {
        assert(update_shm->avg_cpu_usage > 0);
        assert(current_config.cpu_running_factor > 0);
        return 1.0 / ((update_shm->avg_cpu_usage / 100.0) * current_config.cpu_running_factor);
      }

      return 0.0;
    }

    return 1.0;
  }();

  const bool go_next_frame_running = [&] {
    if (current_config.cpu_running_factor >= 1.0) {
      // by animation_speed
      if (current_config.animation_speed_ms > 0) {
        const double running_animation_speed_ms = running_animation_speed_factor * current_config.animation_speed_ms;
        return static_cast<double>(current_state.frame_delta_ms_counter) >= running_animation_speed_ms;
      }

      // by fps
      const double running_fps_speed_ms =
          running_animation_speed_factor * static_cast<double>(current_state.frame_delta_ms_counter);
      return running_fps_speed_ms >= static_cast<double>(fps_ms);
    }

    return false;
  }();

  const bool is_moving = current_state.row_state == animation_state_row_t::StartMoving ||
                         current_state.row_state == animation_state_row_t::Moving ||
                         current_state.row_state == animation_state_row_t::EndMoving;

  const bool is_working = current_state.row_state == animation_state_row_t::StartWorking ||
                          current_state.row_state == animation_state_row_t::Working;

  const bool is_idle_sleep = current_state.row_state == animation_state_row_t::IdleSleep;

  const bool is_evolving = current_state.row_state == animation_state_row_t::StartEvolution ||
                           current_state.row_state == animation_state_row_t::Evolution ||
                           current_state.row_state == animation_state_row_t::AfterEvolution;
  const bool can_evol = !is_evolving && evol._evolution_pending && (is_idle_sleep || (!is_working && !is_moving));

  const bool process_evolving_animation_by_animation_speed =
      is_evolving && current_config.animation_speed_ms > 0 &&
      current_state.frame_delta_ms_counter > current_config.animation_speed_ms;
  const bool process_evolving_animation_by_fps =
      is_evolving && current_config.animation_speed_ms <= 0 && current_state.frame_delta_ms_counter > fps_ms;
  const bool process_evolving_animation =
      process_evolving_animation_by_animation_speed || process_evolving_animation_by_fps;

  static_assert(MAX_DISTANCE_PER_MOVEMENT_PART > 0);

  // @TODO: reduce duplicated condition for when updating frames vs. movement vs. working animation; right now
  // EVERYTHING is pre-calucated

  return {
      .last_key_pressed_timestamp = last_key_pressed_timestamp,

      .any_key_pressed = any_key_pressed,
      .trigger_test_animation =
          current_config.test_animation_interval_sec > 0 &&
          current_state.frame_delta_ms_counter > current_config.test_animation_interval_sec * 1000L,
      .check_for_idle_sleep =
          current_config.idle_sleep_timeout_sec > 0 &&
          ((SLEEP_BORING_PART > 0 &&
            current_state.frame_delta_ms_counter > current_config.idle_sleep_timeout_sec * 1000L / SLEEP_BORING_PART &&
            last_key_pressed_timestamp > 0) ||
           process_idle_animation != process_idle_animation_t::None || process_movement),
      .process_movement = process_movement,
      .start_evolving =
          current_state.row_state != animation_state_row_t::StartEvolution && evol._evolution_pending && can_evol,

      .release_test_frame = current_config.test_animation_duration_ms > 0 &&
                            current_state.frame_delta_ms_counter > current_config.test_animation_duration_ms,
      .release_frame_after_press = release_frame_after_press,
      .left_release_frame_after_press = left_release_frame_after_press,
      .right_release_frame_after_press = right_release_frame_after_press,
      .release_frame_after_update =
          (!any_key_pressed && has_flag(trigger.anim_cause, trigger_animation_cause_mask_t::CpuUpdate)) &&
          current_state.hold_frame_ms > current_config.keypress_duration_ms,

      .process_idle_animation = process_idle_animation,
      .process_movement_animation = process_movement_animation,
      .process_working_animation = process_working_animation,
      .process_evolving_animation = process_evolving_animation,
      .process_running_animation = process_running_animation,
      .go_next_frame = go_next_frame,
      .go_next_frame_running = go_next_frame_running,
      .release_frame_for_non_idle =
          release_frame_for_non_idle || go_next_frame || (is_running && go_next_frame_running),
      .left_release_frame_for_non_idle =
          left_release_frame_for_non_idle || go_next_frame || (is_running && go_next_frame_running),
      .right_release_frame_for_non_idle =
          right_release_frame_for_non_idle || go_next_frame || (is_running && go_next_frame_running),
      .continues_animation = continues_animation,

      .is_writing = is_writing,
      .is_moving = is_moving,
      .is_working = is_working,
      .is_running = is_running,
      .is_dancing = is_dancing,
      .stop_dancing = stop_dancing,
      .continue_writing = continue_writing,
      .left_continue_writing = left_continue_writing,
      .right_continue_writing = right_continue_writing,
      .is_idle_sleep = is_idle_sleep,
      .is_full_sleep = current_state.row_state == animation_state_row_t::Sleep && !is_idle_sleep,
      .ready_to_work =
          !is_working && (current_state.row_state == animation_state_row_t::Idle || is_moving || is_idle_sleep),
      .is_evolving = is_evolving || current_state.swap_animation_done,
  };
}

static anim_next_frame_result_t
anim_update_animation_state(animation_shared_memory_t& anim_shm, animation_state_t& state,
                            const animation_player_result_t& new_animation_result, const animation_state_t& new_state,
                            const animation_player_result_t& current_animation_result,
                            const animation_state_t& current_state, const config::config_t& current_config) {
  const bool moved = static_cast<int>(current_state.anim_distance) != static_cast<int>(new_state.anim_distance);
  const bool frame_changed = new_animation_result.sprite_sheet_col != current_animation_result.sprite_sheet_col ||
                             new_animation_result.sprite_sheet_row != current_animation_result.sprite_sheet_row;
  const bool rerender = frame_changed || current_state.row_state != new_state.row_state || moved;
  state = new_state;
  if (new_state.animations_index != current_state.animations_index || rerender || moved) {
    anim_shm.animation_player_result = new_animation_result;
    if (current_config.enable_debug) {
      BONGOCAT_LOG_VERBOSE("Animation frame change: %d", new_animation_result.sprite_sheet_col);
    }
    if (frame_changed) {
      state.frame_delta_ms_counter = 0;
      state.last_frame_change_ms = platform::get_current_time_ms();
    }
    state.update_delta_ms_counter = 0;
  }

  return {.moved = moved,
          .frame_changed = frame_changed,
          .rerender = rerender,
          .new_col = new_animation_result.sprite_sheet_col,
          .new_row = new_animation_result.sprite_sheet_row};
}

static constexpr float get_movement_part_from_radius(int radius) {
  if (radius <= SMALL_MAX_DISTANCE_PER_MOVEMENT_PART.max_distance) {
    return SMALL_MAX_DISTANCE_PER_MOVEMENT_PART.part;
  }
  for (const auto& movement_part : SMALL_MAX_DISTANCE_PER_MOVEMENT_PARTS) {
    if (movement_part.max_distance <= radius) {
      return movement_part.part;
    }
  }

  return DEFAULT_MAX_DISTANCE_PER_MOVEMENT_PART;
}

/// @TODO: move anim_..._animation into own cpp files per asset set, make it more modular

#ifdef FEATURE_BONGOCAT_EMBEDDED_ASSETS
enum class anim_bongocat_process_animation_result_status_t : uint8_t {
  None,
  Started,
  Updated,
  End,
  Looped,
  NextAnimationStarted
};
struct anim_bongocat_process_animation_result_t {
  animation_state_row_t row_state;
  anim_bongocat_process_animation_result_status_t status{anim_bongocat_process_animation_result_status_t::None};
};
static anim_bongocat_process_animation_result_t
anim_bongocat_process_animation(const animation_thread_context_t& ctx, const platform::input::input_context_t *input,
                                animation_player_result_t& new_animation_result, animation_state_t& new_state,
                                const animation_state_t& current_state, const bongocat_sprite_sheet_t& current_frames) {
  static_assert(MAX_ANIMATION_FRAMES > 0);
  static_assert(MAX_ANIMATION_FRAMES <= INT_MAX);

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  anim_bongocat_process_animation_result_t ret{
      .row_state = new_state.row_state,
      .status = anim_bongocat_process_animation_result_status_t::Updated,
  };
  // forward animation
  new_state.animations_index = current_state.animations_index + 1;
  if (new_state.animations_index > static_cast<int>(MAX_ANIMATION_FRAMES - 1)) {
    ret.status = anim_bongocat_process_animation_result_status_t::Looped;
    new_state.animations_index = 0;
  }
  /*
  // backwards animation
  else if (new_state.animations_index < 0) {
      ret = anim_bongocat_process_animation_result_t::End;
      new_state.animations_index = MAX_ANIMATION_FRAMES-1;
  }
  */
  switch (new_state.row_state) {
  case animation_state_row_t::Idle:
    new_animation_result.sprite_sheet_col = current_frames.animations.idle[new_state.animations_index];
    break;
  case animation_state_row_t::StartWriting:
  case animation_state_row_t::Writing:
  case animation_state_row_t::EndWriting:
    if (current_config.enable_hand_mapping && input) {
      assert(input->shm != BONGOCAT_NULLPTR);
      switch (input->shm->pending_hand_mapping) {
      case platform::input::input_hand_mapping_t::None:
        new_animation_result.sprite_sheet_col = current_frames.animations.writing[new_state.animations_index];
        break;
      case platform::input::input_hand_mapping_t::Left:
        new_animation_result.sprite_sheet_col =
            (current_config.mirror_x) ? current_frames.animations.right_writing[new_state.animations_index]
                                      : current_frames.animations.left_writing[new_state.animations_index];
        break;
      case platform::input::input_hand_mapping_t::Right:
        new_animation_result.sprite_sheet_col =
            (current_config.mirror_x) ? current_frames.animations.left_writing[new_state.animations_index]
                                      : current_frames.animations.right_writing[new_state.animations_index];
        break;
      case platform::input::input_hand_mapping_t::Both:
        new_animation_result.sprite_sheet_col = current_frames.animations.both_writing[new_state.animations_index];
        break;
      }
    } else {
      new_animation_result.sprite_sheet_col = current_frames.animations.writing[new_state.animations_index];
    }
    break;
  case animation_state_row_t::Happy:
    new_animation_result.sprite_sheet_col = current_frames.animations.happy[new_state.animations_index];
    break;
  case animation_state_row_t::FallASleep:
    // not supported
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::Sleep:
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::FallASleepIdle:
    // not supported
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::IdleSleep:
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::WakeUp:
    new_animation_result.sprite_sheet_col = current_frames.animations.wake_up[new_state.animations_index];
    break;
  case animation_state_row_t::Boring:
    new_animation_result.sprite_sheet_col = current_frames.animations.boring[new_state.animations_index];
    break;
  case animation_state_row_t::Test:
    new_animation_result.sprite_sheet_col = current_frames.animations.writing[new_state.animations_index];
    break;
  case animation_state_row_t::StartWorking:
  case animation_state_row_t::Working:
  case animation_state_row_t::EndWorking:
    new_animation_result.sprite_sheet_col = current_frames.animations.working[new_state.animations_index];
    break;
  case animation_state_row_t::StartMoving:
  case animation_state_row_t::Moving:
  case animation_state_row_t::EndMoving:
    new_animation_result.sprite_sheet_col = current_frames.animations.moving[new_state.animations_index];
    break;
  case animation_state_row_t::StartRunning:
  case animation_state_row_t::Running:
  case animation_state_row_t::EndRunning:
    new_animation_result.sprite_sheet_col = current_frames.animations.running[new_state.animations_index];
    break;
  case animation_state_row_t::StartEvolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.working[new_state.animations_index];
    break;
  case animation_state_row_t::Evolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.idle[new_state.animations_index];
    break;
  case animation_state_row_t::AfterEvolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.happy[new_state.animations_index];
    break;
  }
  return ret;
}
static anim_bongocat_process_animation_result_t anim_bongocat_restart_animation(
    animation_thread_context_t& ctx, [[maybe_unused]] const platform::input::input_context_t *input,
    animation_state_row_t new_row_state, animation_player_result_t& new_animation_result, animation_state_t& new_state,
    [[maybe_unused]] const animation_state_t& current_state, const bongocat_sprite_sheet_t& current_frames) {
  using namespace assets;
  static_assert(MAX_ANIMATION_FRAMES > 0);
  static_assert(MAX_ANIMATION_FRAMES <= INT_MAX);

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  new_state.row_state = new_row_state;
  new_animation_result.sprite_sheet_row = BONGOCAT_SPRITE_SHEET_ROW;
  new_state.animations_index = 0;

  anim_bongocat_process_animation_result_t ret{.row_state = new_state.row_state,
                                               .status = anim_bongocat_process_animation_result_status_t::Started};
  switch (new_state.row_state) {
  case animation_state_row_t::Idle:
    new_animation_result.sprite_sheet_col = current_frames.animations.idle[new_state.animations_index];
    if (current_config.idle_frame >= 1) {
      new_animation_result.sprite_sheet_col = current_config.idle_frame;
    }
    break;
  case animation_state_row_t::StartWriting: {
    if (current_config.enable_hand_mapping) {
      switch (new_state._current_hand_mapping) {
      case platform::input::input_hand_mapping_t::None:
      case platform::input::input_hand_mapping_t::Left:
      case platform::input::input_hand_mapping_t::Right:
      case platform::input::input_hand_mapping_t::Both:
        new_state.animations_index = 0;
        break;
      }
    } else {
      new_state.animations_index = ctx._rng.range(0, 100) < 50 ? 0 : 1;
    }
    [[fallthrough]];
  }
  case animation_state_row_t::Writing:
  case animation_state_row_t::EndWriting:
    if (current_config.enable_hand_mapping) {
      switch (new_state._current_hand_mapping) {
      case platform::input::input_hand_mapping_t::None:
        new_animation_result.sprite_sheet_col = current_frames.animations.writing[new_state.animations_index];
        break;
      case platform::input::input_hand_mapping_t::Left:
        new_animation_result.sprite_sheet_col =
            (current_config.mirror_x) ? current_frames.animations.right_writing[new_state.animations_index]
                                      : current_frames.animations.left_writing[new_state.animations_index];
        break;
      case platform::input::input_hand_mapping_t::Right:
        new_animation_result.sprite_sheet_col =
            (current_config.mirror_x) ? current_frames.animations.left_writing[new_state.animations_index]
                                      : current_frames.animations.right_writing[new_state.animations_index];
        break;
      case platform::input::input_hand_mapping_t::Both:
        if (new_state.row_state == animation_state_row_t::StartWriting) {
          new_animation_result.sprite_sheet_col = current_frames.animations.both_writing[new_state.animations_index];
        } else {
          new_animation_result.sprite_sheet_col = current_frames.animations.writing[new_state.animations_index];
        }
        break;
      }
    } else {
      new_animation_result.sprite_sheet_col = current_frames.animations.writing[new_state.animations_index];
    }
    break;
  case animation_state_row_t::Happy:
    new_animation_result.sprite_sheet_col = current_frames.animations.happy[new_state.animations_index];
    break;
  case animation_state_row_t::FallASleep:
    // not supported
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::FallASleepIdle:
    // not supported
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::Sleep:
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::IdleSleep:
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::WakeUp:
    new_animation_result.sprite_sheet_col = current_frames.animations.wake_up[new_state.animations_index];
    break;
  case animation_state_row_t::Boring:
    new_animation_result.sprite_sheet_col = current_frames.animations.boring[new_state.animations_index];
    break;
  case animation_state_row_t::Test:
    new_animation_result.sprite_sheet_col = current_frames.animations.writing[new_state.animations_index];
    break;
  case animation_state_row_t::StartWorking:
  case animation_state_row_t::Working:
  case animation_state_row_t::EndWorking:
    new_animation_result.sprite_sheet_col = current_frames.animations.working[new_state.animations_index];
    break;
  case animation_state_row_t::StartMoving:
  case animation_state_row_t::Moving:
  case animation_state_row_t::EndMoving:
    new_animation_result.sprite_sheet_col = current_frames.animations.moving[new_state.animations_index];
    break;
  case animation_state_row_t::StartRunning:
  case animation_state_row_t::Running:
  case animation_state_row_t::EndRunning:
    new_animation_result.sprite_sheet_col = current_frames.animations.running[new_state.animations_index];
    break;
  case animation_state_row_t::StartEvolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.working[new_state.animations_index];
    break;
  case animation_state_row_t::Evolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.idle[new_state.animations_index];
    break;
  case animation_state_row_t::AfterEvolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.happy[new_state.animations_index];
    break;
  }
  return ret;
}
/*
static anim_bongocat_process_animation_result_t anim_bongocat_show_single_frame(animation_context_t& ctx,
                                                                                animation_state_row_t new_row_state,
                                                                                animation_player_result_t&
new_animation_result, animation_state_t& new_state,
                                                                                [[maybe_unused]] const
animation_state_t& current_state,
                                                                                [[maybe_unused]] const
bongocat_sprite_sheet_t& current_frames, const config::config_t& current_config) { using namespace assets;
    assert(MAX_ANIMATION_FRAMES > 0);
    assert(MAX_ANIMATION_FRAMES <= INT_MAX);
    anim_bongocat_process_animation_result_t ret = anim_bongocat_process_animation_result_t::Started;
    new_state.row_state = new_row_state;
    new_animation_result.sprite_sheet_row = BONGOCAT_SPRITE_SHEET_ROW;
    new_state.animations_index = 0;
    switch (new_state.row_state) {
        case animation_state_row_t::Idle:
            new_animation_result.sprite_sheet_col = BONGOCAT_FRAME_BOTH_UP;
            if (current_config.idle_frame) {
                new_animation_result.sprite_sheet_col = current_config.idle_frame;
            }
            break;
        case animation_state_row_t::StartWriting:
            new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? BONGOCAT_FRAME_LEFT_DOWN :
BONGOCAT_FRAME_RIGHT_DOWN;
            [[fallthrough]];
        case animation_state_row_t::Writing:
        case animation_state_row_t::EndWriting:
            // toggle frame
            if (new_animation_result.sprite_sheet_col == BONGOCAT_FRAME_LEFT_DOWN) {
                new_animation_result.sprite_sheet_col = BONGOCAT_FRAME_RIGHT_DOWN;
            } else if (new_animation_result.sprite_sheet_col == BONGOCAT_FRAME_RIGHT_DOWN) {
                new_animation_result.sprite_sheet_col = BONGOCAT_FRAME_LEFT_DOWN;
            } else {
                new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? BONGOCAT_FRAME_LEFT_DOWN :
BONGOCAT_FRAME_RIGHT_DOWN;
            }
            break;
        case animation_state_row_t::Happy:
            new_animation_result.sprite_sheet_col = BONGOCAT_FRAME_BOTH_UP;
            break;
        case animation_state_row_t::Sleep:
            new_animation_result.sprite_sheet_col = BONGOCAT_FRAME_BOTH_DOWN;
            break;
        case animation_state_row_t::WakeUp:
            new_animation_result.sprite_sheet_col = BONGOCAT_FRAME_BOTH_UP;
            break;
        case animation_state_row_t::Boring:
            new_animation_result.sprite_sheet_col = BONGOCAT_FRAME_BOTH_DOWN;
            break;
        case animation_state_row_t::Test:
            // toggle frame (same as writing?)
            if (new_animation_result.sprite_sheet_col == BONGOCAT_FRAME_LEFT_DOWN) {
                new_animation_result.sprite_sheet_col = BONGOCAT_FRAME_RIGHT_DOWN;
            } else if (new_animation_result.sprite_sheet_col == BONGOCAT_FRAME_RIGHT_DOWN) {
                new_animation_result.sprite_sheet_col = BONGOCAT_FRAME_LEFT_DOWN;
            } else {
                new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? BONGOCAT_FRAME_LEFT_DOWN :
BONGOCAT_FRAME_RIGHT_DOWN;
            }
            break;
        case animation_state_row_t::StartWorking:
        case animation_state_row_t::Working:
        case animation_state_row_t::EndWorking:
            // toggle frame (unused)
            if (new_animation_result.sprite_sheet_col == BONGOCAT_FRAME_LEFT_DOWN) {
                new_animation_result.sprite_sheet_col = BONGOCAT_FRAME_RIGHT_DOWN;
            } else if (new_animation_result.sprite_sheet_col == BONGOCAT_FRAME_RIGHT_DOWN) {
                new_animation_result.sprite_sheet_col = BONGOCAT_FRAME_LEFT_DOWN;
            } else {
                new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? BONGOCAT_FRAME_LEFT_DOWN :
BONGOCAT_FRAME_RIGHT_DOWN;
            }
            break;
        case animation_state_row_t::StartMoving:
        case animation_state_row_t::Moving:
        case animation_state_row_t::EndMoving:
            // toggle frame (unused)
            if (new_animation_result.sprite_sheet_col == BONGOCAT_FRAME_BOTH_UP) {
                new_animation_result.sprite_sheet_col = BONGOCAT_FRAME_BOTH_DOWN;
            } else if (new_animation_result.sprite_sheet_col == BONGOCAT_FRAME_BOTH_UP) {
                new_animation_result.sprite_sheet_col = BONGOCAT_FRAME_BOTH_DOWN;
            } else {
                new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? BONGOCAT_FRAME_BOTH_UP :
BONGOCAT_FRAME_BOTH_DOWN;
            }
            break;
    }
    return ret;
}
*/

static anim_bongocat_process_animation_result_t anim_bongocat_start_or_process_animation(
    animation_thread_context_t& ctx, const platform::input::input_context_t *input, animation_state_row_t new_row_state,
    animation_player_result_t& new_animation_result, animation_state_t& new_state,
    const animation_state_t& current_state, const bongocat_sprite_sheet_t& current_frames) {
  if (current_state.row_state != new_row_state) {
    auto result =
        anim_bongocat_process_animation(ctx, input, new_animation_result, new_state, current_state, current_frames);
    if (result.status == anim_bongocat_process_animation_result_status_t::Looped ||
        result.status == anim_bongocat_process_animation_result_status_t::End) {
      result = anim_bongocat_restart_animation(ctx, input, new_row_state, new_animation_result, new_state,
                                               current_state, current_frames);
      result.status = anim_bongocat_process_animation_result_status_t::NextAnimationStarted;
    }
    return result;
  }

  return anim_bongocat_restart_animation(ctx, input, new_row_state, new_animation_result, new_state, current_state,
                                         current_frames);
}

static anim_next_frame_result_t
anim_bongocat_idle_next_frame(animation_thread_context_t& ctx,
                              [[maybe_unused]] const platform::input::input_context_t *input,
                              [[maybe_unused]] const platform::update::update_context_t *upd,
                              [[maybe_unused]] const platform::audio::audio_context_t *audio, animation_state_t& state,
                              const anim_handle_key_press_result_t& trigger_result) {
  using namespace assets;
  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm);
  animation_shared_memory_t& anim_shm = *ctx.shm;
  const auto *input_shm = input ? input->shm.ptr : BONGOCAT_NULLPTR;
  const auto current_state = state;
  const auto& current_animation_result = anim_shm.animation_player_result;
  [[maybe_unused]] const int anim_index = anim_shm.anim_index;
  const platform::timestamp_ms_t last_key_pressed_timestamp = get_last_activity_timestamp(input_shm, state);
  assert(anim_shm.anim_type == config::config_animation_sprite_sheet_layout_t::Bongocat);
  assert(get_current_animation(ctx).type == animation_t::type_t::Bongocat);
  const auto& current_frames = get_current_animation(ctx).bongocat;

  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;

  const auto conditions = get_anim_conditions(ctx, input, upd, audio, current_state, anim_shm.evolution,
                                              trigger_result.trigger, current_config);

  // Idle Animation
  const auto stop_writing = [&] {
    switch (current_state._current_hand_mapping) {
    case platform::input::input_hand_mapping_t::None:
      break;
    case platform::input::input_hand_mapping_t::Left:
      return conditions.is_writing && conditions.left_release_frame_after_press;
    case platform::input::input_hand_mapping_t::Right:
      return conditions.is_writing && conditions.right_release_frame_after_press;
    case platform::input::input_hand_mapping_t::Both:
      break;
    }
    return conditions.is_writing && conditions.release_frame_after_press;
  }();
  const auto release_frame_for_non_idle = [&] {
    switch (current_state._current_hand_mapping) {
    case platform::input::input_hand_mapping_t::None:
      break;
    case platform::input::input_hand_mapping_t::Left:
      return conditions.left_release_frame_for_non_idle;
    case platform::input::input_hand_mapping_t::Right:
      return conditions.right_release_frame_for_non_idle;
    case platform::input::input_hand_mapping_t::Both:
      break;
    }
    return conditions.release_frame_for_non_idle;
  }();
  const bool stop_test_animation = conditions.trigger_test_animation &&
                                   current_state.row_state == animation_state_row_t::Test &&
                                   conditions.release_test_frame;
  if (stop_writing || stop_test_animation) {
    // back to idle
    anim_bongocat_restart_animation(ctx, input, animation_state_row_t::Idle, new_animation_result, new_state,
                                    current_state, current_frames);
    new_state._current_hand_mapping = platform::input::input_hand_mapping_t::None;
  }
  if constexpr (features::BongocatIdleAnimation) {
    if (!stop_writing && !stop_test_animation && conditions.continues_animation) {
      if (current_state.row_state == animation_state_row_t::Idle) {
        // loop idle animation
        anim_bongocat_process_animation(ctx, input, new_animation_result, new_state, current_state, current_frames);
      } else if (current_state.row_state == animation_state_row_t::WakeUp) {
        // process wake up animation
        anim_bongocat_start_or_process_animation(ctx, input,
                                                 animation_state_row_t::Idle,  // back to idle, when animation ended
                                                 new_animation_result, new_state, current_state, current_frames);
      }
    }
  } else {
    if (current_state.row_state == animation_state_row_t::WakeUp && release_frame_for_non_idle) {
      // back to idle
      anim_bongocat_restart_animation(ctx, input, animation_state_row_t::Idle, new_animation_result, new_state,
                                      current_state, current_frames);
      new_state._current_hand_mapping = platform::input::input_hand_mapping_t::None;
    }
  }

  // Start Test animation
  if (!conditions.any_key_pressed && conditions.trigger_test_animation &&
      (current_state.row_state == animation_state_row_t::Idle ||
       current_state.row_state == animation_state_row_t::IdleSleep)) {
    anim_bongocat_restart_animation(ctx, input, animation_state_row_t::Test, new_animation_result, new_state,
                                    current_state, current_frames);
  } else if (!conditions.any_key_pressed && conditions.trigger_test_animation &&
             current_state.row_state == animation_state_row_t::Test) {
    // loop test animation
    anim_bongocat_process_animation(ctx, input, new_animation_result, new_state, current_state, current_frames);
  }

  const bool is_sleeping_time = current_config.enable_scheduled_sleep && is_sleep_time(current_config);

  // Idle Sleep
  if (conditions.check_for_idle_sleep) {
    if (!is_sleeping_time) {
      const platform::timestamp_ms_t now = platform::get_current_time_ms();
      const platform::time_ms_t idle_sleep_timeout_ms = current_config.idle_sleep_timeout_sec * 1000L;
      assert(now >= last_key_pressed_timestamp);
      const auto sleep_timeout_by_latest_keypress_ms = now - last_key_pressed_timestamp;
      const auto sleep_timeout_by_awake_ms = now - ctx.shm->last_wakeup_timestamp;

      if constexpr (features::BongocatBoringAnimation) {
        const bool start_boring = SLEEP_BORING_PART > 0 &&
                                  (sleep_timeout_by_latest_keypress_ms >= idle_sleep_timeout_ms / SLEEP_BORING_PART &&
                                   sleep_timeout_by_awake_ms >= idle_sleep_timeout_ms / SLEEP_BORING_PART) &&
                                  !conditions.is_dancing;
        if (current_state.row_state == animation_state_row_t::Idle) {
          // start boring animation
          if (start_boring && !current_state.show_boring_animation_once) {
            anim_bongocat_restart_animation(ctx, input, animation_state_row_t::Boring, new_animation_result, new_state,
                                            current_state, current_frames);
            new_state.show_boring_animation_once = true;
            new_state._current_hand_mapping = platform::input::input_hand_mapping_t::None;
          }
        } else if (current_state.row_state == animation_state_row_t::Boring) {
          if constexpr (features::BongocatIdleAnimation) {
            if (conditions.continues_animation) {
              const auto animation_result = anim_bongocat_start_or_process_animation(
                  ctx, input, animation_state_row_t::Idle,  // back to idle, when animation ended
                  new_animation_result, new_state, current_state, current_frames);
              new_state._current_hand_mapping = platform::input::input_hand_mapping_t::None;
              if (!start_boring && animation_result.row_state == animation_state_row_t::Idle) {
                new_state.show_boring_animation_once = false;
              }
            }
          } else {
            if (!start_boring || (start_boring && current_state.show_boring_animation_once)) {
              if (release_frame_for_non_idle) {
                // back to idle
                anim_bongocat_restart_animation(ctx, input, animation_state_row_t::Idle, new_animation_result,
                                                new_state, current_state, current_frames);
                new_state._current_hand_mapping = platform::input::input_hand_mapping_t::None;
                if (!start_boring) {
                  new_state.show_boring_animation_once = false;
                }
              }
            }
          }
        }
      }

      // idle sleep
      if (sleep_timeout_by_latest_keypress_ms >= idle_sleep_timeout_ms &&
          sleep_timeout_by_awake_ms >= idle_sleep_timeout_ms) {
        if (current_state.row_state == animation_state_row_t::Idle) {
          anim_bongocat_restart_animation(ctx, input, animation_state_row_t::IdleSleep, new_animation_result, new_state,
                                          current_state, current_frames);
          new_state._current_hand_mapping = platform::input::input_hand_mapping_t::None;
          new_state.show_boring_animation_once = false;
        } else if (conditions.is_idle_sleep) {
          if constexpr (features::BongocatIdleAnimation) {
            if (current_state.row_state == animation_state_row_t::Sleep) {
              if (conditions.continues_animation) {
                // loop sleep animation
                anim_bongocat_process_animation(ctx, input, new_animation_result, new_state, current_state,
                                                current_frames);
              }
            }
          }
        }
      } else if (current_state.row_state == animation_state_row_t::IdleSleep) {
        if constexpr (features::BongocatIdleAnimation) {
          if (conditions.continues_animation) {
            anim_bongocat_start_or_process_animation(ctx, input,
                                                     animation_state_row_t::Idle,  // back to idle, when animation ended
                                                     new_animation_result, new_state, current_state, current_frames);
          }
        } else {
          if (release_frame_for_non_idle) {
            // back to idle
            anim_bongocat_restart_animation(ctx, input, animation_state_row_t::Idle, new_animation_result, new_state,
                                            current_state, current_frames);
            new_state._current_hand_mapping = platform::input::input_hand_mapping_t::None;
          }
        }
      }
    }
  }

  // Sleep Mode
  if (current_config.enable_scheduled_sleep) {
    if (is_sleeping_time) {
      if (current_state.row_state == animation_state_row_t::Idle) {
        anim_bongocat_restart_animation(ctx, input, animation_state_row_t::Sleep, new_animation_result, new_state,
                                        current_state, current_frames);
        new_state._current_hand_mapping = platform::input::input_hand_mapping_t::None;
      } else {
        if constexpr (features::BongocatIdleAnimation) {
          if (current_state.row_state == animation_state_row_t::Sleep && conditions.continues_animation) {
            // loop sleep animation
            anim_bongocat_process_animation(ctx, input, new_animation_result, new_state, current_state, current_frames);
          }
        }
      }
    } else {
      if (current_state.row_state == animation_state_row_t::Sleep) {
        if (release_frame_for_non_idle) {
          // back to idle
          anim_bongocat_restart_animation(ctx, input, animation_state_row_t::Idle, new_animation_result, new_state,
                                          current_state, current_frames);
          new_state._current_hand_mapping = platform::input::input_hand_mapping_t::None;
        }
      }
    }
  } else {
    if (current_state.row_state == animation_state_row_t::Sleep) {
      if (release_frame_for_non_idle) {
        // back to idle
        anim_bongocat_restart_animation(ctx, input, animation_state_row_t::Idle, new_animation_result, new_state,
                                        current_state, current_frames);
        new_state._current_hand_mapping = platform::input::input_hand_mapping_t::None;
      }
    }
  }

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}

static anim_next_frame_result_t
anim_bongocat_key_pressed_next_frame(animation_thread_context_t& ctx, animation_state_t& state,
                                     [[maybe_unused]] const platform::input::input_context_t *input,
                                     [[maybe_unused]] const platform::update::update_context_t *upd,
                                     [[maybe_unused]] const platform::audio::audio_context_t *audio,
                                     const animation_trigger_t& trigger) {
  using namespace assets;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm);
  animation_shared_memory_t& anim_shm = *ctx.shm;
  // const auto* input_shm = input ? input->shm.ptr : BONGOCAT_NULLPTR;
  const auto current_state = state;
  const auto& current_animation_result = anim_shm.animation_player_result;
  [[maybe_unused]] const int anim_index = anim_shm.anim_index;
  // const platform::timestamp_ms_t last_key_pressed_timestamp = input_shm ? input_shm->last_key_pressed_timestamp :
  // platform::get_current_time_ms();
  assert(get_current_animation(ctx).type == animation_t::type_t::Bongocat);
  const auto& current_frames = get_current_animation(ctx).bongocat;

  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;
  if (input) {
    assert(input->shm != BONGOCAT_NULLPTR);
    new_state._current_hand_mapping = flag_add(new_state._current_hand_mapping, input->shm->pending_hand_mapping);
  }
  const auto reset_writing = [&] {
    if (input) {
      assert(input->shm != BONGOCAT_NULLPTR);
      switch (input->shm->pending_hand_mapping) {
      case platform::input::input_hand_mapping_t::None:
        break;
      case platform::input::input_hand_mapping_t::Left:
        return current_state._current_hand_mapping == platform::input::input_hand_mapping_t::Right;
      case platform::input::input_hand_mapping_t::Right:
        return current_state._current_hand_mapping == platform::input::input_hand_mapping_t::Left;
      case platform::input::input_hand_mapping_t::Both:
        return current_state._current_hand_mapping != platform::input::input_hand_mapping_t::Both;
      }
    }

    return false;
  }();

  const auto conditions =
      get_anim_conditions(ctx, input, upd, audio, current_state, anim_shm.evolution, trigger, current_config);

  /// @TODO: use state machine for animation (states)

  const auto release_frame_after_press = [&] {
    switch (current_state._current_hand_mapping) {
    case platform::input::input_hand_mapping_t::None:
      break;
    case platform::input::input_hand_mapping_t::Left:
      return conditions.left_release_frame_after_press;
    case platform::input::input_hand_mapping_t::Right:
      return conditions.right_release_frame_after_press;
    case platform::input::input_hand_mapping_t::Both:
      break;
    }
    return conditions.release_frame_after_press;
  }();
  const auto continue_writing = [&] {
    switch (current_state._current_hand_mapping) {
    case platform::input::input_hand_mapping_t::None:
      break;
    case platform::input::input_hand_mapping_t::Left:
      return conditions.left_continue_writing;
    case platform::input::input_hand_mapping_t::Right:
      return conditions.right_continue_writing;
    case platform::input::input_hand_mapping_t::Both:
      break;
    }
    return conditions.continue_writing;
  }();
  if constexpr (features::BongocatIdleAnimation) {
    if (conditions.is_writing && conditions.continues_animation) {
      if (release_frame_after_press && current_state.row_state == animation_state_row_t::Writing) {
        anim_bongocat_start_or_process_animation(ctx, input, animation_state_row_t::EndWriting, new_animation_result,
                                                 new_state, current_state, current_frames);
      } else if (release_frame_after_press && (current_state.row_state == animation_state_row_t::EndWriting ||
                                               current_state.row_state == animation_state_row_t::WakeUp)) {
        anim_bongocat_start_or_process_animation(ctx, input, animation_state_row_t::Idle,  // back to idle
                                                 new_animation_result, new_state, current_state, current_frames);
        new_state._current_hand_mapping = platform::input::input_hand_mapping_t::None;
      }
    }
  } else {
    if (conditions.is_writing) {
      if (continue_writing) {
        if (reset_writing) {
          // start writing with new hand positions
          anim_bongocat_restart_animation(ctx, input, animation_state_row_t::StartWriting, new_animation_result,
                                          new_state, current_state, current_frames);
        } else {
          // keep writing
          anim_bongocat_process_animation(ctx, input, new_animation_result, new_state, current_state, current_frames);
        }
      } else if (release_frame_after_press) {
        // back to idle
        anim_bongocat_restart_animation(ctx, input, animation_state_row_t::Idle, new_animation_result, new_state,
                                        current_state, current_frames);
        new_state._current_hand_mapping = platform::input::input_hand_mapping_t::None;
      }
    } else if (state.row_state == animation_state_row_t::WakeUp) {
      // back to idle
      anim_bongocat_restart_animation(ctx, input, animation_state_row_t::Idle, new_animation_result, new_state,
                                      current_state, current_frames);
      new_state._current_hand_mapping = platform::input::input_hand_mapping_t::None;
    }
  }

  // in Writing mode/start writing
  if (!conditions.is_writing) {
    if (conditions.is_idle_sleep) {
      // wake up
      anim_bongocat_restart_animation(ctx, input, animation_state_row_t::WakeUp, new_animation_result, new_state,
                                      current_state, current_frames);
      ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
      new_state._current_hand_mapping = platform::input::input_hand_mapping_t::None;
    } else if (state.row_state == animation_state_row_t::Idle || state.row_state == animation_state_row_t::Boring ||
               conditions.is_moving) {
      // start writing
      anim_bongocat_restart_animation(ctx, input, animation_state_row_t::StartWriting, new_animation_result, new_state,
                                      current_state, current_frames);
    }
  } else if (state.row_state == animation_state_row_t::StartWriting) {
    if (reset_writing) {
      // start writing with new hand positions
      anim_bongocat_restart_animation(ctx, input, animation_state_row_t::StartWriting, new_animation_result, new_state,
                                      current_state, current_frames);
    } else {
      // keep writing
      anim_bongocat_start_or_process_animation(ctx, input, animation_state_row_t::Writing, new_animation_result,
                                               new_state, current_state, current_frames);
    }
  }

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}
#endif

#ifdef FEATURE_ENABLE_DM_EMBEDDED_ASSETS
enum class anim_dm_process_animation_result_status_t : uint8_t {
  None,
  Started,
  Updated,
  End,
  Looped,
  NextAnimationStarted,
  SkipMovement,
  Moved,
  Stop
};
struct anim_dm_process_animation_result_t {
  animation_state_row_t row_state;
  anim_dm_process_animation_result_status_t status{anim_dm_process_animation_result_status_t::None};
};
static anim_dm_process_animation_result_t anim_dm_process_animation(animation_player_result_t& new_animation_result,
                                                                    animation_state_t& new_state,
                                                                    const animation_state_t& current_state,
                                                                    const dm_sprite_sheet_t& current_frames) {
  static_assert(MAX_ANIMATION_FRAMES > 0);
  static_assert(MAX_ANIMATION_FRAMES <= INT_MAX);

  anim_dm_process_animation_result_t ret{.row_state = new_state.row_state,
                                         .status = anim_dm_process_animation_result_status_t::Updated};
  // forward animation
  new_state.animations_index = current_state.animations_index + 1;
  if (new_state.animations_index > static_cast<int>(MAX_ANIMATION_FRAMES - 1)) {
    ret.status = anim_dm_process_animation_result_status_t::Looped;
    new_state.animations_index = 0;
  }
  /*
  // backwards animation
  else if (new_state.animations_index < 0) {
      ret = anim_bongocat_process_animation_result_t::End;
      new_state.animations_index = MAX_ANIMATION_FRAMES-1;
  }
  */
  switch (new_state.row_state) {
  case animation_state_row_t::Idle:
    new_animation_result.sprite_sheet_col = current_frames.animations.idle[new_state.animations_index];
    break;
  case animation_state_row_t::StartWriting:
  case animation_state_row_t::Writing:
  case animation_state_row_t::EndWriting:
    new_animation_result.sprite_sheet_col = current_frames.animations.writing[new_state.animations_index];
    break;
  case animation_state_row_t::Happy:
    new_animation_result.sprite_sheet_col = current_frames.animations.happy[new_state.animations_index];
    break;
  case animation_state_row_t::FallASleep:
    // not supported
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::FallASleepIdle:
    // not supported
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::Sleep:
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::IdleSleep:
    new_animation_result.sprite_sheet_col = current_frames.animations.idle_sleep[new_state.animations_index];
    break;
  case animation_state_row_t::WakeUp:
    new_animation_result.sprite_sheet_col = current_frames.animations.wake_up[new_state.animations_index];
    break;
  case animation_state_row_t::Boring:
    new_animation_result.sprite_sheet_col = current_frames.animations.boring[new_state.animations_index];
    break;
  case animation_state_row_t::Test:
    new_animation_result.sprite_sheet_col = current_frames.animations.writing[new_state.animations_index];
    break;
  case animation_state_row_t::StartWorking:
  case animation_state_row_t::Working:
  case animation_state_row_t::EndWorking:
    new_animation_result.sprite_sheet_col = current_frames.animations.working[new_state.animations_index];
    break;
  case animation_state_row_t::StartMoving:
  case animation_state_row_t::Moving:
  case animation_state_row_t::EndMoving:
    new_animation_result.sprite_sheet_col = current_frames.animations.moving[new_state.animations_index];
    break;
  case animation_state_row_t::StartRunning:
  case animation_state_row_t::Running:
  case animation_state_row_t::EndRunning:
    new_animation_result.sprite_sheet_col = current_frames.animations.running[new_state.animations_index];
    break;
  case animation_state_row_t::StartEvolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.working[new_state.animations_index];
    break;
  case animation_state_row_t::Evolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.idle[new_state.animations_index];
    break;
  case animation_state_row_t::AfterEvolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.happy[new_state.animations_index];
    break;
  }
  return ret;
}
static anim_dm_process_animation_result_t
anim_dm_restart_animation([[maybe_unused]] animation_thread_context_t& ctx, animation_state_row_t new_row_state,
                          animation_player_result_t& new_animation_result, animation_state_t& new_state,
                          [[maybe_unused]] const animation_state_t& current_state,
                          const dm_sprite_sheet_t& current_frames, const config::config_t& current_config) {
  using namespace assets;
  static_assert(MAX_ANIMATION_FRAMES > 0);
  static_assert(MAX_ANIMATION_FRAMES <= INT_MAX);

  new_state.row_state = new_row_state;
  new_animation_result.sprite_sheet_row = DM_SPRITE_SHEET_ROW;
  new_state.animations_index = 0;

  anim_dm_process_animation_result_t ret{.row_state = new_state.row_state,
                                         .status = anim_dm_process_animation_result_status_t::Started};
  switch (new_state.row_state) {
  case animation_state_row_t::Idle:
    new_animation_result.sprite_sheet_col = current_frames.animations.idle[new_state.animations_index];
    if (current_config.idle_frame >= 1) {
      new_animation_result.sprite_sheet_col = current_config.idle_frame;
    }
    break;
  case animation_state_row_t::StartWriting:
  case animation_state_row_t::Writing:
  case animation_state_row_t::EndWriting:
    new_animation_result.sprite_sheet_col = current_frames.animations.writing[new_state.animations_index];
    break;
  case animation_state_row_t::Happy:
    new_animation_result.sprite_sheet_col = current_frames.animations.happy[new_state.animations_index];
    break;
  case animation_state_row_t::FallASleep:
    // not supported
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::FallASleepIdle:
    // not supported
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::Sleep:
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::IdleSleep:
    new_animation_result.sprite_sheet_col = current_frames.animations.idle_sleep[new_state.animations_index];
    break;
  case animation_state_row_t::WakeUp:
    new_animation_result.sprite_sheet_col = current_frames.animations.wake_up[new_state.animations_index];
    break;
  case animation_state_row_t::Boring:
    new_animation_result.sprite_sheet_col = current_frames.animations.boring[new_state.animations_index];
    break;
  case animation_state_row_t::Test:
    new_animation_result.sprite_sheet_col = current_frames.animations.writing[new_state.animations_index];
    break;
  case animation_state_row_t::StartWorking:
  case animation_state_row_t::Working:
  case animation_state_row_t::EndWorking:
    new_animation_result.sprite_sheet_col = current_frames.animations.working[new_state.animations_index];
    break;
  case animation_state_row_t::StartMoving:
  case animation_state_row_t::Moving:
  case animation_state_row_t::EndMoving:
    new_animation_result.sprite_sheet_col = current_frames.animations.moving[new_state.animations_index];
    break;
  case animation_state_row_t::StartRunning:
  case animation_state_row_t::Running:
  case animation_state_row_t::EndRunning:
    new_animation_result.sprite_sheet_col = current_frames.animations.running[new_state.animations_index];
    break;
  case animation_state_row_t::StartEvolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.working[new_state.animations_index];
    break;
  case animation_state_row_t::Evolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.idle[new_state.animations_index];
    break;
  case animation_state_row_t::AfterEvolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.happy[new_state.animations_index];
    break;
  }
  return ret;
}
static anim_dm_process_animation_result_t
anim_dm_show_single_frame([[maybe_unused]] animation_thread_context_t& ctx, animation_state_row_t new_row_state,
                          animation_player_result_t& new_animation_result, animation_state_t& new_state,
                          [[maybe_unused]] const animation_state_t& current_state,
                          [[maybe_unused]] const dm_sprite_sheet_t& current_frames,
                          const config::config_t& current_config) {
  using namespace assets;
  static_assert(MAX_ANIMATION_FRAMES > 0);
  static_assert(MAX_ANIMATION_FRAMES <= INT_MAX);

  new_state.row_state = new_row_state;
  new_animation_result.sprite_sheet_row = DM_SPRITE_SHEET_ROW;
  new_state.animations_index = 0;

  anim_dm_process_animation_result_t ret{.row_state = new_state.row_state,
                                         .status = anim_dm_process_animation_result_status_t::Started};
  switch (new_state.row_state) {
  case animation_state_row_t::Idle:
    new_animation_result.sprite_sheet_col = DM_FRAME_IDLE1;
    if (current_config.idle_frame >= 1) {
      new_animation_result.sprite_sheet_col = current_config.idle_frame;
    }
    break;
  case animation_state_row_t::StartWriting:
  case animation_state_row_t::Writing:
  case animation_state_row_t::EndWriting:
    // toggle frame
    if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE1) {
      new_animation_result.sprite_sheet_col = DM_FRAME_IDLE2;
    } else if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE2) {
      new_animation_result.sprite_sheet_col = DM_FRAME_IDLE1;
    } else {
      new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? DM_FRAME_IDLE1 : DM_FRAME_IDLE2;
    }
    break;
  case animation_state_row_t::Happy:
    if (current_frames.frames.happy.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.happy.col;
    } else {
      // toggle frame
      if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE1) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE2;
      } else if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE2) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE1;
      } else {
        new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? DM_FRAME_IDLE1 : DM_FRAME_IDLE2;
      }
    }
    break;
  case animation_state_row_t::FallASleep:
  case animation_state_row_t::FallASleepIdle:
    // not fully supported
    if (current_frames.frames.sleep.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.sleep.col;
    } else if (current_frames.frames.down.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.down.col;
    } else {
      new_animation_result.sprite_sheet_col = DM_FRAME_IDLE1;
    }
    break;
  case animation_state_row_t::Sleep:
    if (current_frames.frames.sleep.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.sleep.col;
    } else if (current_frames.frames.down.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.down.col;
    } else {
      new_animation_result.sprite_sheet_col = DM_FRAME_IDLE1;
    }
    break;
  case animation_state_row_t::IdleSleep:
    if (current_frames.frames.down.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.down.col;
    } else {
      new_animation_result.sprite_sheet_col = DM_FRAME_IDLE1;
    }
    break;
  case animation_state_row_t::WakeUp:
    if (current_frames.frames.happy.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.happy.col;
    } else {
      new_animation_result.sprite_sheet_col = DM_FRAME_IDLE2;
    }
    break;
  case animation_state_row_t::Boring:
    if (current_frames.frames.sad.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.sad.col;
    } else if (current_frames.frames.angry.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.angry.col;
    } else if (current_frames.frames.down.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.down.col;
    } else {
      // toggle frame
      if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE1) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE2;
      } else if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE2) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE1;
      } else {
        new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? DM_FRAME_IDLE1 : DM_FRAME_IDLE2;
      }
    }
    break;
  case animation_state_row_t::Test:
    // toggle frame
    if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE1) {
      new_animation_result.sprite_sheet_col = DM_FRAME_IDLE2;
    } else if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE2) {
      new_animation_result.sprite_sheet_col = DM_FRAME_IDLE1;
    } else {
      new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? DM_FRAME_IDLE1 : DM_FRAME_IDLE2;
    }
    break;
  case animation_state_row_t::StartWorking:
  case animation_state_row_t::Working:
  case animation_state_row_t::EndWorking:
    if (current_frames.frames.attack_1.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.attack_1.col;
    } else if (current_frames.frames.angry.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.angry.col;
    } else {
      // toggle frame
      if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE1) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE2;
      } else if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE2) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE1;
      } else {
        new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? DM_FRAME_IDLE1 : DM_FRAME_IDLE2;
      }
    }
    break;
  case animation_state_row_t::StartMoving:
  case animation_state_row_t::Moving:
    if (current_frames.frames.movement_1.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.movement_1.col;
    } else {
      // toggle frame
      if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE1) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE2;
      } else if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE2) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE1;
      } else {
        new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? DM_FRAME_IDLE1 : DM_FRAME_IDLE2;
      }
    }
    break;
  case animation_state_row_t::EndMoving:
    if (current_frames.frames.movement_2.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.movement_2.col;
    } else {
      // toggle frame
      if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE1) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE2;
      } else if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE2) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE1;
      } else {
        new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? DM_FRAME_IDLE1 : DM_FRAME_IDLE2;
      }
    }
    break;
  case animation_state_row_t::StartRunning:
  case animation_state_row_t::Running:
    if (current_frames.frames.movement_1.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.movement_1.col;
    } else {
      // toggle frame
      if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE1) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE2;
      } else if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE2) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE1;
      } else {
        new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? DM_FRAME_IDLE1 : DM_FRAME_IDLE2;
      }
    }
    break;
  case animation_state_row_t::EndRunning:
    if (current_frames.frames.movement_2.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.movement_2.col;
    } else {
      // toggle frame
      if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE1) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE2;
      } else if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE2) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE1;
      } else {
        new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? DM_FRAME_IDLE1 : DM_FRAME_IDLE2;
      }
    }
    break;
  case animation_state_row_t::StartEvolution:
    if (current_frames.frames.attack_1.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.attack_1.col;
    } else if (current_frames.frames.angry.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.angry.col;
    } else {
      // toggle frame
      if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE1) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE2;
      } else if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE2) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE1;
      } else {
        new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? DM_FRAME_IDLE1 : DM_FRAME_IDLE2;
      }
    }
    break;
  case animation_state_row_t::Evolution:
    if (current_frames.frames.movement_1.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.movement_1.col;
    } else {
      // toggle frame
      if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE1) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE2;
      } else if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE2) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE1;
      } else {
        new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? DM_FRAME_IDLE1 : DM_FRAME_IDLE2;
      }
    }
    break;
  case animation_state_row_t::AfterEvolution:
    if (current_frames.frames.happy.valid) {
      new_animation_result.sprite_sheet_col = current_frames.frames.happy.col;
    } else {
      // toggle frame
      if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE1) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE2;
      } else if (new_animation_result.sprite_sheet_col == DM_FRAME_IDLE2) {
        new_animation_result.sprite_sheet_col = DM_FRAME_IDLE1;
      } else {
        new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? DM_FRAME_IDLE1 : DM_FRAME_IDLE2;
      }
    }
    break;
  }
  return ret;
}

static anim_dm_process_animation_result_t
anim_dm_start_or_process_animation(animation_thread_context_t& ctx, animation_state_row_t new_row_state,
                                   animation_player_result_t& new_animation_result, animation_state_t& new_state,
                                   const animation_state_t& current_state, const dm_sprite_sheet_t& current_frames,
                                   const config::config_t& current_config) {
  if (current_state.row_state != new_row_state) {
    auto result = anim_dm_process_animation(new_animation_result, new_state, current_state, current_frames);
    if (result.status == anim_dm_process_animation_result_status_t::End ||
        result.status == anim_dm_process_animation_result_status_t::Looped) {
      result = anim_dm_restart_animation(ctx, new_row_state, new_animation_result, new_state, current_state,
                                         current_frames, current_config);
      result.status = anim_dm_process_animation_result_status_t::NextAnimationStarted;
    }
    return result;
  }

  return anim_dm_restart_animation(ctx, new_row_state, new_animation_result, new_state, current_state, current_frames,
                                   current_config);
}

static anim_dm_process_animation_result_t
anim_dm_handle_movement(animation_thread_context_t& ctx, [[maybe_unused]] const platform::input::input_context_t *input,
                        [[maybe_unused]] const platform::update::update_context_t *upd,
                        [[maybe_unused]] const platform::audio::audio_context_t *audio,
                        animation_player_result_t& new_animation_result, animation_state_t& new_state,
                        const anim_handle_key_press_result_t& trigger_result, const animation_state_t& current_state,
                        const dm_sprite_sheet_t& current_frames, const config::config_t& current_config) {
  using namespace assets;

  assert(ctx.shm);
  animation_shared_memory_t& anim_shm = *ctx.shm;

  const auto conditions = get_anim_conditions(ctx, input, upd, audio, current_state, anim_shm.evolution,
                                              trigger_result.trigger, current_config);

  anim_dm_process_animation_result_t ret{.row_state = new_state.row_state,
                                         .status = anim_dm_process_animation_result_status_t::None};
  if (!conditions.is_writing && current_config.movement_speed > 0 && current_config.movement_radius > 0 &&
      current_config.fps > 0) {
    if (conditions.continues_animation || conditions.process_movement || conditions.process_movement_animation) {
      const float delta = 1.0f / static_cast<float>(current_config.fps);
      const auto delta_ms = static_cast<int32_t>(delta * 1000);
      const auto frame_height = current_config.cat_height;
      const auto frame_width =
          static_cast<int>(static_cast<float>(frame_height) * (static_cast<float>(current_frames.frame_width) /
                                                               static_cast<float>(current_frames.frame_height)));
      const auto fmovement_radius = static_cast<float>(current_config.movement_radius);

      assert(current_config.movement_radius > 0);
      float max_movement_offset_x_left = 0.0f;
      float max_movement_offset_x_right = 0.0f;
      float wall_distance = 0.0f;
      switch (current_config.cat_align) {
      case config::align_type_t::ALIGN_CENTER:
        // range: [-r, +r]
        max_movement_offset_x_left =
            -static_cast<float>(current_config.movement_radius) + static_cast<float>(frame_width) / 2.0f;
        max_movement_offset_x_right = static_cast<float>(current_config.movement_radius - frame_width);
        wall_distance = anim_shm.movement_offset_x / fmovement_radius;
        break;
      case config::align_type_t::ALIGN_LEFT:
        // range: [0, +2r]
        max_movement_offset_x_left = 0.0f;
        max_movement_offset_x_right =
            static_cast<float>(current_config.movement_radius) * 2.0f - static_cast<float>(frame_width);
        wall_distance = (anim_shm.movement_offset_x / (fmovement_radius * 2.0f)) * 2.0f - 1.0f;
        break;
      case config::align_type_t::ALIGN_RIGHT:
        // range: [-2r, 0]
        max_movement_offset_x_left =
            -(static_cast<float>(current_config.movement_radius) * 2.0f) + static_cast<float>(frame_width);
        max_movement_offset_x_right = 0.0f;
        wall_distance = (anim_shm.movement_offset_x / (fmovement_radius * 2.0f)) * 2.0f + 1.0f;  // normalize to -1 → 1
        break;
      }

      if (current_state.row_state == animation_state_row_t::Idle &&
          (current_state.anim_pause_after_movement_ms > 0 ||
           (ctx._rng.range(0, 100) <= CHANCE_FOR_SKIPPING_MOVEMENT_PERCENT))) {
        // skip movement
        new_state.anim_velocity = 0.0f;
        new_state.anim_distance = 0.0f;
        if (new_state.anim_pause_after_movement_ms > 0) {
          new_state.anim_pause_after_movement_ms -= delta_ms;
          if (new_state.anim_pause_after_movement_ms <= 0) {
            new_state.anim_pause_after_movement_ms = 0;
          }
        }
        ret.status = anim_dm_process_animation_result_status_t::SkipMovement;
      } else {
        // moving animation
        constexpr float DIR_EPSILON = 1e-3f;
        static_assert(MAX_DISTANCE_PER_MOVEMENT_PART > 0);
        const float movement_part = get_movement_part_from_radius(current_config.movement_radius);
        if (current_state.row_state == animation_state_row_t::Idle) {
          // start movement
          const auto min_movement =
              current_config.movement_radius <= SMALL_MAX_DISTANCE_PER_MOVEMENT_PART.max_distance
                  ? (fmovement_radius / movement_part / SMALL_MAX_DISTANCE_PER_MOVEMENT_PART.part) + 1
                  : (fmovement_radius / movement_part / movement_part) + 1;
          float max_move_distance = fmovement_radius / movement_part;
          max_move_distance = max_move_distance <= min_movement ? min_movement : max_move_distance;

          assert(max_move_distance >= 0);
          assert(min_movement >= 0);
          new_state.anim_distance = static_cast<float>(
              ctx._rng.range(static_cast<uint32_t>(min_movement), static_cast<uint32_t>(max_move_distance)));

          if (anim_shm.movement_offset_x >= max_movement_offset_x_right) {
            // run against wall, change direction
            anim_shm.anim_direction = -1.0;
            anim_shm.movement_offset_x = max_movement_offset_x_right;
          } else if (anim_shm.movement_offset_x <= max_movement_offset_x_left) {
            // run against wall, change direction
            anim_shm.anim_direction = 1.0;
            anim_shm.movement_offset_x = max_movement_offset_x_left;
          } else {
            float toward_wall_bias = fabs(wall_distance);
            toward_wall_bias = toward_wall_bias >= 1.0f ? 1.0f : toward_wall_bias;
            toward_wall_bias = toward_wall_bias <= 0.0f ? 0.0f : toward_wall_bias;

            const int flip_direction_chance =
                current_config.movement_radius <= SMALL_MAX_DISTANCE_PER_MOVEMENT_PART.max_distance
                    ? SMALL_FLIP_DIRECTION_NEAR_WALL_PERCENT
                    : FLIP_DIRECTION_NEAR_WALL_PERCENT;

            assert(toward_wall_bias >= 0.0f);
            // change direction: chance drops at center, changes falloff steeper near walls
            const auto dir_chance = static_cast<uint32_t>(static_cast<float>(100 - flip_direction_chance + 10) *
                                                          (1.0f - pow(toward_wall_bias, 1.5f)));

            if (fabs(new_state.anim_last_direction) >= DIR_EPSILON) {
              anim_shm.anim_direction = (ctx._rng.range(0, 100) < dir_chance) ? -new_state.anim_last_direction
                                                                              : new_state.anim_last_direction;
            } else if (fabs(anim_shm.anim_direction) < DIR_EPSILON) {
              // idle: choose random start direction
              anim_shm.anim_direction = (ctx._rng.range(0, 100) < dir_chance) ? 1.0f : -1.0f;
            } else {
              if (wall_distance > (100.0f / static_cast<float>(flip_direction_chance))) {
                anim_shm.anim_direction = (ctx._rng.range(0, 100) < dir_chance) ? -1.0f : 1.0f;
              } else if (wall_distance < -(100.0f / static_cast<float>(flip_direction_chance))) {
                anim_shm.anim_direction = (ctx._rng.range(0, 100) < dir_chance) ? 1.0f : -1.0f;
              } else {
                anim_shm.anim_direction =
                    (ctx._rng.range(0, 100) < dir_chance) ? anim_shm.anim_direction : -anim_shm.anim_direction;
              }
            }
          }
          // start moving animation
          new_state.anim_velocity = anim_shm.anim_direction * static_cast<float>(current_config.movement_speed);
          ret = anim_dm_restart_animation(ctx, animation_state_row_t::StartMoving, new_animation_result, new_state,
                                          current_state, current_frames, current_config);
        } else if (current_state.row_state == animation_state_row_t::StartMoving) {
          if (conditions.continues_animation) {
            ret = anim_dm_start_or_process_animation(ctx, animation_state_row_t::Moving,  // continue with moving
                                                     new_animation_result, new_state, current_state, current_frames,
                                                     current_config);
            ret.status = anim_dm_process_animation_result_status_t::Updated;
          } else if (conditions.process_movement_animation) {
            ret = anim_dm_restart_animation(ctx, animation_state_row_t::Moving, new_animation_result, new_state,
                                            current_state, current_frames, current_config);
            ret.status = anim_dm_process_animation_result_status_t::Updated;
          }
        } else if (current_state.row_state == animation_state_row_t::Moving) {
          if (conditions.process_movement) {
            ret = anim_dm_process_animation(new_animation_result, new_state, current_state, current_frames);
            ret.status = anim_dm_process_animation_result_status_t::Moved;

            new_state.anim_distance -= fabs(new_state.anim_velocity);
            anim_shm.movement_offset_x += new_state.anim_velocity;
            // clamp walking/movement area
            if (anim_shm.movement_offset_x > max_movement_offset_x_right) {
              anim_shm.movement_offset_x = max_movement_offset_x_right;
              ret = anim_dm_restart_animation(ctx, animation_state_row_t::EndMoving, new_animation_result, new_state,
                                              current_state, current_frames, current_config);
              ret.status = anim_dm_process_animation_result_status_t::Stop;
            } else if (anim_shm.movement_offset_x < max_movement_offset_x_left) {
              anim_shm.movement_offset_x = max_movement_offset_x_left;
              ret = anim_dm_restart_animation(ctx, animation_state_row_t::EndMoving, new_animation_result, new_state,
                                              current_state, current_frames, current_config);
              ret.status = anim_dm_process_animation_result_status_t::Stop;
            }

            if (new_state.anim_distance <= 0 ||
                (fabs(new_state.anim_distance) < DIR_EPSILON || fabs(new_state.anim_velocity) < DIR_EPSILON)) {
              ret = anim_dm_restart_animation(ctx, animation_state_row_t::EndMoving, new_animation_result, new_state,
                                              current_state, current_frames, current_config);
              ret.status = anim_dm_process_animation_result_status_t::Stop;
            }
          }
        } else if (current_state.row_state == animation_state_row_t::EndMoving) {
          if (conditions.continues_animation) {
            ret = anim_dm_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                                     current_state, current_frames, current_config);
          } else {
            ret = anim_dm_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                            current_state, current_frames, current_config);
          }
          new_state.anim_last_direction = anim_shm.anim_direction;
          new_state.anim_velocity = 0.0f;
          anim_shm.anim_direction = 0.0;
          if (ret.row_state == animation_state_row_t::Idle && new_state.anim_distance <= 0) {
            assert(current_config.animation_speed_ms >= 0);
            assert(movement_part >= 0);
            const auto min_wait = current_config.animation_speed_ms * (current_config.movement_wait_factor / 2);
            const auto max_wait = current_config.animation_speed_ms * current_config.movement_wait_factor;
            assert(min_wait >= 0);
            assert(max_wait >= 0);
            new_state.anim_pause_after_movement_ms =
                static_cast<int>(ctx._rng.range(static_cast<uint32_t>(min_wait), static_cast<uint32_t>(max_wait)));
            ret.status = anim_dm_process_animation_result_status_t::End;
          }
        }
      }
    }
  } else {
    // movement got disabled, back to idle
    if ((current_config.movement_speed <= 0 || current_config.movement_radius <= 0) && conditions.is_moving) {
      // back to idle
      ret = anim_dm_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                      current_frames, current_config);
      new_state.anim_velocity = 0.0f;
      ret.status = anim_dm_process_animation_result_status_t::Stop;
    }
  }

  return ret;
}

static anim_next_frame_result_t anim_dm_idle_next_frame(animation_thread_context_t& ctx,
                                                        [[maybe_unused]] const platform::input::input_context_t *input,
                                                        [[maybe_unused]] const platform::update::update_context_t *upd,
                                                        [[maybe_unused]] const platform::audio::audio_context_t *audio,
                                                        animation_state_t& state,
                                                        const anim_handle_key_press_result_t& trigger_result) {
  using namespace assets;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  const auto *input_shm = input ? input->shm.ptr : BONGOCAT_NULLPTR;
  const auto *update_shm = upd ? upd->shm.ptr : BONGOCAT_NULLPTR;
  // const auto *audio_shm = audio ? audio->shm.ptr : BONGOCAT_NULLPTR;
  auto& anim_shm = *ctx.shm;
  const auto current_state = state;
  const auto& current_animation_result = anim_shm.animation_player_result;
  [[maybe_unused]] const int anim_index = anim_shm.anim_index;
  const platform::timestamp_ms_t last_key_pressed_timestamp = get_last_activity_timestamp(input_shm, state);
  assert(get_current_animation(ctx).type == animation_t::type_t::Dm);
  const auto& current_frames = get_current_animation(ctx).dm;

  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;

  const auto conditions = get_anim_conditions(ctx, input, upd, audio, current_state, anim_shm.evolution,
                                              trigger_result.trigger, current_config);

  /// @TODO: make animation state machine ?

  if (!conditions.is_moving) {
    // Idle Animation
    const bool stop_writing = conditions.is_writing && conditions.release_frame_after_press;
    const bool stop_happy_kpm = current_state.row_state == animation_state_row_t::Happy &&
                                conditions.release_frame_after_press && !conditions.continues_animation;
    const bool stop_test_animation = conditions.trigger_test_animation &&
                                     current_state.row_state == animation_state_row_t::Test &&
                                     conditions.release_test_frame;
    const bool stop_dancing =
        (conditions.stop_dancing && conditions.process_idle_animation == process_idle_animation_t::Idle) ||
        (current_state.was_dancing && !conditions.is_dancing);
    const bool stop_happy_dancing = (current_state.row_state == animation_state_row_t::Happy &&
                                     conditions.release_frame_after_press && !conditions.continues_animation) ||
                                    (current_state.row_state == animation_state_row_t::Happy &&
                                     conditions.process_idle_animation == process_idle_animation_t::Dancing &&
                                     conditions.release_frame_for_non_idle && !conditions.continues_animation);
    if ((stop_writing || stop_test_animation || stop_happy_kpm || stop_dancing || stop_happy_dancing) &&
        !conditions.is_evolving) {
      // back to idle
      anim_dm_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                current_frames, current_config);
    } else {
      // Test Animation
      if (!conditions.any_key_pressed && conditions.trigger_test_animation &&
          current_state.row_state == animation_state_row_t::Test) {
        anim_dm_process_animation(new_animation_result, new_state, current_state, current_frames);
      } else {
        // continues animations
        if (current_state.row_state == animation_state_row_t::Idle) {
          // audio/dancing animation or idle animation
          // while dancing, only the dance frame time (one frame per beat) advances the animation
          const bool advance_idle_animation =
              conditions.is_dancing ? conditions.process_idle_animation == process_idle_animation_t::Dancing
                                    : (conditions.process_idle_animation == process_idle_animation_t::Idle ||
                                       conditions.continues_animation);
          if (advance_idle_animation) {
            // Idle Animation
            anim_dm_process_animation(new_animation_result, new_state, current_state, current_frames);
          }
        }
        // finish animations, back to idle
        if (current_state.row_state == animation_state_row_t::Happy) {
          if (conditions.release_frame_after_press) {
            if (conditions.continues_animation) {
              // finish last happy animation
              anim_dm_start_or_process_animation(ctx, animation_state_row_t::Idle,  // back to idle
                                                 new_animation_result, new_state, current_state, current_frames,
                                                 current_config);
            } else {
              if (conditions.release_frame_for_non_idle) {
                anim_dm_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                          current_state, current_frames, current_config);
              }
            }
          }
        }
        // Finish wakeup
        if (current_state.row_state == animation_state_row_t::WakeUp) {
          // back to idle
          if (conditions.continues_animation) {
            // end current sleep animation
            anim_dm_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                               current_state, current_frames, current_config);
          } else {
            if (conditions.release_frame_for_non_idle) {
              anim_dm_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                        current_state, current_frames, current_config);
            }
          }
        }
        // Finish Working
        if (current_state.row_state == animation_state_row_t::EndWorking &&
            (conditions.release_frame_after_update || conditions.release_frame_for_non_idle) &&
            (update_shm && !update_shm->cpu_active)) {
          if (conditions.continues_animation) {
            anim_dm_start_or_process_animation(ctx, animation_state_row_t::Idle,  // back to idle, when animation ended
                                               new_animation_result, new_state, current_state, current_frames,
                                               current_config);
          } else {
            if (conditions.release_frame_for_non_idle) {
              // back to idle
              anim_dm_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                        current_state, current_frames, current_config);
            }
          }
        } else if (conditions.is_working && current_state.row_state != animation_state_row_t::EndWorking &&
                   (update_shm && !update_shm->cpu_active)) {
          // Cancel Working
          if (conditions.continues_animation) {
            anim_dm_start_or_process_animation(ctx, animation_state_row_t::EndWorking, new_animation_result, new_state,
                                               current_state, current_frames, current_config);
          } else {
            if (conditions.release_frame_for_non_idle) {
              anim_dm_show_single_frame(ctx, animation_state_row_t::EndWorking, new_animation_result, new_state,
                                        current_state, current_frames, current_config);
            }
          }
        }
      }
    }
  }

  /*
  // Start Test animation
  if (!conditions.any_key_pressed && conditions.trigger_test_animation && current_state.row_state ==
  animation_state_row_t::Idle) { anim_dm_restart_animation(ctx, animation_state_row_t::Test, new_animation_result,
  new_state, current_state, current_frames, current_config); } else if (!conditions.any_key_pressed &&
  conditions.trigger_test_animation && current_state.row_state == animation_state_row_t::Test) {
      // loop test animation
      anim_dm_process_animation(new_animation_result, new_state, current_state, current_frames);
  }
  */

  // Move Animation
  anim_dm_handle_movement(ctx, input, upd, audio, new_animation_result, new_state, trigger_result, current_state,
                          current_frames, current_config);

  const bool is_sleeping_time = current_config.enable_scheduled_sleep && is_sleep_time(current_config);

  // Idle Sleep
  if (conditions.check_for_idle_sleep) {
    if (!is_sleeping_time) {
      const platform::timestamp_ms_t now = platform::get_current_time_ms();
      const platform::time_ms_t idle_sleep_timeout_ms = current_config.idle_sleep_timeout_sec * 1000L;
      assert(now >= last_key_pressed_timestamp);
      const auto sleep_timeout_by_latest_keypress_ms = now - last_key_pressed_timestamp;
      const auto sleep_timeout_by_awake_ms = now - ctx.shm->last_wakeup_timestamp;

      const bool start_boring =
          SLEEP_BORING_PART > 0 && sleep_timeout_by_latest_keypress_ms >= idle_sleep_timeout_ms / SLEEP_BORING_PART &&
          sleep_timeout_by_awake_ms >= idle_sleep_timeout_ms / SLEEP_BORING_PART && !conditions.is_dancing;
      if (current_state.row_state == animation_state_row_t::Idle) {
        // start boring animation
        if (start_boring && !current_state.show_boring_animation_once) {
          if (conditions.continues_animation) {
            anim_dm_restart_animation(ctx, animation_state_row_t::Boring, new_animation_result, new_state,
                                      current_state, current_frames, current_config);
          } else {
            anim_dm_show_single_frame(ctx, animation_state_row_t::Boring, new_animation_result, new_state,
                                      current_state, current_frames, current_config);
          }
          new_state.show_boring_animation_once = true;
          new_state.anim_last_direction = 0.0f;
        }
      } else if (current_state.row_state == animation_state_row_t::Boring) {
        if (conditions.continues_animation) {
          const auto animation_result = anim_dm_start_or_process_animation(
              ctx, animation_state_row_t::Idle,  // back to idle, when animation ended
              new_animation_result, new_state, current_state, current_frames, current_config);
          if (!start_boring && animation_result.row_state == animation_state_row_t::Idle) {
            new_state.show_boring_animation_once = false;
          }
        } else {
          if (!start_boring || (start_boring && current_state.show_boring_animation_once)) {
            if (conditions.release_frame_for_non_idle) {
              // back to idle
              anim_dm_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                        current_state, current_frames, current_config);
              if (!start_boring) {
                new_state.show_boring_animation_once = false;
              }
            }
          }
        }
      }

      // idle sleep
      const bool go_to_idle_sleep =
          !conditions.is_dancing && (sleep_timeout_by_latest_keypress_ms >= idle_sleep_timeout_ms &&
                                     sleep_timeout_by_awake_ms >= idle_sleep_timeout_ms);
      if (go_to_idle_sleep) {
        if (current_state.row_state == animation_state_row_t::Idle || conditions.is_moving) {
          if (conditions.continues_animation && conditions.is_moving) {
            anim_dm_start_or_process_animation(ctx, animation_state_row_t::Sleep,  // wait for moving to end
                                               new_animation_result, new_state, current_state, current_frames,
                                               current_config);
          } else {
            anim_dm_restart_animation(ctx, animation_state_row_t::IdleSleep, new_animation_result, new_state,
                                      current_state, current_frames, current_config);
          }
          new_state.anim_last_direction = 0.0f;
        } else if (current_state.row_state == animation_state_row_t::Sleep) {
          if (conditions.continues_animation) {
            // loop sleep animation
            anim_dm_process_animation(new_animation_result, new_state, current_state, current_frames);
          }
        }
      } else {
        if (current_state.row_state == animation_state_row_t::IdleSleep) {
          // wake up
          if (conditions.continues_animation) {
            // end current sleep animation
            const auto animation_result =
                anim_dm_start_or_process_animation(ctx, animation_state_row_t::WakeUp, new_animation_result, new_state,
                                                   current_state, current_frames, current_config);
            if (animation_result.row_state == animation_state_row_t::WakeUp) {
              new_state.show_boring_animation_once = false;
              ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
            }
          } else {
            if (conditions.release_frame_for_non_idle) {
              anim_dm_show_single_frame(ctx, animation_state_row_t::WakeUp, new_animation_result, new_state,
                                        current_state, current_frames, current_config);
              new_state.show_boring_animation_once = false;
              ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
            }
          }
        }
      }
    }
  }

  // Sleep Mode
  if (current_config.enable_scheduled_sleep) {
    if (is_sleeping_time) {
      if (new_state.row_state == animation_state_row_t::Idle) {
        anim_dm_restart_animation(ctx, animation_state_row_t::Sleep, new_animation_result, new_state, current_state,
                                  current_frames, current_config);
        new_state.anim_last_direction = 0.0f;
      } else if (state.row_state == animation_state_row_t::Sleep) {
        if (conditions.continues_animation) {
          anim_dm_process_animation(new_animation_result, new_state, current_state, current_frames);
        }
      }
    } else {
      if (current_state.row_state == animation_state_row_t::Sleep) {
        // wake up
        if (conditions.continues_animation) {
          // end current sleep animation
          const auto animation_result =
              anim_dm_start_or_process_animation(ctx, animation_state_row_t::WakeUp, new_animation_result, new_state,
                                                 current_state, current_frames, current_config);
          if (animation_result.row_state == animation_state_row_t::WakeUp) {
            new_state.show_boring_animation_once = false;
            ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
          }
        } else {
          if (conditions.release_frame_for_non_idle) {
            anim_dm_show_single_frame(ctx, animation_state_row_t::WakeUp, new_animation_result, new_state,
                                      current_state, current_frames, current_config);
            new_state.show_boring_animation_once = false;
            ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
          }
        }
      }
    }
  } else {
    if (current_state.row_state == animation_state_row_t::Sleep) {
      // wake up
      if (conditions.continues_animation) {
        // end current sleep animation
        const auto animation_result =
            anim_dm_start_or_process_animation(ctx, animation_state_row_t::WakeUp, new_animation_result, new_state,
                                               current_state, current_frames, current_config);
        if (animation_result.row_state == animation_state_row_t::WakeUp) {
          new_state.show_boring_animation_once = false;
          ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
        }
      } else {
        if (conditions.release_frame_for_non_idle) {
          anim_dm_show_single_frame(ctx, animation_state_row_t::WakeUp, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
          new_state.show_boring_animation_once = false;
          ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
        }
      }
    }
  }

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}

static anim_next_frame_result_t
anim_dm_key_pressed_next_frame(animation_thread_context_t& ctx,
                               [[maybe_unused]] const platform::input::input_context_t *input,
                               [[maybe_unused]] const platform::update::update_context_t *upd,
                               [[maybe_unused]] const platform::audio::audio_context_t *audio, animation_state_t& state,
                               const animation_trigger_t& trigger) {
  using namespace assets;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm);
  animation_shared_memory_t& anim_shm = *ctx.shm;
  const auto *input_shm = input ? input->shm.ptr : BONGOCAT_NULLPTR;
  // const auto* update_shm = upd ? upd->shm.ptr : BONGOCAT_NULLPTR;
  const auto current_state = state;
  const auto& current_animation_result = anim_shm.animation_player_result;
  [[maybe_unused]] const int anim_index = anim_shm.anim_index;
  assert(get_current_animation(ctx).type == animation_t::type_t::Dm);
  const auto& current_frames = get_current_animation(ctx).dm;

  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;

  const auto conditions =
      get_anim_conditions(ctx, input, upd, audio, current_state, anim_shm.evolution, trigger, current_config);

  bool show_happy = false;
  if (input_shm && input_shm->kpm > 0) {
    if (current_config.happy_kpm > 0 && input_shm->kpm >= current_config.happy_kpm) {
      show_happy = DM_HAPPY_CHANCE_PERCENT >= 100 || ctx._rng.range(0, 99) < DM_HAPPY_CHANCE_PERCENT;
    }
  }

  /// @TODO: use state machine for animation (states)

  if (show_happy && (conditions.is_writing || current_state.row_state == animation_state_row_t::Idle ||
                     current_state.row_state == animation_state_row_t::Boring)) {
    // show happy animation (KPM)
    anim_dm_restart_animation(ctx, animation_state_row_t::Happy, new_animation_result, new_state, current_state,
                              current_frames, current_config);
  } else if (conditions.is_writing || conditions.is_moving || current_state.row_state == animation_state_row_t::Idle ||
             current_state.row_state == animation_state_row_t::Boring) {
    const bool end_writing = !conditions.release_frame_after_press && conditions.is_writing;
    // in Writing mode/start writing
    if (!conditions.is_writing || conditions.is_moving) {
      anim_dm_restart_animation(ctx, animation_state_row_t::StartWriting, new_animation_result, new_state,
                                current_state, current_frames, current_config);
      new_state.show_boring_animation_once = false;
    } else {
      if (conditions.continues_animation) {
        // transition writing animations
        if (current_state.row_state == animation_state_row_t::StartWriting) {
          anim_dm_start_or_process_animation(ctx, animation_state_row_t::Writing, new_animation_result, new_state,
                                             current_state, current_frames, current_config);
        } else if (conditions.release_frame_after_press && current_state.row_state == animation_state_row_t::Writing) {
          anim_dm_start_or_process_animation(ctx, animation_state_row_t::EndWriting, new_animation_result, new_state,
                                             current_state, current_frames, current_config);
        } else if (conditions.release_frame_after_press &&
                   current_state.row_state == animation_state_row_t::EndWriting) {
          anim_dm_start_or_process_animation(ctx, animation_state_row_t::Idle,  // back to idle
                                             new_animation_result, new_state, current_state, current_frames,
                                             current_config);
        } else if (end_writing) {
          // keep writing
          anim_dm_process_animation(new_animation_result, new_state, current_state, current_frames);
        }
      } else {
        if (current_state.row_state == animation_state_row_t::StartWriting) {
          anim_dm_start_or_process_animation(ctx, animation_state_row_t::Writing, new_animation_result, new_state,
                                             current_state, current_frames, current_config);
        } else if (end_writing) {
          // back to idle
          anim_dm_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
        } else if (conditions.continue_writing) {
          // keep writing
          anim_dm_process_animation(new_animation_result, new_state, current_state, current_frames);
        }
      }
    }
  } else if (current_state.row_state == animation_state_row_t::Happy) {
    if (conditions.release_frame_after_press) {
      if (conditions.continues_animation) {
        // finish last happy animation
        anim_dm_start_or_process_animation(
            ctx,
            conditions.continue_writing ? animation_state_row_t::Writing : animation_state_row_t::Idle,  // back to idle
            new_animation_result, new_state, current_state, current_frames, current_config);
      } else {
        // back to idle
        anim_dm_restart_animation(
            ctx, conditions.continue_writing ? animation_state_row_t::Writing : animation_state_row_t::Idle,
            new_animation_result, new_state, current_state, current_frames, current_config);
      }
    } else {
      if (!conditions.continues_animation) {
        // back to idle
        anim_dm_restart_animation(
            ctx, conditions.continue_writing ? animation_state_row_t::Writing : animation_state_row_t::Idle,
            new_animation_result, new_state, current_state, current_frames, current_config);
      } else {
        // finish last happy animation
        anim_dm_start_or_process_animation(
            ctx,
            conditions.continue_writing ? animation_state_row_t::Writing : animation_state_row_t::Idle,  // back to idle
            new_animation_result, new_state, current_state, current_frames, current_config);
      }
    }
  } else if (state.row_state == animation_state_row_t::IdleSleep) {
    // wake up
    anim_dm_restart_animation(ctx, animation_state_row_t::WakeUp, new_animation_result, new_state, current_state,
                              current_frames, current_config);
    ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
  }

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}

static anim_next_frame_result_t
anim_dm_working_next_frame(animation_thread_context_t& ctx,
                           [[maybe_unused]] const platform::input::input_context_t *input,
                           [[maybe_unused]] const platform::update::update_context_t *upd,
                           [[maybe_unused]] const platform::audio::audio_context_t *audio, animation_state_t& state,
                           const animation_trigger_t& trigger) {
  using namespace assets;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm);
  animation_shared_memory_t& anim_shm = *ctx.shm;
  // const auto* input_shm = input ? input->shm.ptr : BONGOCAT_NULLPTR;
  const auto *update_shm = upd ? upd->shm.ptr : BONGOCAT_NULLPTR;
  const auto current_state = state;
  const auto& current_animation_result = anim_shm.animation_player_result;
  [[maybe_unused]] const int anim_index = anim_shm.anim_index;
  // const platform::timestamp_ms_t last_key_pressed_timestamp = input_shm ? input_shm->last_key_pressed_timestamp :
  // platform::get_current_time_ms();
  assert(get_current_animation(ctx).type == animation_t::type_t::Dm);
  const auto& current_frames = get_current_animation(ctx).dm;

  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;

  const auto conditions =
      get_anim_conditions(ctx, input, upd, audio, current_state, anim_shm.evolution, trigger, current_config);

  /// @TODO: use state machine for animation (states)

  if (conditions.process_working_animation) {
    // toggle frame, show attack animation
    const bool start_above_threshold = current_config.cpu_threshold >= platform::ENABLED_MIN_CPU_PERCENT &&
                                       (update_shm && update_shm->avg_cpu_usage >= current_config.cpu_threshold);
    const bool above_threshold = current_config.cpu_threshold >= platform::ENABLED_MIN_CPU_PERCENT &&
                                 (update_shm && (update_shm->avg_cpu_usage >= current_config.cpu_threshold ||
                                                 update_shm->max_cpu_usage >= current_config.cpu_threshold));
    const bool lower_threshold = current_config.cpu_threshold >= platform::ENABLED_MIN_CPU_PERCENT &&
                                 (update_shm && (update_shm->avg_cpu_usage < current_config.cpu_threshold &&
                                                 update_shm->max_cpu_usage < current_config.cpu_threshold));

    if (start_above_threshold && conditions.ready_to_work) {
      anim_dm_restart_animation(ctx, animation_state_row_t::StartWorking, new_animation_result, new_state,
                                current_state, current_frames, current_config);
      BONGOCAT_LOG_VERBOSE("Start Working: %d %d; %d%%", above_threshold, lower_threshold,
                           update_shm ? update_shm->avg_cpu_usage : 0.0);
    } else if (above_threshold) {
      if (conditions.is_working) {
        // continues animations
        if (conditions.continues_animation) {
          if (update_shm && update_shm->cpu_active && current_state.row_state == animation_state_row_t::StartWorking) {
            anim_dm_start_or_process_animation(ctx, animation_state_row_t::Working,  // continue working
                                               new_animation_result, new_state, current_state, current_frames,
                                               current_config);
          } else if (update_shm && !update_shm->cpu_active &&
                     (current_state.row_state == animation_state_row_t::StartWorking ||
                      state.row_state == animation_state_row_t::Working)) {
            // end working, cool down
            anim_dm_start_or_process_animation(ctx, animation_state_row_t::EndWorking, new_animation_result, new_state,
                                               current_state, current_frames, current_config);
          } else if (update_shm && !update_shm->cpu_active &&
                     current_state.row_state == animation_state_row_t::EndWorking) {
            // back to idle
            anim_dm_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                               current_state, current_frames, current_config);
          } else if (update_shm && update_shm->cpu_active &&
                     current_state.row_state == animation_state_row_t::Working) {
            // keep working
            anim_dm_process_animation(new_animation_result, new_state, current_state, current_frames);
          }
        } else {
          if (update_shm) {
            if (update_shm->cpu_active && current_state.row_state == animation_state_row_t::StartWorking) {
              anim_dm_show_single_frame(ctx, animation_state_row_t::Working, new_animation_result, new_state,
                                        current_state, current_frames, current_config);
            } else if (!update_shm->cpu_active && (current_state.row_state == animation_state_row_t::StartWorking ||
                                                   state.row_state == animation_state_row_t::Working)) {
              // end working
              anim_dm_show_single_frame(ctx, animation_state_row_t::EndWorking, new_animation_result, new_state,
                                        current_state, current_frames, current_config);
            } else if (!update_shm->cpu_active && current_state.row_state == animation_state_row_t::EndWorking) {
              // back to idle
              anim_dm_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                        current_state, current_frames, current_config);
            } else if (update_shm->cpu_active && current_state.row_state == animation_state_row_t::Working) {
              // keep working
              anim_dm_process_animation(new_animation_result, new_state, current_state, current_frames);
            }
          }
        }
      }
    } else if (lower_threshold) {
      // End Working
      if (conditions.is_working && current_state.row_state != animation_state_row_t::EndMoving) {
        if (conditions.continues_animation) {
          // end working, cool down
          anim_dm_start_or_process_animation(ctx, animation_state_row_t::EndWorking, new_animation_result, new_state,
                                             current_state, current_frames, current_config);
        } else {
          anim_dm_show_single_frame(ctx, animation_state_row_t::EndWorking, new_animation_result, new_state,
                                    current_state, current_frames, current_config);
        }
        BONGOCAT_LOG_VERBOSE("Stop Working: %d %d; %d%%", above_threshold, lower_threshold,
                             update_shm ? update_shm->avg_cpu_usage : 0.0);
      }
    } else {
      // Cancel Working
      if (conditions.is_working && current_state.row_state != animation_state_row_t::EndWorking &&
          (update_shm && !update_shm->cpu_active)) {
        if (conditions.continues_animation) {
          // back to idle
          anim_dm_start_or_process_animation(ctx, animation_state_row_t::EndWorking, new_animation_result, new_state,
                                             current_state, current_frames, current_config);
        } else {
          anim_dm_show_single_frame(ctx, animation_state_row_t::EndMoving, new_animation_result, new_state,
                                    current_state, current_frames, current_config);
        }
        BONGOCAT_LOG_VERBOSE("Stop Working: %d %d; %d%%", above_threshold, lower_threshold,
                             update_shm ? update_shm->avg_cpu_usage : 0.0);
      }
    }
  }

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}

static anim_next_frame_result_t anim_dm_evolving_next_frame(animation_context_t& animation_ctx,
                                                            animation_state_t& state,
                                                            const animation_trigger_t& trigger) {
  using namespace assets;

  assert(animation_ctx._input != BONGOCAT_NULLPTR);
  assert(animation_ctx._update != BONGOCAT_NULLPTR);
  animation_thread_context_t& ctx = animation_ctx.thread_context;
  [[maybe_unused]] const platform::input::input_context_t *input = animation_ctx._input;
  [[maybe_unused]] const platform::update::update_context_t *upd = animation_ctx._update;
  [[maybe_unused]] const platform::audio::audio_context_t *audio = animation_ctx._audio;
  auto& anim_shm = *ctx.shm;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm);
  // const auto* input_shm = input ? input->shm.ptr : BONGOCAT_NULLPTR;
  // const auto* update_shm = upd ? upd->shm.ptr : BONGOCAT_NULLPTR;
  const auto current_state = state;
  const auto& current_animation_result = anim_shm.animation_player_result;
  [[maybe_unused]] const int anim_index = anim_shm.anim_index;
  // const platform::timestamp_ms_t last_key_pressed_timestamp = input_shm ? input_shm->last_key_pressed_timestamp :
  // platform::get_current_time_ms();
  assert(get_current_animation(ctx).type == animation_t::type_t::Dm);
  const auto& current_frames = get_current_animation(ctx).dm;
  auto& evol = anim_shm.evolution;

  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;

  const auto conditions = get_anim_conditions(ctx, input, upd, audio, current_state, evol, trigger, current_config);

  /// @TODO: use state machine for animation (states)

  // evolving
  if (current_state.swap_animation_done) {
    anim_dm_restart_animation(ctx, animation_state_row_t::Evolution, new_animation_result, new_state, current_state,
                              current_frames, current_config);
    new_state.swap_animation_done = false;
    BONGOCAT_LOG_VERBOSE("After Evolving");
  } else if (!conditions.is_evolving && conditions.start_evolving) {
    anim_dm_restart_animation(ctx, animation_state_row_t::StartEvolution, new_animation_result, new_state,
                              current_state, current_frames, current_config);
    BONGOCAT_LOG_VERBOSE("Start Evolving");
  } else if (conditions.is_evolving) {
    // continues animations
    if (conditions.process_evolving_animation && !evol._swap_animation) {
      if (current_state.row_state == animation_state_row_t::StartEvolution) {
        const auto animation_result =
            anim_dm_start_or_process_animation(ctx, animation_state_row_t::Evolution, new_animation_result, new_state,
                                               current_state, current_frames, current_config);
        if (animation_result.row_state == animation_state_row_t::Evolution) {
          if (evol._evolution_pending_animation_index >= 0) {
            evol._swap_animation = true;
            trigger_reload_animation(animation_ctx);
          }
        }
      } else if (state.row_state == animation_state_row_t::Evolution) {
        // end evol, cool down
        anim_dm_start_or_process_animation(ctx, animation_state_row_t::AfterEvolution, new_animation_result, new_state,
                                           current_state, current_frames, current_config);
      } else if (current_state.row_state == animation_state_row_t::AfterEvolution) {
        // back to idle
        anim_dm_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                           current_state, current_frames, current_config);
      }
    }
  }

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}
static anim_next_frame_result_t anim_dm_audio_peak_next_frame(animation_thread_context_t& ctx,
                                                              animation_state_t& state) {
  using namespace assets;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm);
  animation_shared_memory_t& anim_shm = *ctx.shm;
  assert(get_current_animation(ctx).type == animation_t::type_t::Dm);
  const auto& current_frames = get_current_animation(ctx).dm;
  // only start happy from idle (don't interrupt writing, working, sleeping, evolving, ...)
  if (!current_frames.frames.happy.valid || state.row_state != animation_state_row_t::Idle) {
    return {};
  }

  const auto current_state = state;
  const auto& current_animation_result = anim_shm.animation_player_result;
  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;
  anim_dm_restart_animation(ctx, animation_state_row_t::Happy, new_animation_result, new_state, current_state,
                            current_frames, current_config);

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}
#endif

#ifdef FEATURE_PKMN_EMBEDDED_ASSETS
enum class anim_pkmn_process_animation_result_status_t : uint8_t {
  None,
  Started,
  Updated,
  End,
  Looped,
  NextAnimationStarted
};
struct anim_pkmn_process_animation_result_t {
  animation_state_row_t row_state;
  anim_pkmn_process_animation_result_status_t status{anim_pkmn_process_animation_result_status_t::None};
};
static anim_pkmn_process_animation_result_t anim_pkmn_process_animation(animation_player_result_t& new_animation_result,
                                                                        animation_state_t& new_state,
                                                                        const animation_state_t& current_state,
                                                                        const pkmn_sprite_sheet_t& current_frames) {
  static_assert(MAX_ANIMATION_FRAMES > 0);
  static_assert(MAX_ANIMATION_FRAMES <= INT_MAX);

  anim_pkmn_process_animation_result_t ret{.row_state = new_state.row_state,
                                           .status = anim_pkmn_process_animation_result_status_t::Updated};
  // forward animation
  new_state.animations_index = current_state.animations_index + 1;
  if (new_state.animations_index > static_cast<int>(MAX_ANIMATION_FRAMES - 1)) {
    ret.status = anim_pkmn_process_animation_result_status_t::Looped;
    new_state.animations_index = 0;
  }
  /*
  // backwards animation
  else if (new_state.animations_index < 0) {
      ret = anim_bongocat_process_animation_result_t::End;
      new_state.animations_index = MAX_ANIMATION_FRAMES-1;
  }
  */
  switch (new_state.row_state) {
  case animation_state_row_t::Idle:
    new_animation_result.sprite_sheet_col = current_frames.animations.idle[new_state.animations_index];
    break;
  case animation_state_row_t::StartWriting:
  case animation_state_row_t::Writing:
  case animation_state_row_t::EndWriting:
    new_animation_result.sprite_sheet_col = current_frames.animations.writing[new_state.animations_index];
    break;
  case animation_state_row_t::Happy:
    new_animation_result.sprite_sheet_col = current_frames.animations.happy[new_state.animations_index];
    break;
  case animation_state_row_t::FallASleep:
    // not supported
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::FallASleepIdle:
    // not supported
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::Sleep:
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::IdleSleep:
    new_animation_result.sprite_sheet_col = current_frames.animations.idle_sleep[new_state.animations_index];
    break;
  case animation_state_row_t::WakeUp:
    new_animation_result.sprite_sheet_col = current_frames.animations.wake_up[new_state.animations_index];
    break;
  case animation_state_row_t::Boring:
    new_animation_result.sprite_sheet_col = current_frames.animations.boring[new_state.animations_index];
    break;
  case animation_state_row_t::Test:
    new_animation_result.sprite_sheet_col = current_frames.animations.writing[new_state.animations_index];
    break;
  case animation_state_row_t::StartWorking:
  case animation_state_row_t::Working:
  case animation_state_row_t::EndWorking:
    new_animation_result.sprite_sheet_col = current_frames.animations.working[new_state.animations_index];
    break;
  case animation_state_row_t::StartMoving:
  case animation_state_row_t::Moving:
  case animation_state_row_t::EndMoving:
    new_animation_result.sprite_sheet_col = current_frames.animations.moving[new_state.animations_index];
    break;
  case animation_state_row_t::StartRunning:
  case animation_state_row_t::Running:
  case animation_state_row_t::EndRunning:
    new_animation_result.sprite_sheet_col = current_frames.animations.running[new_state.animations_index];
    break;
  case animation_state_row_t::StartEvolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.working[new_state.animations_index];
    break;
  case animation_state_row_t::Evolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.idle[new_state.animations_index];
    break;
  case animation_state_row_t::AfterEvolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.happy[new_state.animations_index];
    break;
  }
  return ret;
}
static anim_pkmn_process_animation_result_t
anim_pkmn_restart_animation([[maybe_unused]] animation_thread_context_t& ctx, animation_state_row_t new_row_state,
                            animation_player_result_t& new_animation_result, animation_state_t& new_state,
                            [[maybe_unused]] const animation_state_t& current_state,
                            const pkmn_sprite_sheet_t& current_frames, const config::config_t& current_config) {
  using namespace assets;
  static_assert(MAX_ANIMATION_FRAMES > 0);
  static_assert(MAX_ANIMATION_FRAMES <= INT_MAX);

  new_state.row_state = new_row_state;
  new_animation_result.sprite_sheet_row = DM_SPRITE_SHEET_ROW;
  new_state.animations_index = 0;

  anim_pkmn_process_animation_result_t ret{.row_state = new_state.row_state,
                                           .status = anim_pkmn_process_animation_result_status_t::Started};
  switch (new_state.row_state) {
  case animation_state_row_t::Idle:
    new_animation_result.sprite_sheet_col = current_frames.animations.idle[new_state.animations_index];
    if (current_config.idle_frame >= 1) {
      new_animation_result.sprite_sheet_col = current_config.idle_frame;
    }
    break;
  case animation_state_row_t::StartWriting:
  case animation_state_row_t::Writing:
  case animation_state_row_t::EndWriting:
    new_animation_result.sprite_sheet_col = current_frames.animations.writing[new_state.animations_index];
    break;
  case animation_state_row_t::Happy:
    new_animation_result.sprite_sheet_col = current_frames.animations.happy[new_state.animations_index];
    break;
  case animation_state_row_t::FallASleep:
    // not supported
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::FallASleepIdle:
    // not supported
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::Sleep:
    new_animation_result.sprite_sheet_col = current_frames.animations.sleep[new_state.animations_index];
    break;
  case animation_state_row_t::IdleSleep:
    new_animation_result.sprite_sheet_col = current_frames.animations.idle_sleep[new_state.animations_index];
    break;
  case animation_state_row_t::WakeUp:
    new_animation_result.sprite_sheet_col = current_frames.animations.wake_up[new_state.animations_index];
    break;
  case animation_state_row_t::Boring:
    new_animation_result.sprite_sheet_col = current_frames.animations.boring[new_state.animations_index];
    break;
  case animation_state_row_t::Test:
    new_animation_result.sprite_sheet_col = current_frames.animations.writing[new_state.animations_index];
    break;
  case animation_state_row_t::StartWorking:
  case animation_state_row_t::Working:
  case animation_state_row_t::EndWorking:
    new_animation_result.sprite_sheet_col = current_frames.animations.working[new_state.animations_index];
    break;
  case animation_state_row_t::StartMoving:
  case animation_state_row_t::Moving:
  case animation_state_row_t::EndMoving:
    new_animation_result.sprite_sheet_col = current_frames.animations.moving[new_state.animations_index];
    break;
  case animation_state_row_t::StartRunning:
  case animation_state_row_t::Running:
  case animation_state_row_t::EndRunning:
    new_animation_result.sprite_sheet_col = current_frames.animations.running[new_state.animations_index];
    break;
  case animation_state_row_t::StartEvolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.working[new_state.animations_index];
    break;
  case animation_state_row_t::Evolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.idle[new_state.animations_index];
    break;
  case animation_state_row_t::AfterEvolution:
    new_animation_result.sprite_sheet_col = current_frames.animations.happy[new_state.animations_index];
    break;
  }
  return ret;
}

static anim_pkmn_process_animation_result_t
anim_pkmn_show_single_frame([[maybe_unused]] animation_thread_context_t& ctx, animation_state_row_t new_row_state,
                            animation_player_result_t& new_animation_result, animation_state_t& new_state,
                            [[maybe_unused]] const animation_state_t& current_state,
                            [[maybe_unused]] const pkmn_sprite_sheet_t& current_frames,
                            const config::config_t& current_config) {
  using namespace assets;
  static_assert(MAX_ANIMATION_FRAMES > 0);
  static_assert(MAX_ANIMATION_FRAMES <= INT_MAX);

  new_state.row_state = new_row_state;
  new_animation_result.sprite_sheet_row = PKMN_SPRITE_SHEET_ROW;
  new_state.animations_index = 0;

  anim_pkmn_process_animation_result_t ret{.row_state = new_state.row_state,
                                           .status = anim_pkmn_process_animation_result_status_t::Started};
  switch (new_state.row_state) {
  case animation_state_row_t::Idle:
    new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE1;
    if (current_config.idle_frame >= 1) {
      new_animation_result.sprite_sheet_col = current_config.idle_frame;
    }
    break;
  case animation_state_row_t::StartWriting:
  case animation_state_row_t::Writing:
  case animation_state_row_t::EndWriting:
    // toggle frame
    if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE1) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE2;
    } else if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE2) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE1;
    } else {
      new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? PKMN_FRAME_IDLE1 : PKMN_FRAME_IDLE2;
    }
    break;
  case animation_state_row_t::Happy:
    // toggle frame
    if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE1) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE2;
    } else if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE2) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE1;
    } else {
      new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? PKMN_FRAME_IDLE1 : PKMN_FRAME_IDLE2;
    }
    break;
  case animation_state_row_t::FallASleep:
  case animation_state_row_t::FallASleepIdle:
    // not fully supported
    new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE1;
    break;
  case animation_state_row_t::Sleep:
    new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE1;
    break;
  case animation_state_row_t::IdleSleep:
    new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE1;
    break;
  case animation_state_row_t::WakeUp:
    new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE2;
    break;
  case animation_state_row_t::Boring:
    // toggle frame
    if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE1) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE2;
    } else if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE2) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE1;
    } else {
      new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? PKMN_FRAME_IDLE1 : PKMN_FRAME_IDLE2;
    }
    break;
  case animation_state_row_t::Test:
    // toggle frame
    if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE1) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE2;
    } else if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE2) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE1;
    } else {
      new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? PKMN_FRAME_IDLE1 : PKMN_FRAME_IDLE2;
    }
    break;
  case animation_state_row_t::StartWorking:
  case animation_state_row_t::Working:
  case animation_state_row_t::EndWorking:
    // toggle frame
    if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE1) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE2;
    } else if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE2) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE1;
    } else {
      new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? PKMN_FRAME_IDLE1 : PKMN_FRAME_IDLE2;
    }
    break;
  case animation_state_row_t::StartMoving:
  case animation_state_row_t::Moving:
    // toggle frame
    if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE1) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE2;
    } else if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE2) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE1;
    } else {
      new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? PKMN_FRAME_IDLE1 : PKMN_FRAME_IDLE2;
    }
    break;
  case animation_state_row_t::EndMoving:
    // toggle frame
    if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE1) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE2;
    } else if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE2) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE1;
    } else {
      new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? PKMN_FRAME_IDLE1 : PKMN_FRAME_IDLE2;
    }
    break;
  case animation_state_row_t::StartRunning:
  case animation_state_row_t::Running:
    // toggle frame
    if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE1) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE2;
    } else if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE2) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE1;
    } else {
      new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? PKMN_FRAME_IDLE1 : PKMN_FRAME_IDLE2;
    }
    break;
  case animation_state_row_t::EndRunning:
    // toggle frame
    if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE1) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE2;
    } else if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE2) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE1;
    } else {
      new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? PKMN_FRAME_IDLE1 : PKMN_FRAME_IDLE2;
    }
    break;
  case animation_state_row_t::StartEvolution:
    // toggle frame
    if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE1) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE2;
    } else if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE2) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE1;
    } else {
      new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? PKMN_FRAME_IDLE1 : PKMN_FRAME_IDLE2;
    }
    break;
  case animation_state_row_t::Evolution:
    // toggle frame
    if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE1) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE2;
    } else if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE2) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE1;
    } else {
      new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? PKMN_FRAME_IDLE1 : PKMN_FRAME_IDLE2;
    }
    break;
  case animation_state_row_t::AfterEvolution:
    // toggle frame
    if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE1) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE2;
    } else if (new_animation_result.sprite_sheet_col == PKMN_FRAME_IDLE2) {
      new_animation_result.sprite_sheet_col = PKMN_FRAME_IDLE1;
    } else {
      new_animation_result.sprite_sheet_col = ctx._rng.range(0, 100) <= 50 ? PKMN_FRAME_IDLE1 : PKMN_FRAME_IDLE2;
    }
    break;
  }
  return ret;
}

static anim_pkmn_process_animation_result_t
anim_pkmn_start_or_process_animation(animation_thread_context_t& ctx, animation_state_row_t new_row_state,
                                     animation_player_result_t& new_animation_result, animation_state_t& new_state,
                                     const animation_state_t& current_state, const pkmn_sprite_sheet_t& current_frames,
                                     const config::config_t& current_config) {
  if (current_state.row_state != new_row_state) {
    auto result = anim_pkmn_process_animation(new_animation_result, new_state, current_state, current_frames);
    if (result.status == anim_pkmn_process_animation_result_status_t::End ||
        result.status == anim_pkmn_process_animation_result_status_t::Looped) {
      result = anim_pkmn_restart_animation(ctx, new_row_state, new_animation_result, new_state, current_state,
                                           current_frames, current_config);
      result.status = anim_pkmn_process_animation_result_status_t::NextAnimationStarted;
    }
    return result;
  }

  return anim_pkmn_restart_animation(ctx, new_row_state, new_animation_result, new_state, current_state, current_frames,
                                     current_config);
}

static anim_next_frame_result_t
anim_pkmn_idle_next_frame(animation_thread_context_t& ctx,
                          [[maybe_unused]] const platform::input::input_context_t *input,
                          [[maybe_unused]] const platform::update::update_context_t *upd,
                          [[maybe_unused]] const platform::audio::audio_context_t *audio, animation_state_t& state,
                          const anim_handle_key_press_result_t& trigger_result) {
  using namespace assets;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm != BONGOCAT_NULLPTR);
  auto& anim_shm = *ctx.shm;
  const auto *input_shm = input ? input->shm.ptr : BONGOCAT_NULLPTR;
  const auto *update_shm = upd ? upd->shm.ptr : BONGOCAT_NULLPTR;
  const auto current_state = state;
  const auto& current_animation_result = anim_shm.animation_player_result;
  [[maybe_unused]] const int anim_index = anim_shm.anim_index;
  const platform::timestamp_ms_t last_key_pressed_timestamp = get_last_activity_timestamp(input_shm, state);
  assert(get_current_animation(ctx).type == animation_t::type_t::Pkmn);
  const auto& current_frames = get_current_animation(ctx).pkmn;

  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;

  const auto conditions = get_anim_conditions(ctx, input, upd, audio, current_state, anim_shm.evolution,
                                              trigger_result.trigger, current_config);

  /// @TODO: make animation state machine ?

  if (!conditions.is_moving) {
    // Idle Animation
    const bool stop_writing = conditions.is_writing && conditions.release_frame_after_press;
    const bool stop_happy_kpm = current_state.row_state == animation_state_row_t::Happy &&
                                conditions.release_frame_after_press && !conditions.continues_animation;
    const bool stop_test_animation = conditions.trigger_test_animation &&
                                     current_state.row_state == animation_state_row_t::Test &&
                                     conditions.release_test_frame;
    const bool stop_dancing =
        (conditions.stop_dancing && conditions.process_idle_animation == process_idle_animation_t::Idle) ||
        (current_state.was_dancing && !conditions.is_dancing);
    const bool stop_happy_dancing = (current_state.row_state == animation_state_row_t::Happy &&
                                     conditions.release_frame_after_press && !conditions.continues_animation) ||
                                    (current_state.row_state == animation_state_row_t::Happy &&
                                     conditions.process_idle_animation == process_idle_animation_t::Dancing &&
                                     conditions.release_frame_for_non_idle && !conditions.continues_animation);
    if ((stop_writing || stop_test_animation || stop_happy_kpm || stop_dancing || stop_happy_dancing) &&
        !conditions.is_evolving) {
      // back to idle
      anim_pkmn_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                  current_frames, current_config);
    } else {
      // Test Animation
      if (!conditions.any_key_pressed && conditions.trigger_test_animation &&
          current_state.row_state == animation_state_row_t::Test) {
        anim_pkmn_process_animation(new_animation_result, new_state, current_state, current_frames);
      } else {
        // continues animations
        if (current_state.row_state == animation_state_row_t::Idle) {
          // audio/dancing animation or idle animation
          // while dancing, only the dance frame time (one frame per beat) advances the animation
          const bool advance_idle_animation =
              conditions.is_dancing ? conditions.process_idle_animation == process_idle_animation_t::Dancing
                                    : (conditions.process_idle_animation == process_idle_animation_t::Idle ||
                                       conditions.continues_animation);
          if (advance_idle_animation) {
            // Idle Animation
            anim_pkmn_process_animation(new_animation_result, new_state, current_state, current_frames);
          }
        }
        // finish animations, back to idle
        if (current_state.row_state == animation_state_row_t::Happy) {
          if (conditions.release_frame_after_press) {
            if (conditions.continues_animation) {
              // finish last happy animation
              anim_pkmn_start_or_process_animation(ctx, animation_state_row_t::Idle,  // back to idle
                                                   new_animation_result, new_state, current_state, current_frames,
                                                   current_config);
            } else {
              if (conditions.release_frame_for_non_idle) {
                anim_pkmn_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                            current_state, current_frames, current_config);
              }
            }
          }
        }
        // Finish wakeup
        if (current_state.row_state == animation_state_row_t::WakeUp) {
          // back to idle
          if (conditions.continues_animation) {
            // end current sleep animation
            anim_pkmn_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                                 current_state, current_frames, current_config);
          } else {
            if (conditions.release_frame_for_non_idle) {
              anim_pkmn_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                          current_state, current_frames, current_config);
            }
          }
        }
        // Finish Working
        if (current_state.row_state == animation_state_row_t::EndWorking &&
            (conditions.release_frame_after_update || conditions.release_frame_for_non_idle) &&
            (update_shm && !update_shm->cpu_active)) {
          if (conditions.continues_animation) {
            anim_pkmn_start_or_process_animation(
                ctx, animation_state_row_t::Idle,  // back to idle, when animation ended
                new_animation_result, new_state, current_state, current_frames, current_config);
          } else {
            if (conditions.release_frame_for_non_idle) {
              // back to idle
              anim_pkmn_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                          current_state, current_frames, current_config);
            }
          }
        } else if (conditions.is_working && current_state.row_state != animation_state_row_t::EndWorking &&
                   (update_shm && !update_shm->cpu_active)) {
          // Cancel Working
          if (conditions.continues_animation) {
            anim_pkmn_start_or_process_animation(ctx, animation_state_row_t::EndWorking, new_animation_result,
                                                 new_state, current_state, current_frames, current_config);
          } else {
            if (conditions.release_frame_for_non_idle) {
              anim_pkmn_show_single_frame(ctx, animation_state_row_t::EndWorking, new_animation_result, new_state,
                                          current_state, current_frames, current_config);
            }
          }
        }
      }
    }
  }

  /*
  // Start Test animation
  if (!conditions.any_key_pressed && conditions.trigger_test_animation && current_state.row_state ==
  animation_state_row_t::Idle) { anim_dm_restart_animation(ctx, animation_state_row_t::Test, new_animation_result,
  new_state, current_state, current_frames, current_config); } else if (!conditions.any_key_pressed &&
  conditions.trigger_test_animation && current_state.row_state == animation_state_row_t::Test) {
      // loop test animation
      anim_dm_process_animation(new_animation_result, new_state, current_state, current_frames);
  }
  */

  // Move Animation
  // @TODO: pkmn movement handling

  const bool is_sleeping_time = current_config.enable_scheduled_sleep && is_sleep_time(current_config);

  // Idle Sleep
  if (conditions.check_for_idle_sleep) {
    if (!is_sleeping_time) {
      const platform::timestamp_ms_t now = platform::get_current_time_ms();
      const platform::time_ms_t idle_sleep_timeout_ms = current_config.idle_sleep_timeout_sec * 1000L;
      assert(now >= last_key_pressed_timestamp);
      const auto sleep_timeout_by_latest_keypress_ms = now - last_key_pressed_timestamp;
      const auto sleep_timeout_by_awake_ms = now - ctx.shm->last_wakeup_timestamp;

      const bool start_boring =
          SLEEP_BORING_PART > 0 && sleep_timeout_by_latest_keypress_ms >= idle_sleep_timeout_ms / SLEEP_BORING_PART &&
          sleep_timeout_by_awake_ms >= idle_sleep_timeout_ms / SLEEP_BORING_PART && !conditions.is_dancing;
      if (current_state.row_state == animation_state_row_t::Idle) {
        // start boring animation
        if (start_boring && !current_state.show_boring_animation_once) {
          if (conditions.continues_animation) {
            anim_pkmn_restart_animation(ctx, animation_state_row_t::Boring, new_animation_result, new_state,
                                        current_state, current_frames, current_config);
          } else {
            anim_pkmn_show_single_frame(ctx, animation_state_row_t::Boring, new_animation_result, new_state,
                                        current_state, current_frames, current_config);
          }
          new_state.show_boring_animation_once = true;
          new_state.anim_last_direction = 0.0f;
        }
      } else if (current_state.row_state == animation_state_row_t::Boring) {
        if (conditions.continues_animation) {
          const auto animation_result = anim_pkmn_start_or_process_animation(
              ctx, animation_state_row_t::Idle,  // back to idle, when animation ended
              new_animation_result, new_state, current_state, current_frames, current_config);
          if (!start_boring && animation_result.row_state == animation_state_row_t::Idle) {
            new_state.show_boring_animation_once = false;
          }
        } else {
          if (!start_boring || (start_boring && current_state.show_boring_animation_once)) {
            if (conditions.release_frame_for_non_idle) {
              // back to idle
              anim_pkmn_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                          current_state, current_frames, current_config);
              if (!start_boring) {
                new_state.show_boring_animation_once = false;
              }
            }
          }
        }
      }

      /// @TODO: pkmn sleep animation
      // idle sleep
      /*
      if (sleep_timeout_by_latest_keypress_ms >= idle_sleep_timeout_ms &&
          sleep_timeout_by_awake_ms >= idle_sleep_timeout_ms) {
        if (current_state.row_state == animation_state_row_t::Idle || conditions.is_moving) {
          if (conditions.process_idle_animation && conditions.is_moving) {
            anim_pkmn_start_or_process_animation(ctx, animation_state_row_t::Sleep,  // wait for moving to end
                                               new_animation_result, new_state, current_state, current_frames,
                                               current_config);
          } else {
            anim_pkmn_restart_animation(ctx, animation_state_row_t::IdleSleep, new_animation_result, new_state,
                                      current_state, current_frames, current_config);
          }
          new_state.anim_last_direction = 0.0f;
        } else if (current_state.row_state == animation_state_row_t::Sleep) {
          if (conditions.process_idle_animation) {
            // loop sleep animation
            anim_pkmn_process_animation(new_animation_result, new_state, current_state, current_frames);
          }
        }
      } else {
        if (current_state.row_state == animation_state_row_t::IdleSleep) {
          // wake up
          if (conditions.process_idle_animation) {
            // end current sleep animation
            const auto animation_result =
                anim_pkmn_start_or_process_animation(ctx, animation_state_row_t::WakeUp, new_animation_result,
      new_state, current_state, current_frames, current_config); if (animation_result.row_state ==
      animation_state_row_t::WakeUp) { new_state.show_boring_animation_once = false; ctx.shm->last_wakeup_timestamp =
      platform::get_current_time_ms();
            }
          } else {
            if (conditions.release_frame_for_non_idle) {
              anim_pkmn_show_single_frame(ctx, animation_state_row_t::WakeUp, new_animation_result, new_state,
                                        current_state, current_frames, current_config);
              new_state.show_boring_animation_once = false;
              ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
            }
          }
        }
      }
      */
    }
  }

  // Sleep Mode
  /*
  if (current_config.enable_scheduled_sleep) {
    if (is_sleeping_time) {
      if (new_state.row_state == animation_state_row_t::Idle) {
        anim_pkmn_restart_animation(ctx, animation_state_row_t::Sleep, new_animation_result, new_state, current_state,
                                  current_frames, current_config);
        new_state.anim_last_direction = 0.0f;
      } else if (state.row_state == animation_state_row_t::Sleep) {
        if (conditions.process_idle_animation) {
          anim_pkmn_process_animation(new_animation_result, new_state, current_state, current_frames);
        }
      }
    } else {
      if (current_state.row_state == animation_state_row_t::Sleep) {
        // wake up
        if (conditions.process_idle_animation) {
          // end current sleep animation
          const auto animation_result =
              anim_pkmn_start_or_process_animation(ctx, animation_state_row_t::WakeUp, new_animation_result, new_state,
                                                 current_state, current_frames, current_config);
          if (animation_result.row_state == animation_state_row_t::WakeUp) {
            new_state.show_boring_animation_once = false;
            ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
          }
        } else {
          if (conditions.release_frame_for_non_idle) {
            anim_pkmn_show_single_frame(ctx, animation_state_row_t::WakeUp, new_animation_result, new_state,
                                      current_state, current_frames, current_config);
            new_state.show_boring_animation_once = false;
            ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
          }
        }
      }
    }
  } else {
    if (current_state.row_state == animation_state_row_t::Sleep) {
      // wake up
      if (conditions.process_idle_animation) {
        // end current sleep animation
        const auto animation_result =
            anim_pkmn_start_or_process_animation(ctx, animation_state_row_t::WakeUp, new_animation_result, new_state,
                                               current_state, current_frames, current_config);
        if (animation_result.row_state == animation_state_row_t::WakeUp) {
          new_state.show_boring_animation_once = false;
          ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
        }
      } else {
        if (conditions.release_frame_for_non_idle) {
          anim_pkmn_show_single_frame(ctx, animation_state_row_t::WakeUp, new_animation_result, new_state,
  current_state, current_frames, current_config); new_state.show_boring_animation_once = false;
          ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
        }
      }
    }
  }
  */

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}

static anim_next_frame_result_t
anim_pkmn_key_pressed_next_frame(animation_thread_context_t& ctx,
                                 [[maybe_unused]] const platform::input::input_context_t *input,
                                 [[maybe_unused]] const platform::update::update_context_t *upd,
                                 [[maybe_unused]] const platform::audio::audio_context_t *audio,
                                 animation_state_t& state, const animation_trigger_t& trigger) {
  using namespace assets;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm);
  animation_shared_memory_t& anim_shm = *ctx.shm;
  // const auto* input_shm = input ? input->shm.ptr : BONGOCAT_NULLPTR;
  // const auto* update_shm = upd ? upd->shm.ptr : BONGOCAT_NULLPTR;
  const auto current_state = state;
  const auto& current_animation_result = anim_shm.animation_player_result;
  [[maybe_unused]] const int anim_index = anim_shm.anim_index;
  assert(get_current_animation(ctx).type == animation_t::type_t::Pkmn);
  const auto& current_frames = get_current_animation(ctx).pkmn;

  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;

  const auto conditions =
      get_anim_conditions(ctx, input, upd, audio, current_state, anim_shm.evolution, trigger, current_config);

  /// @TODO: use state machine for animation (states)

  /// @TODO pkmn happy animation
  /*
  bool show_happy = false;
  if (input_shm.kpm > 0) {
    if (current_config.happy_kpm > 0 && input_shm.kpm >= current_config.happy_kpm) {
      show_happy = DM_HAPPY_CHANCE_PERCENT >= 100 || ctx._rng.range(0, 99) < DM_HAPPY_CHANCE_PERCENT;
    }
  }

  if (show_happy && (conditions.is_writing || current_state.row_state == animation_state_row_t::Idle ||
                     current_state.row_state == animation_state_row_t::Boring)) {
    // show happy animation (KPM)
    anim_pkmn_restart_animation(ctx, animation_state_row_t::Happy, new_animation_result, new_state, current_state,
                              current_frames, current_config);
  } else
  */

  if (conditions.is_writing || conditions.is_moving || current_state.row_state == animation_state_row_t::Idle ||
      current_state.row_state == animation_state_row_t::Boring) {
    const bool end_writing = !conditions.release_frame_after_press && conditions.is_writing;
    // in Writing mode/start writing
    if (!conditions.is_writing || conditions.is_moving) {
      anim_pkmn_restart_animation(ctx, animation_state_row_t::StartWriting, new_animation_result, new_state,
                                  current_state, current_frames, current_config);
      new_state.show_boring_animation_once = false;
    } else {
      if (conditions.continues_animation) {
        // transition writing animations
        if (current_state.row_state == animation_state_row_t::StartWriting) {
          anim_pkmn_start_or_process_animation(ctx, animation_state_row_t::Writing, new_animation_result, new_state,
                                               current_state, current_frames, current_config);
        } else if (conditions.release_frame_after_press && current_state.row_state == animation_state_row_t::Writing) {
          anim_pkmn_start_or_process_animation(ctx, animation_state_row_t::EndWriting, new_animation_result, new_state,
                                               current_state, current_frames, current_config);
        } else if (conditions.release_frame_after_press &&
                   current_state.row_state == animation_state_row_t::EndWriting) {
          anim_pkmn_start_or_process_animation(ctx, animation_state_row_t::Idle,  // back to idle
                                               new_animation_result, new_state, current_state, current_frames,
                                               current_config);
        } else if (end_writing) {
          // keep writing
          anim_pkmn_process_animation(new_animation_result, new_state, current_state, current_frames);
        }
      } else {
        if (current_state.row_state == animation_state_row_t::StartWriting) {
          anim_pkmn_start_or_process_animation(ctx, animation_state_row_t::Writing, new_animation_result, new_state,
                                               current_state, current_frames, current_config);
        } else if (end_writing) {
          // back to idle
          anim_pkmn_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                      current_frames, current_config);
        } else if (conditions.continue_writing) {
          // keep writing
          anim_pkmn_process_animation(new_animation_result, new_state, current_state, current_frames);
        }
      }
    }
  }
  /* else if (current_state.row_state == animation_state_row_t::Happy) {
    if (conditions.release_frame_after_press) {
      if (conditions.process_idle_animation) {
        // finish last happy animation
        anim_pkmn_start_or_process_animation(
            ctx,
            conditions.continue_writing ? animation_state_row_t::Writing : animation_state_row_t::Idle,  // back to idle
            new_animation_result, new_state, current_state, current_frames, current_config);
      } else {
        // back to idle
        anim_pkmn_restart_animation(
            ctx, conditions.continue_writing ? animation_state_row_t::Writing : animation_state_row_t::Idle,
            new_animation_result, new_state, current_state, current_frames, current_config);
      }
    } else {
      if (!conditions.process_idle_animation) {
        // back to idle
        anim_pkmn_restart_animation(
            ctx, conditions.continue_writing ? animation_state_row_t::Writing : animation_state_row_t::Idle,
            new_animation_result, new_state, current_state, current_frames, current_config);
      } else {
        // finish last happy animation
        anim_pkmn_start_or_process_animation(
            ctx,
            conditions.continue_writing ? animation_state_row_t::Writing : animation_state_row_t::Idle,  // back to idle
            new_animation_result, new_state, current_state, current_frames, current_config);
      }
    }
  } else if (state.row_state == animation_state_row_t::IdleSleep) {
    // wake up
    anim_pkmn_restart_animation(ctx, animation_state_row_t::WakeUp, new_animation_result, new_state, current_state,
                              current_frames, current_config);
    ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
  }
  */

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}

static anim_next_frame_result_t anim_pkmn_evolving_next_frame(animation_context_t& animation_ctx,
                                                              animation_state_t& state,
                                                              const animation_trigger_t& trigger) {
  using namespace assets;

  assert(animation_ctx._input != BONGOCAT_NULLPTR);
  assert(animation_ctx._update != BONGOCAT_NULLPTR);
  animation_thread_context_t& ctx = animation_ctx.thread_context;
  [[maybe_unused]] const platform::input::input_context_t *input = animation_ctx._input;
  [[maybe_unused]] const platform::update::update_context_t *upd = animation_ctx._update;
  [[maybe_unused]] const platform::audio::audio_context_t *audio = animation_ctx._audio;
  auto& anim_shm = *ctx.shm;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm);
  // const auto* input_shm = input ? input->shm.ptr : BONGOCAT_NULLPTR;
  // const auto* update_shm = upd ? upd->shm.ptr : BONGOCAT_NULLPTR;
  const auto current_state = state;
  const auto& current_animation_result = anim_shm.animation_player_result;
  [[maybe_unused]] const int anim_index = anim_shm.anim_index;
  // const platform::timestamp_ms_t last_key_pressed_timestamp = input_shm ? input_shm->last_key_pressed_timestamp :
  // platform::get_current_time_ms();
  assert(get_current_animation(ctx).type == animation_t::type_t::Pkmn);
  const auto& current_frames = get_current_animation(ctx).pkmn;
  auto& evol = anim_shm.evolution;

  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;

  const auto conditions = get_anim_conditions(ctx, input, upd, audio, current_state, evol, trigger, current_config);

  /// @TODO: use state machine for animation (states)

  // evolving
  if (!conditions.is_evolving && conditions.start_evolving) {
    anim_pkmn_restart_animation(ctx, animation_state_row_t::StartEvolution, new_animation_result, new_state,
                                current_state, current_frames, current_config);
    BONGOCAT_LOG_VERBOSE("Start Evolving");
  } else if (current_state.swap_animation_done) {
    anim_pkmn_restart_animation(ctx, animation_state_row_t::Evolution, new_animation_result, new_state, current_state,
                                current_frames, current_config);
    new_state.swap_animation_done = false;
    BONGOCAT_LOG_VERBOSE("After Evolving");
  } else if (conditions.is_evolving) {
    // continues animations
    if (conditions.process_evolving_animation && !evol._swap_animation) {
      if (current_state.row_state == animation_state_row_t::StartEvolution) {
        const auto animation_result =
            anim_pkmn_start_or_process_animation(ctx, animation_state_row_t::Evolution, new_animation_result, new_state,
                                                 current_state, current_frames, current_config);
        if (animation_result.row_state == animation_state_row_t::Evolution) {
          if (evol._evolution_pending_animation_index >= 0) {
            evol._swap_animation = true;
            trigger_reload_animation(animation_ctx);
          }
        }
      } else if (state.row_state == animation_state_row_t::Evolution) {
        // end evol, cool down
        anim_pkmn_start_or_process_animation(ctx, animation_state_row_t::AfterEvolution, new_animation_result,
                                             new_state, current_state, current_frames, current_config);
      } else if (current_state.row_state == animation_state_row_t::AfterEvolution) {
        // back to idle
        anim_pkmn_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                             current_state, current_frames, current_config);
      }
    }
  }

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}
#endif

#ifdef FEATURE_MS_AGENT_EMBEDDED_ASSETS
enum class anim_ms_agent_process_animation_result_status_t : uint8_t {
  None,
  Started,
  Updated,
  End,
  Looped,
  NextAnimationStarted
};
struct anim_ms_agent_process_animation_result_t {
  animation_state_row_t row_state;
  anim_ms_agent_process_animation_result_status_t status{anim_ms_agent_process_animation_result_status_t::None};
};
static anim_ms_agent_process_animation_result_t
anim_ms_agent_process_animation(animation_player_result_t& new_animation_result, animation_state_t& new_state,
                                [[maybe_unused]] const animation_state_t& current_state,
                                const ms_agent_sprite_sheet_t& current_frames) {
  using namespace assets;
  static_assert(MAX_ANIMATION_FRAMES > 0);
  static_assert(MAX_ANIMATION_FRAMES <= INT_MAX);

  const ms_agent_sprite_sheet_animation_section_t *section = BONGOCAT_NULLPTR;
  switch (new_state.row_state) {
  case animation_state_row_t::Idle:
    section = current_frames.idle.valid ? &current_frames.idle : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartWriting:
    section = current_frames.start_writing.valid ? &current_frames.start_writing : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Writing:
    section = current_frames.writing.valid ? &current_frames.writing : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::EndWriting:
    section = current_frames.end_writing.valid ? &current_frames.end_writing : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Happy:
    section = current_frames.happy.valid ? &current_frames.happy : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::FallASleep:
    // use sleep animation for ms agent
    section = current_frames.sleep.valid ? &current_frames.sleep : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::FallASleepIdle:
    // use sleep animation for ms agent
    section = current_frames.sleep.valid ? &current_frames.sleep : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Sleep:
    section = current_frames.sleep.valid ? &current_frames.sleep : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::IdleSleep:
    section = current_frames.sleep.valid ? &current_frames.sleep : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::WakeUp:
    section = current_frames.wake_up.valid ? &current_frames.wake_up : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Boring:
    section = current_frames.boring.valid ? &current_frames.boring : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Test:
    section = current_frames.writing.valid ? &current_frames.writing : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartWorking:
    section = current_frames.start_working.valid ? &current_frames.start_working : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Working:
    section = current_frames.working.valid ? &current_frames.working : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::EndWorking:
    section = current_frames.end_working.valid ? &current_frames.end_working : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartMoving:
    section = current_frames.start_moving.valid ? &current_frames.start_moving : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Moving:
    section = current_frames.moving.valid ? &current_frames.moving : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::EndMoving:
    section = current_frames.end_moving.valid ? &current_frames.end_moving : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartRunning:
    section = current_frames.start_running.valid ? &current_frames.start_running : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Running:
    section = current_frames.running.valid ? &current_frames.running : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::EndRunning:
    section = current_frames.end_running.valid ? &current_frames.end_running : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartEvolution:
    section = current_frames.start_working.valid ? &current_frames.start_working : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Evolution:
    section = current_frames.working.valid ? &current_frames.working : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::AfterEvolution:
    section = current_frames.end_working.valid ? &current_frames.end_working : BONGOCAT_NULLPTR;
    break;
  }

  anim_ms_agent_process_animation_result_t ret{.row_state = new_state.row_state,
                                               .status = anim_ms_agent_process_animation_result_status_t::None};
  if (section != BONGOCAT_NULLPTR && section->valid) {
    new_animation_result.sprite_sheet_row = section->row;
    new_animation_result.sprite_sheet_col = new_animation_result.sprite_sheet_col + 1;
    ret.status = anim_ms_agent_process_animation_result_status_t::Updated;

    if (new_animation_result.sprite_sheet_col <= section->start_col) {
      // start animation
      new_animation_result.sprite_sheet_col = section->start_col;
      ret.status = anim_ms_agent_process_animation_result_status_t::Started;
    } else if (new_animation_result.sprite_sheet_col == section->end_col) {
      // last frame
      new_animation_result.sprite_sheet_col = section->end_col;
      ret.status = anim_ms_agent_process_animation_result_status_t::Updated;
    } else if (new_animation_result.sprite_sheet_col > section->end_col) {
      // don't loop at sleep, show last frame
      if (new_state.row_state == animation_state_row_t::Sleep ||
          new_state.row_state == animation_state_row_t::IdleSleep) {
        // end animation
        new_animation_result.sprite_sheet_col = section->end_col;
        ret.status = anim_ms_agent_process_animation_result_status_t::End;
      } else {
        // loop animation
        new_animation_result.sprite_sheet_col = section->start_col;
        ret.status = anim_ms_agent_process_animation_result_status_t::Looped;
      }
    }
  }

  return ret;
}
static anim_ms_agent_process_animation_result_t
anim_ms_agent_restart_animation([[maybe_unused]] animation_thread_context_t& ctx, animation_state_row_t new_row_state,
                                animation_player_result_t& new_animation_result, animation_state_t& new_state,
                                [[maybe_unused]] const animation_state_t& current_state,
                                const ms_agent_sprite_sheet_t& current_frames,
                                [[maybe_unused]] const config::config_t& current_config) {
  using namespace assets;
  static_assert(MAX_ANIMATION_FRAMES > 0);
  static_assert(MAX_ANIMATION_FRAMES <= INT_MAX);

  const ms_agent_sprite_sheet_animation_section_t *section = BONGOCAT_NULLPTR;
  switch (new_row_state) {
  case animation_state_row_t::Idle:
    section = current_frames.idle.valid ? &current_frames.idle : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartWriting:
    section = current_frames.start_writing.valid ? &current_frames.start_writing : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Writing:
    section = current_frames.writing.valid ? &current_frames.writing : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::EndWriting:
    section = current_frames.end_writing.valid ? &current_frames.end_writing : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Happy:
    section = current_frames.happy.valid ? &current_frames.happy : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::FallASleep:
    section = current_frames.sleep.valid ? &current_frames.sleep : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::FallASleepIdle:
    section = current_frames.sleep.valid ? &current_frames.sleep : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Sleep:
    section = current_frames.sleep.valid ? &current_frames.sleep : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::IdleSleep:
    section = current_frames.sleep.valid ? &current_frames.sleep : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::WakeUp:
    section = current_frames.wake_up.valid ? &current_frames.wake_up : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Boring:
    section = current_frames.boring.valid ? &current_frames.boring : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Test:
    section = current_frames.writing.valid ? &current_frames.writing : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartWorking:
    section = current_frames.start_working.valid ? &current_frames.start_working : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Working:
    section = current_frames.working.valid ? &current_frames.working : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::EndWorking:
    section = current_frames.end_working.valid ? &current_frames.end_working : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartMoving:
    section = current_frames.start_moving.valid ? &current_frames.start_moving : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Moving:
    section = current_frames.moving.valid ? &current_frames.moving : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::EndMoving:
    section = current_frames.end_moving.valid ? &current_frames.end_moving : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartRunning:
    section = current_frames.start_running.valid ? &current_frames.start_running : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Running:
    section = current_frames.running.valid ? &current_frames.running : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::EndRunning:
    section = current_frames.end_running.valid ? &current_frames.end_running : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartEvolution:
    section = current_frames.start_working.valid ? &current_frames.start_working : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Evolution:
    section = current_frames.working.valid ? &current_frames.working : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::AfterEvolution:
    section = current_frames.end_working.valid ? &current_frames.end_working : BONGOCAT_NULLPTR;
    break;
  }

  anim_ms_agent_process_animation_result_t ret{.row_state = new_state.row_state,
                                               .status = anim_ms_agent_process_animation_result_status_t::None};
  if (section != BONGOCAT_NULLPTR && section->valid) {
    new_state.row_state = new_row_state;
    new_animation_result.sprite_sheet_row = section->row;
    new_animation_result.sprite_sheet_col = section->start_col;
    if (new_state.row_state == animation_state_row_t::Idle) {
      if (current_config.idle_frame >= 1) {
        new_animation_result.sprite_sheet_col = current_config.idle_frame;
      }
    }
    ret.row_state = new_state.row_state;
    ret.status = anim_ms_agent_process_animation_result_status_t::Started;
  }

  return ret;
}

static anim_ms_agent_process_animation_result_t
anim_ms_agent_start_or_process_animation(animation_thread_context_t& ctx, animation_state_row_t new_row_state,
                                         animation_player_result_t& new_animation_result, animation_state_t& new_state,
                                         const animation_state_t& current_state,
                                         const ms_agent_sprite_sheet_t& current_frames,
                                         const config::config_t& current_config) {
  if (current_state.row_state != new_row_state) {
    auto result = anim_ms_agent_process_animation(new_animation_result, new_state, current_state, current_frames);
    if (result.status == anim_ms_agent_process_animation_result_status_t::Looped ||
        result.status == anim_ms_agent_process_animation_result_status_t::End) {
      result = anim_ms_agent_restart_animation(ctx, new_row_state, new_animation_result, new_state, current_state,
                                               current_frames, current_config);
      result.status = anim_ms_agent_process_animation_result_status_t::NextAnimationStarted;
    }
    return result;
  }

  return anim_ms_agent_restart_animation(ctx, new_row_state, new_animation_result, new_state, current_state,
                                         current_frames, current_config);
}

static anim_next_frame_result_t
anim_ms_agent_idle_next_frame(animation_thread_context_t& ctx,
                              [[maybe_unused]] const platform::input::input_context_t *input,
                              [[maybe_unused]] const platform::update::update_context_t *upd,
                              [[maybe_unused]] const platform::audio::audio_context_t *audio, animation_state_t& state,
                              const anim_handle_key_press_result_t& trigger_result) {
  using namespace assets;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm);
  animation_shared_memory_t& anim_shm = *ctx.shm;
  const auto *input_shm = input ? input->shm.ptr : BONGOCAT_NULLPTR;
  // const auto* update_shm = upd ? upd->shm.ptr : BONGOCAT_NULLPTR;
  const auto current_state = state;
  const auto& current_animation_result = anim_shm.animation_player_result;
  [[maybe_unused]] const int anim_index = anim_shm.anim_index;
  const platform::timestamp_ms_t last_key_pressed_timestamp = get_last_activity_timestamp(input_shm, state);
  assert(get_current_animation(ctx).type == animation_t::type_t::MsAgent);
  const auto& current_frames = get_current_animation(ctx).ms_agent;

  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;

  const auto conditions = get_anim_conditions(ctx, input, upd, audio, current_state, anim_shm.evolution,
                                              trigger_result.trigger, current_config);

  /// @TODO: make animation fsm

  const platform::timestamp_ms_t now = platform::get_current_time_ms();
  const platform::time_ms_t idle_sleep_timeout_ms = current_config.idle_sleep_timeout_sec * 1000L;
  assert(now >= last_key_pressed_timestamp);
  const auto sleep_timeout_by_latest_keypress_ms = now - last_key_pressed_timestamp;
  const auto sleep_timeout_by_awake_keypress_ms = now - ctx.shm->last_wakeup_timestamp;

  const bool start_boring =
      SLEEP_BORING_PART > 0 && sleep_timeout_by_latest_keypress_ms >= idle_sleep_timeout_ms / SLEEP_BORING_PART &&
      sleep_timeout_by_awake_keypress_ms >= idle_sleep_timeout_ms / SLEEP_BORING_PART && !conditions.is_dancing;
  switch (current_state.row_state) {
  case animation_state_row_t::Happy:
    /// @TODO: add happy animation for audio ?
    break;
  case animation_state_row_t::Test:
  case animation_state_row_t::StartMoving:
  case animation_state_row_t::Moving:
  case animation_state_row_t::EndMoving:
  case animation_state_row_t::StartRunning:
  case animation_state_row_t::Running:
  case animation_state_row_t::EndRunning:
    // not supported, same as idle
    break;
  case animation_state_row_t::StartWorking:
  case animation_state_row_t::Working:
  case animation_state_row_t::EndWorking:
    // @TODO: add working (CPU state) animation
    break;
  case animation_state_row_t::StartEvolution:
  case animation_state_row_t::Evolution:
  case animation_state_row_t::AfterEvolution:
    // @TODO: evolution/transformation not supported
    break;
  case animation_state_row_t::Idle: {
    if (current_config.idle_animation && conditions.go_next_frame) {
      anim_ms_agent_process_animation(new_animation_result, new_state, current_state, current_frames);
    }

    // handle sleep
    const bool is_sleeping_time = current_config.enable_scheduled_sleep && is_sleep_time(current_config);

    // Idle Sleep
    if (conditions.check_for_idle_sleep) {
      if (!is_sleeping_time) {
        if (current_state.row_state == animation_state_row_t::Idle) {
          // start boring animation
          if (start_boring && !current_state.show_boring_animation_once) {
            anim_ms_agent_restart_animation(ctx, animation_state_row_t::Boring, new_animation_result, new_state,
                                            current_state, current_frames, current_config);
            new_state.show_boring_animation_once = true;
            new_state.anim_last_direction = 0.0f;
          }
        }

        // idle sleep
        if (sleep_timeout_by_latest_keypress_ms >= idle_sleep_timeout_ms &&
            sleep_timeout_by_awake_keypress_ms >= idle_sleep_timeout_ms) {
          if (current_state.row_state == animation_state_row_t::Idle || conditions.is_moving) {
            anim_ms_agent_process_animation_result_t animation_result{.row_state = current_state.row_state};
            if (conditions.is_moving) {
              animation_result = anim_ms_agent_start_or_process_animation(
                  ctx, animation_state_row_t::Sleep,  // wait for moving to end
                  new_animation_result, new_state, current_state, current_frames, current_config);
            } else {
              animation_result =
                  anim_ms_agent_restart_animation(ctx, animation_state_row_t::IdleSleep, new_animation_result,
                                                  new_state, current_state, current_frames, current_config);
            }
            if (animation_result.row_state == animation_state_row_t::IdleSleep) {
              new_state.anim_last_direction = 0.0f;
              new_state.show_boring_animation_once = false;
            }
          } else if (current_state.row_state == animation_state_row_t::IdleSleep) {
            if (conditions.go_next_frame) {
              // process sleep animation
              anim_ms_agent_process_animation(new_animation_result, new_state, current_state, current_frames);
            }
          }
        } else {
          if (current_state.row_state == animation_state_row_t::IdleSleep) {
            // wake up
            if (conditions.go_next_frame) {
              // end current sleep animation
              const auto animation_result =
                  anim_ms_agent_start_or_process_animation(ctx, animation_state_row_t::WakeUp, new_animation_result,
                                                           new_state, current_state, current_frames, current_config);
              if (animation_result.row_state == animation_state_row_t::WakeUp) {
                ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
              }
            }
          }
        }
      }
    }

    // Sleep Mode
    if (current_config.enable_scheduled_sleep) {
      if (is_sleeping_time) {
        if (new_state.row_state == animation_state_row_t::Idle) {
          anim_ms_agent_restart_animation(ctx, animation_state_row_t::Sleep, new_animation_result, new_state,
                                          current_state, current_frames, current_config);
          new_state.anim_last_direction = 0.0f;
        } else if (state.row_state == animation_state_row_t::Sleep) {
          if (conditions.go_next_frame) {
            anim_ms_agent_process_animation(new_animation_result, new_state, current_state, current_frames);
          }
        }
      } else {
        if (current_state.row_state == animation_state_row_t::Sleep) {
          // wake up
          if (conditions.go_next_frame) {
            // end current sleep animation
            anim_ms_agent_start_or_process_animation(ctx, animation_state_row_t::WakeUp, new_animation_result,
                                                     new_state, current_state, current_frames, current_config);
            ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
          }
        }
      }
    } else {
      if (current_state.row_state == animation_state_row_t::Sleep) {
        // wake up
        if (conditions.go_next_frame) {
          // end current sleep animation
          anim_ms_agent_start_or_process_animation(ctx, animation_state_row_t::WakeUp, new_animation_result, new_state,
                                                   current_state, current_frames, current_config);
          ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
        }
      }
    }
  } break;
  case animation_state_row_t::Writing: {
    if (conditions.continue_writing) {
      if (conditions.go_next_frame) {
        // loop writing animation
        anim_ms_agent_process_animation(new_animation_result, new_state, current_state, current_frames);
      }
    } else {
      if (conditions.release_frame_after_press) {
        // cancel writing
        anim_ms_agent_start_or_process_animation(ctx, animation_state_row_t::EndWriting, new_animation_result,
                                                 new_state, current_state, current_frames, current_config);
      }
    }
  } break;
  case animation_state_row_t::StartWriting:
    if (conditions.go_next_frame) {
      const auto animation_result =
          anim_ms_agent_start_or_process_animation(ctx, animation_state_row_t::Writing, new_animation_result, new_state,
                                                   current_state, current_frames, current_config);
      if (animation_result.row_state == animation_state_row_t::Writing) {
        // reset release counter after writing is started (for real)
        new_state.hold_frame_after_release = true;
        new_state.hold_frame_ms = 0;
        // new_state._current_hand_mapping = platform::input::input_hand_mapping_t::None;
      }
    }
    break;
  case animation_state_row_t::EndWriting:
    if (conditions.go_next_frame) {
      // finish animation
      anim_ms_agent_start_or_process_animation(ctx, animation_state_row_t::Idle,  // back to idle
                                               new_animation_result, new_state, current_state, current_frames,
                                               current_config);
    }
    break;
  case animation_state_row_t::FallASleep:
    if (conditions.go_next_frame) {
      // finish animation
      anim_ms_agent_start_or_process_animation(ctx, animation_state_row_t::Sleep, new_animation_result, new_state,
                                               current_state, current_frames, current_config);
    }
    break;
  case animation_state_row_t::FallASleepIdle:
    if (conditions.go_next_frame) {
      // finish animation
      anim_ms_agent_start_or_process_animation(ctx, animation_state_row_t::IdleSleep, new_animation_result, new_state,
                                               current_state, current_frames, current_config);
    }
    break;
  case animation_state_row_t::Sleep:
    if (conditions.go_next_frame) {
      anim_ms_agent_process_animation(new_animation_result, new_state, current_state, current_frames);
    }
    break;
  case animation_state_row_t::IdleSleep:
    if (conditions.go_next_frame) {
      anim_ms_agent_process_animation(new_animation_result, new_state, current_state, current_frames);
    }
    break;
  case animation_state_row_t::WakeUp:
    if (conditions.go_next_frame) {
      // finish animation
      anim_ms_agent_start_or_process_animation(ctx, animation_state_row_t::Idle,  // back to idle
                                               new_animation_result, new_state, current_state, current_frames,
                                               current_config);
    }
    break;
  case animation_state_row_t::Boring:
    if (conditions.go_next_frame) {
      anim_ms_agent_start_or_process_animation(ctx, animation_state_row_t::Idle,  // back to idle, when animation ended
                                               new_animation_result, new_state, current_state, current_frames,
                                               current_config);
      if (!start_boring) {
        new_state.show_boring_animation_once = false;
      }
    }
    break;
  }

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}

static anim_next_frame_result_t
anim_ms_agent_key_pressed_next_frame(animation_thread_context_t& ctx, animation_state_t& state,
                                     [[maybe_unused]] const platform::input::input_context_t *input,
                                     [[maybe_unused]] const platform::update::update_context_t *upd,
                                     [[maybe_unused]] const animation_trigger_t& trigger) {
  using namespace assets;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm);
  animation_shared_memory_t& anim_shm = *ctx.shm;
  // const auto& input_shm = *input.shm;
  const auto current_state = state;
  const auto& current_animation_result = anim_shm.animation_player_result;
  [[maybe_unused]] const int anim_index = anim_shm.anim_index;
  assert(get_current_animation(ctx).type == animation_t::type_t::MsAgent);
  const auto& current_frames = get_current_animation(ctx).ms_agent;

  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;

  // const auto conditions = get_anim_conditions(ctx, input, current_state, trigger, current_config);

  // in Writing mode/start writing
  switch (state.row_state) {
  case animation_state_row_t::StartMoving:
  case animation_state_row_t::Moving:
  case animation_state_row_t::EndMoving:
  case animation_state_row_t::StartRunning:
  case animation_state_row_t::Running:
  case animation_state_row_t::EndRunning:
    // moving not supported
  case animation_state_row_t::Test:
  case animation_state_row_t::Happy:
  case animation_state_row_t::Idle:
    anim_ms_agent_restart_animation(ctx, animation_state_row_t::StartWriting, new_animation_result, new_state,
                                    current_state, current_frames, current_config);
    break;
  case animation_state_row_t::StartWriting:
    // start end writing and process animation in anim_ms_agent_idle_next_frame
    break;
  case animation_state_row_t::Writing:
    // reset hold frame so we can continue writing
    new_state.hold_frame_ms = 0;
    // start end writing and process animation in anim_ms_agent_idle_next_frame
    break;
  case animation_state_row_t::EndWriting:
    // start end writing and process animation in anim_ms_agent_idle_next_frame
    break;
  case animation_state_row_t::FallASleep:
    // process animation in anim_ms_agent_idle_next_frame
    break;
  case animation_state_row_t::FallASleepIdle:
    // process animation in anim_ms_agent_idle_next_frame
    break;
  case animation_state_row_t::IdleSleep:
    // wake up, end current (idle) sleep animation
    anim_ms_agent_start_or_process_animation(ctx, animation_state_row_t::WakeUp, new_animation_result, new_state,
                                             current_state, current_frames, current_config);
    ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
    break;
  case animation_state_row_t::Sleep:
    // process animation in anim_ms_agent_idle_next_frame
    break;
  case animation_state_row_t::WakeUp:
    // process animation in anim_ms_agent_idle_next_frame
    break;
  case animation_state_row_t::Boring:
    // process animation in anim_ms_agent_idle_next_frame
    break;
  case animation_state_row_t::StartWorking:
  case animation_state_row_t::Working:
  case animation_state_row_t::EndWorking:
    // start end writing and process animation in anim_ms_agent_idle_next_frame
    break;
  case animation_state_row_t::StartEvolution:
  case animation_state_row_t::Evolution:
  case animation_state_row_t::AfterEvolution:
    // start end writing and process animation in anim_ms_agent_idle_next_frame
    break;
  }

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}

/*
static anim_next_frame_result_t anim_ms_agent_working_next_frame(animation_context_t& ctx, const
platform::update::update_context_t& upd, animation_state_t& state) { using namespace assets;

    // read-only config
    assert(ctx._local_copy_config != nullptr);
    const config::config_t& current_config = *ctx._local_copy_config;

    assert(ctx.shm != nullptr);
    animation_shared_memory_t& anim_shm = *ctx.shm;
    const auto* input_shm = input ? input->shm.ptr : BONGOCAT_NULLPTR;
    const auto* update_shm = upd ? upd->shm.ptr : BONGOCAT_NULLPTR;
    const auto current_state = state;
    const auto& current_animation_result = anim_shm.animation_player_result;
    [[maybe_unused]] const int anim_index = anim_shm.anim_index;
    //const platform::timestamp_ms_t last_key_pressed_timestamp = input_shm ? input_shm->last_key_pressed_timestamp :
platform::get_current_time_ms(); assert(get_current_animation(ctx).type == animation_t::type_t::MsAgent); const auto&
current_frames = get_current_animation(ctx).ms_agent;

    auto new_animation_result = anim_shm.animation_player_result;
    auto new_state = state;

    assert(anim_shm.anim_type == config::config_animation_sprite_sheet_layout_t::MsAgent);

    /// @TODO: use state machine for animation (states)

    return anim_update_animation_state(anim_shm, state,
                                        new_animation_result, new_state,
                                        current_animation_result, current_state,
                                        current_config);
}
*/
static anim_next_frame_result_t anim_ms_agent_audio_peak_next_frame(animation_thread_context_t& ctx,
                                                                    animation_state_t& state) {
  using namespace assets;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm);
  animation_shared_memory_t& anim_shm = *ctx.shm;
  assert(get_current_animation(ctx).type == animation_t::type_t::MsAgent);
  const auto& current_frames = get_current_animation(ctx).ms_agent;
  // only start happy from idle
  if (!current_frames.happy.valid || state.row_state != animation_state_row_t::Idle) {
    return {};
  }

  const auto current_state = state;
  const auto& current_animation_result = anim_shm.animation_player_result;
  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;
  anim_ms_agent_restart_animation(ctx, animation_state_row_t::Happy, new_animation_result, new_state, current_state,
                                  current_frames, current_config);

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}
#endif

#ifdef FEATURE_CUSTOM_SPRITE_SHEETS_ANIMATION
enum class anim_custom_process_animation_result_status_t : uint8_t {
  None,
  Started,
  Updated,
  End,
  Looped,
  NextAnimationStarted,
  SkipMovement,
  Moved,
  Stop
};
struct anim_custom_process_animation_result_t {
  animation_state_row_t row_state;
  anim_custom_process_animation_result_status_t status{anim_custom_process_animation_result_status_t::None};
};
static anim_custom_process_animation_result_t
anim_custom_process_animation(animation_player_result_t& new_animation_result, animation_state_t& new_state,
                              [[maybe_unused]] const animation_state_t& current_state,
                              const custom_sprite_sheet_t& current_frames) {
  using namespace assets;

  const custom_sprite_sheet_animation_section_t *section = BONGOCAT_NULLPTR;
  switch (new_state.row_state) {
  case animation_state_row_t::Idle:
    section = current_frames.idle.valid ? &current_frames.idle : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartWriting:
    section = current_frames.start_writing.valid ? &current_frames.start_writing : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Writing:
    section = current_frames.writing.valid ? &current_frames.writing : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::EndWriting:
    section = current_frames.end_writing.valid ? &current_frames.end_writing : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Happy:
    section = current_frames.happy.valid ? &current_frames.happy : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::FallASleep:
    section = current_frames.fall_asleep.valid ? &current_frames.fall_asleep : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::FallASleepIdle:
    section = current_frames.fall_asleep.valid ? &current_frames.fall_asleep : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Sleep:
    section = current_frames.sleep.valid ? &current_frames.sleep : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::IdleSleep:
    section = current_frames.sleep.valid ? &current_frames.sleep : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::WakeUp:
    section = current_frames.wake_up.valid ? &current_frames.wake_up : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Boring:
    section = current_frames.boring.valid ? &current_frames.boring : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Test:
    section = current_frames.writing.valid ? &current_frames.writing : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartWorking:
    section = current_frames.start_working.valid ? &current_frames.start_working : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Working:
    section = current_frames.working.valid ? &current_frames.working : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::EndWorking:
    section = current_frames.end_working.valid ? &current_frames.end_working : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartMoving:
    section = current_frames.start_moving.valid ? &current_frames.start_moving : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Moving:
    section = current_frames.moving.valid ? &current_frames.moving : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::EndMoving:
    section = current_frames.end_moving.valid ? &current_frames.end_moving : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartRunning:
    section = current_frames.start_running.valid ? &current_frames.start_running : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Running:
    section = current_frames.running.valid ? &current_frames.running : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::EndRunning:
    section = current_frames.end_running.valid ? &current_frames.end_running : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartEvolution:
    section = current_frames.start_evolving.valid ? &current_frames.start_evolving : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Evolution:
    section = current_frames.evolving.valid ? &current_frames.evolving : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::AfterEvolution:
    section = current_frames.after_evolving.valid ? &current_frames.after_evolving : BONGOCAT_NULLPTR;
    break;
  }

  anim_custom_process_animation_result_t ret{.row_state = new_state.row_state,
                                             .status = anim_custom_process_animation_result_status_t::None};
  if (section != BONGOCAT_NULLPTR && section->valid) {
    new_animation_result.sprite_sheet_row = section->row;
    new_animation_result.sprite_sheet_col = new_animation_result.sprite_sheet_col + 1;
    ret.status = anim_custom_process_animation_result_status_t::Updated;

    if (new_animation_result.sprite_sheet_col <= section->start_col) {
      // start animation
      new_animation_result.sprite_sheet_col = section->start_col;
      ret.status = anim_custom_process_animation_result_status_t::Started;
    } else if (new_animation_result.sprite_sheet_col == section->end_col) {
      // last frame
      new_animation_result.sprite_sheet_col = section->end_col;
      ret.status = anim_custom_process_animation_result_status_t::Updated;
    } else if (new_animation_result.sprite_sheet_col > section->end_col) {
      // loop animation
      new_animation_result.sprite_sheet_col = section->start_col;
      ret.status = anim_custom_process_animation_result_status_t::Looped;
    }
  }

  return ret;
}
static anim_custom_process_animation_result_t
anim_custom_restart_animation([[maybe_unused]] animation_thread_context_t& ctx, animation_state_row_t new_row_state,
                              animation_player_result_t& new_animation_result, animation_state_t& new_state,
                              [[maybe_unused]] const animation_state_t& current_state,
                              const custom_sprite_sheet_t& current_frames,
                              [[maybe_unused]] const config::config_t& current_config) {
  using namespace assets;

  const custom_sprite_sheet_animation_section_t *section = BONGOCAT_NULLPTR;
  switch (new_row_state) {
  case animation_state_row_t::Idle:
    section = current_frames.idle.valid ? &current_frames.idle : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartWriting:
    section = current_frames.start_writing.valid ? &current_frames.start_writing : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Writing:
    section = current_frames.writing.valid ? &current_frames.writing : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::EndWriting:
    section = current_frames.end_writing.valid ? &current_frames.end_writing : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Happy:
    section = current_frames.happy.valid ? &current_frames.happy : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::FallASleep:
    section = current_frames.fall_asleep.valid ? &current_frames.fall_asleep : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::FallASleepIdle:
    section = current_frames.fall_asleep.valid ? &current_frames.fall_asleep : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Sleep:
    section = current_frames.sleep.valid ? &current_frames.sleep : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::IdleSleep:
    section = current_frames.sleep.valid ? &current_frames.sleep : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::WakeUp:
    section = current_frames.wake_up.valid ? &current_frames.wake_up : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Boring:
    section = current_frames.boring.valid ? &current_frames.boring : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Test:
    section = current_frames.writing.valid ? &current_frames.writing : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartWorking:
    section = current_frames.start_working.valid ? &current_frames.start_working : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Working:
    section = current_frames.working.valid ? &current_frames.working : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::EndWorking:
    section = current_frames.end_working.valid ? &current_frames.end_working : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartMoving:
    section = current_frames.start_moving.valid ? &current_frames.start_moving : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Moving:
    section = current_frames.moving.valid ? &current_frames.moving : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::EndMoving:
    section = current_frames.end_moving.valid ? &current_frames.end_moving : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartRunning:
    section = current_frames.start_running.valid ? &current_frames.start_running : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Running:
    section = current_frames.running.valid ? &current_frames.running : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::EndRunning:
    section = current_frames.end_running.valid ? &current_frames.end_running : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::StartEvolution:
    section = current_frames.start_evolving.valid ? &current_frames.start_evolving : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::Evolution:
    section = current_frames.evolving.valid ? &current_frames.evolving : BONGOCAT_NULLPTR;
    break;
  case animation_state_row_t::AfterEvolution:
    section = current_frames.after_evolving.valid ? &current_frames.after_evolving : BONGOCAT_NULLPTR;
    break;
  }

  anim_custom_process_animation_result_t ret{.row_state = new_state.row_state,
                                             .status = anim_custom_process_animation_result_status_t::None};
  if (section != BONGOCAT_NULLPTR && section->valid) {
    new_state.row_state = new_row_state;
    new_animation_result.sprite_sheet_row = section->row;
    new_animation_result.sprite_sheet_col = section->start_col;
    new_animation_result.overwrite_mirror_x = animation_player_custom_overwrite_mirror_x::None;
    if (new_state.row_state == animation_state_row_t::Idle) {
      assert(current_frames.idle.end_col >= 0);
      if (current_config.idle_frame >= 1) {
        new_animation_result.sprite_sheet_col = current_config.idle_frame % (current_frames.idle.end_col + 1);
      }
    } else if (new_state.row_state == animation_state_row_t::StartMoving ||
               new_state.row_state == animation_state_row_t::Moving ||
               new_state.row_state == animation_state_row_t::EndMoving) {
      // flip movement frame when configured
      if (current_config.custom_sprite_sheet_settings.feature_mirror_x_moving >= 0) {
        if (current_config.custom_sprite_sheet_settings.feature_mirror_x_moving == 1) {
          new_animation_result.overwrite_mirror_x = animation_player_custom_overwrite_mirror_x::Mirror;
        } else if (current_config.custom_sprite_sheet_settings.feature_mirror_x_moving == 0) {
          new_animation_result.overwrite_mirror_x = animation_player_custom_overwrite_mirror_x::NoMirror;
        }
      }
    }

    ret.row_state = new_state.row_state;
    ret.status = anim_custom_process_animation_result_status_t::Started;
  }

  return ret;
}
static anim_custom_process_animation_result_t anim_custom_restart_animation(
    [[maybe_unused]] animation_thread_context_t& ctx, animation_state_row_t new_row_state,
    const animation_state_row_t fallback_row_state, const animation_state_row_t end_fallback_row_state,
    animation_player_result_t& new_animation_result, animation_state_t& new_state,
    [[maybe_unused]] const animation_state_t& current_state, const custom_sprite_sheet_t& current_frames,
    [[maybe_unused]] const config::config_t& current_config) {
  using namespace assets;

  constexpr size_t new_row_states_count = 3;
  const animation_state_row_t new_row_states[new_row_states_count] = {new_row_state, fallback_row_state,
                                                                      end_fallback_row_state};

  const custom_sprite_sheet_animation_section_t *section = BONGOCAT_NULLPTR;
  for (size_t i = 0; i < new_row_states_count && section == BONGOCAT_NULLPTR; i++) {
    new_row_state = new_row_states[i];
    switch (new_row_state) {
    case animation_state_row_t::Idle:
      section = current_frames.idle.valid ? &current_frames.idle : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::StartWriting:
      section = current_frames.start_writing.valid ? &current_frames.start_writing : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::Writing:
      section = current_frames.writing.valid ? &current_frames.writing : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::EndWriting:
      section = current_frames.end_writing.valid ? &current_frames.end_writing : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::Happy:
      section = current_frames.happy.valid ? &current_frames.happy : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::FallASleep:
      section = current_frames.fall_asleep.valid ? &current_frames.fall_asleep : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::FallASleepIdle:
      section = current_frames.fall_asleep.valid ? &current_frames.fall_asleep : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::Sleep:
      section = current_frames.sleep.valid ? &current_frames.sleep : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::IdleSleep:
      section = current_frames.sleep.valid ? &current_frames.sleep : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::WakeUp:
      section = current_frames.wake_up.valid ? &current_frames.wake_up : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::Boring:
      section = current_frames.boring.valid ? &current_frames.boring : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::Test:
      section = current_frames.writing.valid ? &current_frames.writing : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::StartWorking:
      section = current_frames.start_working.valid ? &current_frames.start_working : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::Working:
      section = current_frames.working.valid ? &current_frames.working : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::EndWorking:
      section = current_frames.end_working.valid ? &current_frames.end_working : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::StartMoving:
      section = current_frames.start_moving.valid ? &current_frames.start_moving : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::Moving:
      section = current_frames.moving.valid ? &current_frames.moving : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::EndMoving:
      section = current_frames.end_moving.valid ? &current_frames.end_moving : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::StartRunning:
      section = current_frames.start_running.valid ? &current_frames.start_running : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::Running:
      section = current_frames.running.valid ? &current_frames.running : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::EndRunning:
      section = current_frames.end_running.valid ? &current_frames.end_running : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::StartEvolution:
      section = current_frames.start_evolving.valid ? &current_frames.start_evolving : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::Evolution:
      section = current_frames.evolving.valid ? &current_frames.evolving : BONGOCAT_NULLPTR;
      break;
    case animation_state_row_t::AfterEvolution:
      section = current_frames.after_evolving.valid ? &current_frames.after_evolving : BONGOCAT_NULLPTR;
      break;
    }
  }

  anim_custom_process_animation_result_t ret{.row_state = new_state.row_state,
                                             .status = anim_custom_process_animation_result_status_t::None};
  if (section != BONGOCAT_NULLPTR && section->valid) {
    new_state.row_state = new_row_state;
    new_animation_result.sprite_sheet_row = section->row;
    new_animation_result.sprite_sheet_col = section->start_col;
    new_animation_result.overwrite_mirror_x = animation_player_custom_overwrite_mirror_x::None;
    if (new_state.row_state == animation_state_row_t::Idle) {
      assert(current_frames.idle.end_col >= 0);
      if (current_config.idle_frame >= 1) {
        new_animation_result.sprite_sheet_col = current_config.idle_frame % (current_frames.idle.end_col + 1);
      }
    } else if (new_state.row_state == animation_state_row_t::StartMoving ||
               new_state.row_state == animation_state_row_t::Moving ||
               new_state.row_state == animation_state_row_t::EndMoving) {
      // flip movement frame when configured
      if (current_config.custom_sprite_sheet_settings.feature_mirror_x_moving >= 0) {
        if (current_config.custom_sprite_sheet_settings.feature_mirror_x_moving == 1) {
          new_animation_result.overwrite_mirror_x = animation_player_custom_overwrite_mirror_x::Mirror;
        } else if (current_config.custom_sprite_sheet_settings.feature_mirror_x_moving == 0) {
          new_animation_result.overwrite_mirror_x = animation_player_custom_overwrite_mirror_x::NoMirror;
        }
      }
    }
    ret.row_state = new_state.row_state;
    ret.status = anim_custom_process_animation_result_status_t::Started;
  }

  return ret;
}

static anim_custom_process_animation_result_t
anim_custom_start_or_process_animation(animation_thread_context_t& ctx, animation_state_row_t new_row_state,
                                       animation_player_result_t& new_animation_result, animation_state_t& new_state,
                                       const animation_state_t& current_state,
                                       const custom_sprite_sheet_t& current_frames,
                                       const config::config_t& current_config) {
  if (current_state.row_state != new_row_state) {
    auto result = anim_custom_process_animation(new_animation_result, new_state, current_state, current_frames);
    if (result.status == anim_custom_process_animation_result_status_t::Looped ||
        result.status == anim_custom_process_animation_result_status_t::End) {
      result = anim_custom_restart_animation(ctx, new_row_state, new_animation_result, new_state, current_state,
                                             current_frames, current_config);
      result.status = result.status != anim_custom_process_animation_result_status_t::None
                          ? anim_custom_process_animation_result_status_t::NextAnimationStarted
                          : anim_custom_process_animation_result_status_t::None;
    }
    return result;
  }

  return anim_custom_restart_animation(ctx, new_row_state, new_animation_result, new_state, current_state,
                                       current_frames, current_config);
}
static anim_custom_process_animation_result_t anim_custom_start_or_process_animation(
    animation_thread_context_t& ctx, animation_state_row_t new_row_state, animation_state_row_t fallback_row_state,
    animation_player_result_t& new_animation_result, animation_state_t& new_state,
    const animation_state_t& current_state, const custom_sprite_sheet_t& current_frames,
    const config::config_t& current_config) {
  if (current_state.row_state != new_row_state) {
    auto result = anim_custom_process_animation(new_animation_result, new_state, current_state, current_frames);
    if (result.status == anim_custom_process_animation_result_status_t::Looped ||
        result.status == anim_custom_process_animation_result_status_t::End) {
      result = anim_custom_restart_animation(ctx, new_row_state, new_animation_result, new_state, current_state,
                                             current_frames, current_config);
      if (result.status == anim_custom_process_animation_result_status_t::None) {
        result = anim_custom_restart_animation(ctx, fallback_row_state, new_animation_result, new_state, current_state,
                                               current_frames, current_config);
        result.status = result.status != anim_custom_process_animation_result_status_t::None
                            ? anim_custom_process_animation_result_status_t::NextAnimationStarted
                            : anim_custom_process_animation_result_status_t::None;
      } else {
        result.status = anim_custom_process_animation_result_status_t::NextAnimationStarted;
      }
    }
    return result;
  }

  return anim_custom_restart_animation(ctx, new_row_state, new_animation_result, new_state, current_state,
                                       current_frames, current_config);
}

static anim_custom_process_animation_result_t anim_custom_handle_movement(
    animation_thread_context_t& ctx, [[maybe_unused]] const platform::input::input_context_t *input,
    [[maybe_unused]] const platform::update::update_context_t *upd,
    [[maybe_unused]] const platform::audio::audio_context_t *audio, animation_player_result_t& new_animation_result,
    animation_state_t& new_state, const anim_handle_key_press_result_t& trigger_result,
    const animation_state_t& current_state, const custom_sprite_sheet_t& current_frames,
    const config::config_t& current_config) {
  using namespace assets;

  assert(ctx.shm != BONGOCAT_NULLPTR);
  animation_shared_memory_t& anim_shm = *ctx.shm;

  const auto conditions = get_anim_conditions(ctx, input, upd, audio, current_state, anim_shm.evolution,
                                              trigger_result.trigger, current_config);

  anim_custom_process_animation_result_t ret{.row_state = new_state.row_state,
                                             .status = anim_custom_process_animation_result_status_t::None};
  if (!conditions.is_writing && current_config.movement_speed > 0 && current_config.movement_radius > 0 &&
      current_config.fps > 0) {
    if ((conditions.go_next_frame || conditions.continues_animation) || conditions.process_movement ||
        conditions.process_movement_animation) {
      const float delta = 1.0f / static_cast<float>(current_config.fps);
      const auto delta_ms = static_cast<int32_t>(delta * 1000);
      const auto frame_height = current_config.cat_height;
      const auto frame_width =
          static_cast<int>(static_cast<float>(frame_height) * (static_cast<float>(current_frames.frame_width) /
                                                               static_cast<float>(current_frames.frame_height)));
      const auto fmovement_radius = static_cast<float>(current_config.movement_radius);

      assert(current_config.movement_radius > 0);
      float max_movement_offset_x_left = 0.0f;
      float max_movement_offset_x_right = 0.0f;
      float wall_distance = 0.0f;
      switch (current_config.cat_align) {
      case config::align_type_t::ALIGN_CENTER:
        // range: [-r, +r]
        max_movement_offset_x_left =
            -static_cast<float>(current_config.movement_radius) + static_cast<float>(frame_width) / 2.0f;
        max_movement_offset_x_right = static_cast<float>(current_config.movement_radius - frame_width);
        wall_distance = anim_shm.movement_offset_x / fmovement_radius;
        break;
      case config::align_type_t::ALIGN_LEFT:
        // range: [0, +2r]
        max_movement_offset_x_left = 0.0f;
        max_movement_offset_x_right =
            static_cast<float>(current_config.movement_radius) * 2.0f - static_cast<float>(frame_width);
        wall_distance = (anim_shm.movement_offset_x / (fmovement_radius * 2.0f)) * 2.0f - 1.0f;
        break;
      case config::align_type_t::ALIGN_RIGHT:
        // range: [-2r, 0]
        max_movement_offset_x_left =
            -(static_cast<float>(current_config.movement_radius) * 2.0f) + static_cast<float>(frame_width);
        max_movement_offset_x_right = 0.0f;
        wall_distance = (anim_shm.movement_offset_x / (fmovement_radius * 2.0f)) * 2.0f + 1.0f;  // normalize to -1 → 1
        break;
      }

      if (current_state.row_state == animation_state_row_t::Idle &&
          (current_state.anim_pause_after_movement_ms > 0 ||
           (ctx._rng.range(0, 100) <= CHANCE_FOR_SKIPPING_MOVEMENT_PERCENT))) {
        // skip movement
        new_state.anim_velocity = 0.0f;
        new_state.anim_distance = 0.0f;
        if (new_state.anim_pause_after_movement_ms > 0) {
          new_state.anim_pause_after_movement_ms -= delta_ms;
          if (new_state.anim_pause_after_movement_ms <= 0) {
            new_state.anim_pause_after_movement_ms = 0;
          }
        }
        ret.status = anim_custom_process_animation_result_status_t::SkipMovement;
      } else {
        // moving animation
        constexpr float DIR_EPSILON = 1e-3f;
        static_assert(MAX_DISTANCE_PER_MOVEMENT_PART > 0);
        const float movement_part = get_movement_part_from_radius(current_config.movement_radius);
        bool end_movement = false;
        if (current_state.row_state == animation_state_row_t::Idle) {
          // start movement
          const auto min_movement =
              current_config.movement_radius <= SMALL_MAX_DISTANCE_PER_MOVEMENT_PART.max_distance
                  ? (fmovement_radius / movement_part / SMALL_MAX_DISTANCE_PER_MOVEMENT_PART.part) + 1
                  : (fmovement_radius / movement_part / movement_part) + 1;
          float max_move_distance = fmovement_radius / movement_part;
          max_move_distance = max_move_distance <= min_movement ? min_movement : max_move_distance;

          assert(max_move_distance >= 0);
          assert(min_movement >= 0);
          new_state.anim_distance = static_cast<float>(
              ctx._rng.range(static_cast<uint32_t>(min_movement), static_cast<uint32_t>(max_move_distance)));

          if (anim_shm.movement_offset_x >= max_movement_offset_x_right) {
            // run against wall, change direction
            anim_shm.anim_direction = -1.0;
            anim_shm.movement_offset_x = max_movement_offset_x_right;
          } else if (anim_shm.movement_offset_x <= max_movement_offset_x_left) {
            // run against wall, change direction
            anim_shm.anim_direction = 1.0;
            anim_shm.movement_offset_x = max_movement_offset_x_left;
          } else {
            float toward_wall_bias = fabs(wall_distance);
            toward_wall_bias = toward_wall_bias >= 1.0f ? 1.0f : toward_wall_bias;
            toward_wall_bias = toward_wall_bias <= 0.0f ? 0.0f : toward_wall_bias;

            const int flip_direction_chance =
                current_config.movement_radius <= SMALL_MAX_DISTANCE_PER_MOVEMENT_PART.max_distance
                    ? SMALL_FLIP_DIRECTION_NEAR_WALL_PERCENT
                    : FLIP_DIRECTION_NEAR_WALL_PERCENT;

            assert(toward_wall_bias >= 0.0f);
            // change direction: chance drops at center, changes falloff steeper near walls
            const auto dir_chance = static_cast<uint32_t>(static_cast<float>(100 - flip_direction_chance + 10) *
                                                          (1.0f - pow(toward_wall_bias, 1.5f)));

            if (fabs(new_state.anim_last_direction) >= DIR_EPSILON) {
              anim_shm.anim_direction = (ctx._rng.range(0, 100) < dir_chance) ? -new_state.anim_last_direction
                                                                              : new_state.anim_last_direction;
            } else if (fabs(anim_shm.anim_direction) < DIR_EPSILON) {
              // idle: choose random start direction
              anim_shm.anim_direction = (ctx._rng.range(0, 100) < dir_chance) ? 1.0f : -1.0f;
            } else {
              if (wall_distance > (100.0f / static_cast<float>(flip_direction_chance))) {
                anim_shm.anim_direction = (ctx._rng.range(0, 100) < dir_chance) ? -1.0f : 1.0f;
              } else if (wall_distance < -(100.0f / static_cast<float>(flip_direction_chance))) {
                anim_shm.anim_direction = (ctx._rng.range(0, 100) < dir_chance) ? 1.0f : -1.0f;
              } else {
                anim_shm.anim_direction =
                    (ctx._rng.range(0, 100) < dir_chance) ? anim_shm.anim_direction : -anim_shm.anim_direction;
              }
            }
          }
          // start moving animation
          new_state.anim_velocity = anim_shm.anim_direction * static_cast<float>(current_config.movement_speed);
          ret = anim_custom_restart_animation(ctx, animation_state_row_t::StartMoving, animation_state_row_t::Moving,
                                              animation_state_row_t::EndMoving, new_animation_result, new_state,
                                              current_state, current_frames, current_config);
        } else if (current_state.row_state == animation_state_row_t::StartMoving) {
          if (conditions.continues_animation) {
            ret = anim_custom_start_or_process_animation(ctx, animation_state_row_t::Moving,
                                                         animation_state_row_t::EndMoving, new_animation_result,
                                                         new_state, current_state, current_frames, current_config);
            ret.status = anim_custom_process_animation_result_status_t::Updated;
          } else if (conditions.process_movement_animation) {
            ret = anim_custom_restart_animation(ctx, animation_state_row_t::Moving, animation_state_row_t::EndMoving,
                                                animation_state_row_t::Idle, new_animation_result, new_state,
                                                current_state, current_frames, current_config);
            ret.status = anim_custom_process_animation_result_status_t::Updated;
          }
        } else if (current_state.row_state == animation_state_row_t::Moving) {
          if (conditions.process_movement) {
            ret = anim_custom_process_animation(new_animation_result, new_state, current_state, current_frames);
            ret.status = anim_custom_process_animation_result_status_t::Moved;

            new_state.anim_distance -= fabs(new_state.anim_velocity);
            anim_shm.movement_offset_x += new_state.anim_velocity;
            // clamp walking/movement area
            if (anim_shm.movement_offset_x > max_movement_offset_x_right) {
              anim_shm.movement_offset_x = max_movement_offset_x_right;
              ret = anim_custom_restart_animation(ctx, animation_state_row_t::EndMoving, animation_state_row_t::Idle,
                                                  animation_state_row_t::Idle, new_animation_result, new_state,
                                                  current_state, current_frames, current_config);
              ret.status = anim_custom_process_animation_result_status_t::Stop;
            } else if (anim_shm.movement_offset_x < max_movement_offset_x_left) {
              anim_shm.movement_offset_x = max_movement_offset_x_left;
              ret = anim_custom_restart_animation(ctx, animation_state_row_t::EndMoving, animation_state_row_t::Idle,
                                                  animation_state_row_t::Idle, new_animation_result, new_state,
                                                  current_state, current_frames, current_config);
              ret.status = anim_custom_process_animation_result_status_t::Stop;
            }

            if (new_state.anim_distance <= 0 ||
                (fabs(new_state.anim_distance) < DIR_EPSILON || fabs(new_state.anim_velocity) < DIR_EPSILON)) {
              ret = anim_custom_restart_animation(ctx, animation_state_row_t::EndMoving, animation_state_row_t::Idle,
                                                  animation_state_row_t::Idle, new_animation_result, new_state,
                                                  current_state, current_frames, current_config);
              ret.status = anim_custom_process_animation_result_status_t::Stop;
            }

            end_movement = ret.status == anim_custom_process_animation_result_status_t::Stop;
          }
        } else if (current_state.row_state == animation_state_row_t::EndMoving) {
          end_movement = true;
        }

        if (end_movement) {
          if (conditions.continues_animation) {
            ret = anim_custom_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result,
                                                         new_state, current_state, current_frames, current_config);
          } else {
            ret = anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                                current_state, current_frames, current_config);
          }
          new_state.anim_last_direction = anim_shm.anim_direction;
          new_state.anim_velocity = 0.0f;
          anim_shm.anim_direction = 0.0;
          if (ret.row_state == animation_state_row_t::Idle && new_state.anim_distance <= 0) {
            assert(current_config.animation_speed_ms >= 0);
            assert(movement_part >= 0);
            const auto min_wait = (current_config.animation_speed_ms * current_config.movement_wait_factor) / 2;
            const auto max_wait = current_config.animation_speed_ms * current_config.movement_wait_factor;
            assert(min_wait >= 0);
            assert(max_wait >= 0);
            assert(max_wait >= min_wait);
            new_state.anim_pause_after_movement_ms =
                static_cast<int>(ctx._rng.range(static_cast<uint32_t>(min_wait), static_cast<uint32_t>(max_wait)));
            ret.status = anim_custom_process_animation_result_status_t::End;
          }
        }
      }
    }
  } else {
    // movement got disabled, back to idle
    if ((current_config.movement_speed <= 0 || current_config.movement_radius <= 0) && conditions.is_moving) {
      // back to idle
      ret = anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                          current_state, current_frames, current_config);
      new_state.anim_velocity = 0.0f;
      ret.status = anim_custom_process_animation_result_status_t::Stop;
    }
  }

  return ret;
}
static anim_next_frame_result_t anim_custom_idle_next_frame(animation_context_t& animation_ctx,
                                                            animation_state_t& state,
                                                            const anim_handle_key_press_result_t& trigger_result) {
  using namespace assets;

  assert(animation_ctx._input != BONGOCAT_NULLPTR);
  assert(animation_ctx._update != BONGOCAT_NULLPTR);
  animation_thread_context_t& ctx = animation_ctx.thread_context;
  [[maybe_unused]] const platform::input::input_context_t *input = animation_ctx._input;
  [[maybe_unused]] const platform::update::update_context_t *upd = animation_ctx._update;
  [[maybe_unused]] const platform::audio::audio_context_t *audio = animation_ctx._audio;
  auto& anim_shm = *ctx.shm;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm != BONGOCAT_NULLPTR);
  const auto current_state = state;
  const auto *input_shm = input ? input->shm.ptr : BONGOCAT_NULLPTR;
  const auto *update_shm = upd ? upd->shm.ptr : BONGOCAT_NULLPTR;
  const auto& current_animation_result = anim_shm.animation_player_result;
  [[maybe_unused]] const int anim_index = anim_shm.anim_index;
  const platform::timestamp_ms_t last_key_pressed_timestamp = get_last_activity_timestamp(input_shm, state);
  assert(get_current_animation(ctx).type == animation_t::type_t::Custom);
  const auto& current_frames = get_current_animation(ctx).custom;
  auto& evol = anim_shm.evolution;

  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;

  const auto conditions = get_anim_conditions(ctx, input, upd, audio, current_state, anim_shm.evolution,
                                              trigger_result.trigger, current_config);

  /// @TODO: make animation fsm

  const platform::timestamp_ms_t now = platform::get_current_time_ms();
  const platform::time_ms_t idle_sleep_timeout_ms = current_config.idle_sleep_timeout_sec * 1000L;
  assert(now >= last_key_pressed_timestamp);
  const auto sleep_timeout_by_latest_keypress_ms = now - last_key_pressed_timestamp;
  const auto sleep_timeout_by_awake_ms = now - ctx.shm->last_wakeup_timestamp;

  const bool start_boring = current_frames.feature_boring && SLEEP_BORING_PART > 0 &&
                            sleep_timeout_by_latest_keypress_ms >= idle_sleep_timeout_ms / SLEEP_BORING_PART &&
                            sleep_timeout_by_awake_ms >= idle_sleep_timeout_ms / SLEEP_BORING_PART &&
                            !conditions.is_dancing;

  switch (current_state.row_state) {
  case animation_state_row_t::Happy:
    if (current_frames.feature_writing_happy) {
      if (current_frames.feature_writing_toggle_frames && current_frames.happy.end_col == 0) {
        // animation for
        const bool stop_happy_kpm = current_state.row_state == animation_state_row_t::Happy &&
                                    conditions.release_frame_after_press && !conditions.continues_animation;
        if (stop_happy_kpm) {
          // back to idle
          anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                        current_state, current_frames, current_config);
        }
      }
      if (new_state.row_state == animation_state_row_t::Happy) {
        if (conditions.go_next_frame) {
          if (conditions.continue_writing) {
            anim_custom_start_or_process_animation(ctx, animation_state_row_t::StartWorking,
                                                   animation_state_row_t::Working, new_animation_result, new_state,
                                                   current_state, current_frames, current_config);
          } else {
            anim_custom_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                                   current_state, current_frames, current_config);
          }
        }
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
    break;
  case animation_state_row_t::StartMoving:
  case animation_state_row_t::Moving:
  case animation_state_row_t::EndMoving:
    if (current_frames.feature_moving) {
      anim_custom_handle_movement(ctx, input, upd, audio, new_animation_result, new_state, trigger_result,
                                  current_state, current_frames, current_config);
    }
    break;
  case animation_state_row_t::StartWorking:
    if (current_frames.feature_working) {
      if (conditions.go_next_frame) {
        anim_custom_start_or_process_animation(ctx, animation_state_row_t::Working, animation_state_row_t::EndWorking,
                                               new_animation_result, new_state, current_state, current_frames,
                                               current_config);
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
    break;
  case animation_state_row_t::Working:
    if (current_frames.feature_working) {
      if (conditions.go_next_frame) {
        if (update_shm && update_shm->cpu_active) {
          anim_custom_process_animation(new_animation_result, new_state, current_state, current_frames);
        } else {
          anim_custom_start_or_process_animation(ctx, animation_state_row_t::EndWorking, animation_state_row_t::Idle,
                                                 new_animation_result, new_state, current_state, current_frames,
                                                 current_config);
        }
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
    break;
  case animation_state_row_t::EndWorking:
    if (current_frames.feature_working) {
      if (conditions.go_next_frame) {
        anim_custom_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                               current_state, current_frames, current_config);
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
    break;
  case animation_state_row_t::Test:
    if (current_frames.feature_writing_toggle_frames) {
      const bool stop_test_animation = conditions.trigger_test_animation &&
                                       current_state.row_state == animation_state_row_t::Test &&
                                       conditions.release_test_frame;
      if (stop_test_animation) {
        // back to idle
        anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                      current_frames, current_config);
      }
    } else {
      if (current_config.idle_animation && conditions.go_next_frame) {
        anim_custom_process_animation(new_animation_result, new_state, current_state, current_frames);
      }
    }
    break;
  case animation_state_row_t::Idle: {
    if (current_config.idle_animation && conditions.go_next_frame) {
      anim_custom_process_animation(new_animation_result, new_state, current_state, current_frames);
    } else if (conditions.is_dancing && conditions.go_next_frame) {
      if (current_frames.feature_dancing) {
        anim_custom_process_animation(new_animation_result, new_state, current_state, current_frames);
      }
    }

    if (current_frames.feature_moving) {
      // Move Animation
      anim_custom_handle_movement(ctx, input, upd, audio, new_animation_result, new_state, trigger_result,
                                  current_state, current_frames, current_config);
    }

    if (current_frames.feature_sleep || current_frames.feature_boring) {
      // handle sleep
      const bool is_sleeping_time = current_config.enable_scheduled_sleep && is_sleep_time(current_config);

      // Idle Sleep
      if (conditions.check_for_idle_sleep) {
        if (!is_sleeping_time) {
          if (current_state.row_state == animation_state_row_t::Idle) {
            // start boring animation
            if (current_frames.feature_boring) {
              if (start_boring && !current_state.show_boring_animation_once) {
                anim_custom_restart_animation(ctx, animation_state_row_t::Boring, new_animation_result, new_state,
                                              current_state, current_frames, current_config);
                new_state.show_boring_animation_once = true;
                new_state.anim_last_direction = 0.0f;
              }
            }
          }

          // idle sleep
          if (current_frames.feature_sleep) {
            const bool go_to_idle_sleep =
                !conditions.is_dancing && (sleep_timeout_by_latest_keypress_ms >= idle_sleep_timeout_ms &&
                                           sleep_timeout_by_awake_ms >= idle_sleep_timeout_ms);
            if (go_to_idle_sleep) {
              if (current_state.row_state == animation_state_row_t::Idle || conditions.is_moving) {
                anim_custom_process_animation_result_t animation_result{.row_state = current_state.row_state};
                if (conditions.is_moving) {
                  if (conditions.go_next_frame) {
                    animation_result = anim_custom_start_or_process_animation(
                        ctx, animation_state_row_t::FallASleepIdle, animation_state_row_t::IdleSleep,
                        new_animation_result, new_state, current_state, current_frames, current_config);
                  }
                } else {
                  animation_result = anim_custom_restart_animation(
                      ctx, animation_state_row_t::FallASleepIdle, animation_state_row_t::IdleSleep,
                      animation_state_row_t::WakeUp, new_animation_result, new_state, current_state, current_frames,
                      current_config);
                }
                if (animation_result.row_state == animation_state_row_t::FallASleepIdle ||
                    animation_result.row_state == animation_state_row_t::IdleSleep ||
                    animation_result.row_state == animation_state_row_t::WakeUp) {
                  new_state.anim_last_direction = 0.0f;
                  new_state.show_boring_animation_once = false;
                }
              } else if (current_state.row_state == animation_state_row_t::Sleep) {
                if (conditions.go_next_frame) {
                  // process sleep animation
                  anim_custom_process_animation(new_animation_result, new_state, current_state, current_frames);
                }
              }
            } else {
              if (current_state.row_state == animation_state_row_t::IdleSleep) {
                // wake up
                if (conditions.go_next_frame) {
                  // end current sleep animation
                  anim_custom_process_animation_result_t animation_result{.row_state = current_state.row_state};
                  if (current_frames.feature_sleep_wake_up) {
                    animation_result = anim_custom_start_or_process_animation(
                        ctx, animation_state_row_t::WakeUp, animation_state_row_t::Idle, new_animation_result,
                        new_state, current_state, current_frames, current_config);
                  } else {
                    // no wake up animation
                    animation_result = anim_custom_start_or_process_animation(
                        ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                        current_frames, current_config);
                  }
                  if (animation_result.row_state == animation_state_row_t::WakeUp ||
                      animation_result.row_state == animation_state_row_t::Idle) {
                    ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
                  }
                }
              }
            }
          }
        }
      }

      // Sleep Mode
      if (current_frames.feature_sleep) {
        if (current_config.enable_scheduled_sleep) {
          if (is_sleeping_time) {
            if (new_state.row_state == animation_state_row_t::Idle) {
              anim_custom_restart_animation(ctx, animation_state_row_t::FallASleep, animation_state_row_t::Sleep,
                                            animation_state_row_t::WakeUp, new_animation_result, new_state,
                                            current_state, current_frames, current_config);
              new_state.anim_last_direction = 0.0f;
            } else if (state.row_state == animation_state_row_t::Sleep) {
              if (conditions.go_next_frame) {
                anim_custom_process_animation(new_animation_result, new_state, current_state, current_frames);
              }
            }
          } else {
            if (current_state.row_state == animation_state_row_t::Sleep) {
              // wake up
              if (conditions.go_next_frame) {
                // end current sleep animation
                anim_custom_start_or_process_animation(ctx, animation_state_row_t::WakeUp, animation_state_row_t::Idle,
                                                       new_animation_result, new_state, current_state, current_frames,
                                                       current_config);
                ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
              }
            }
          }
        } else {
          if (current_state.row_state == animation_state_row_t::Sleep) {
            // wake up
            if (conditions.go_next_frame) {
              if (current_frames.feature_sleep_wake_up) {
                // end current sleep animation
                anim_custom_start_or_process_animation(ctx, animation_state_row_t::WakeUp, animation_state_row_t::Idle,
                                                       new_animation_result, new_state, current_state, current_frames,
                                                       current_config);
                ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
              } else {
                // no wake up animation
                anim_custom_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result,
                                                       new_state, current_state, current_frames, current_config);
                ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
              }
            }
          }
        }
      }
    }
  } break;
  case animation_state_row_t::Writing: {
    if (current_frames.feature_writing) {
      if (conditions.continue_writing) {
        if (current_frames.feature_writing_toggle_frames) {
          // back to Idle Animation (after writing)
          const bool stop_writing = conditions.is_writing && conditions.release_frame_after_press;
          const bool stop_happy_kpm = current_state.row_state == animation_state_row_t::Happy &&
                                      conditions.release_frame_after_press && !conditions.continues_animation;
          if (stop_writing || stop_happy_kpm) {
            // back to idle
            anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                          current_state, current_frames, current_config);
          }
        } else {
          if (conditions.go_next_frame) {
            // loop writing animation
            const auto animation_result =
                anim_custom_process_animation(new_animation_result, new_state, current_state, current_frames);
            if ((animation_result.status == anim_custom_process_animation_result_status_t::End ||
                 animation_result.status == anim_custom_process_animation_result_status_t::Looped) &&
                !conditions.any_key_pressed) {
              // end writing
              anim_custom_restart_animation(ctx, animation_state_row_t::EndWriting, animation_state_row_t::Idle,
                                            animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                            current_frames, current_config);
            }
          }
        }
      } else {
        // cancel writing
        if (current_frames.feature_writing_toggle_frames) {
          if (conditions.release_frame_after_press) {
            anim_custom_restart_animation(ctx, animation_state_row_t::EndWriting, animation_state_row_t::Idle,
                                          animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                          current_frames, current_config);
          }
        } else {
          if (conditions.go_next_frame) {
            anim_custom_start_or_process_animation(ctx, animation_state_row_t::EndWriting, animation_state_row_t::Idle,
                                                   new_animation_result, new_state, current_state, current_frames,
                                                   current_config);
          }
        }
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
  } break;
  case animation_state_row_t::StartWriting:
    if (current_frames.feature_writing) {
      if (conditions.go_next_frame) {
        const auto animation_result = anim_custom_start_or_process_animation(
            ctx, animation_state_row_t::Writing, animation_state_row_t::EndWriting, new_animation_result, new_state,
            current_state, current_frames, current_config);
        if (animation_result.row_state == animation_state_row_t::Writing ||
            animation_result.row_state == animation_state_row_t::EndWriting) {
          // reset release counter after writing is started (for real)
          new_state.hold_frame_after_release = true;
          new_state.hold_frame_ms = 0;
        }
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
    break;
  case animation_state_row_t::EndWriting:
    if (current_frames.feature_writing) {
      if (conditions.go_next_frame) {
        // finish animation
        anim_custom_start_or_process_animation(ctx, animation_state_row_t::Idle,  // back to idle
                                               new_animation_result, new_state, current_state, current_frames,
                                               current_config);
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
    break;
  case animation_state_row_t::Sleep:
    if (current_frames.feature_sleep) {
      if (conditions.go_next_frame) {
        anim_custom_process_animation(new_animation_result, new_state, current_state, current_frames);
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
    break;
  case animation_state_row_t::IdleSleep:
    if (current_frames.feature_sleep) {
      if (conditions.go_next_frame) {
        anim_custom_process_animation(new_animation_result, new_state, current_state, current_frames);
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
    break;
  case animation_state_row_t::FallASleepIdle:
    if (current_frames.feature_sleep) {
      if (conditions.go_next_frame) {
        anim_custom_start_or_process_animation(ctx, animation_state_row_t::IdleSleep, animation_state_row_t::WakeUp,
                                               new_animation_result, new_state, current_state, current_frames,
                                               current_config);
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
    break;
  case animation_state_row_t::FallASleep:
    if (current_frames.feature_sleep) {
      if (conditions.go_next_frame) {
        anim_custom_start_or_process_animation(ctx, animation_state_row_t::Sleep, animation_state_row_t::WakeUp,
                                               new_animation_result, new_state, current_state, current_frames,
                                               current_config);
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
    break;
  case animation_state_row_t::WakeUp:
    if (current_frames.feature_sleep_wake_up) {
      if (conditions.go_next_frame) {
        // finish animation
        anim_custom_start_or_process_animation(ctx, animation_state_row_t::Idle,  // back to idle
                                               new_animation_result, new_state, current_state, current_frames,
                                               current_config);
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
    break;
  case animation_state_row_t::Boring:
    if (current_frames.feature_boring) {
      if (conditions.go_next_frame) {
        anim_custom_start_or_process_animation(ctx, animation_state_row_t::Idle,  // back to idle, when animation ended
                                               new_animation_result, new_state, current_state, current_frames,
                                               current_config);
        if (!start_boring) {
          new_state.show_boring_animation_once = false;
        }
      }
    }
    break;
  case animation_state_row_t::StartRunning:
    if (current_frames.feature_running) {
      if (conditions.go_next_frame_running) {
        anim_custom_start_or_process_animation(ctx, animation_state_row_t::Running, animation_state_row_t::EndRunning,
                                               new_animation_result, new_state, current_state, current_frames,
                                               current_config);
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
    break;
  case animation_state_row_t::Running:
    if (current_frames.feature_running) {
      if (conditions.go_next_frame_running) {
        if (update_shm && update_shm->cpu_active) {
          anim_custom_process_animation(new_animation_result, new_state, current_state, current_frames);
        } else {
          anim_custom_start_or_process_animation(ctx, animation_state_row_t::EndRunning, animation_state_row_t::Idle,
                                                 new_animation_result, new_state, current_state, current_frames,
                                                 current_config);
        }
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
    break;
  case animation_state_row_t::EndRunning:
    if (current_frames.feature_running) {
      if (conditions.go_next_frame_running) {
        anim_custom_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                               current_state, current_frames, current_config);
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
    break;
  case animation_state_row_t::StartEvolution:
    if (current_frames.feature_evolving) {
      if (conditions.go_next_frame) {
        const auto animation_result = anim_custom_start_or_process_animation(
            ctx, animation_state_row_t::Evolution, animation_state_row_t::AfterEvolution, new_animation_result,
            new_state, current_state, current_frames, current_config);
        if (animation_result.row_state == animation_state_row_t::Evolution ||
            animation_result.row_state == animation_state_row_t::AfterEvolution) {
          if (evol._evolution_pending_animation_index >= 0) {
            evol._swap_animation = true;
            trigger_reload_animation(animation_ctx);
          }
        }
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
    break;
  case animation_state_row_t::Evolution:
    if (current_frames.feature_evolving) {
      if (conditions.go_next_frame) {
        if (conditions.is_evolving) {
          auto animation_result =
              anim_custom_process_animation(new_animation_result, new_state, current_state, current_frames);
          // @TODO: make Evolution result in End instead of Looped
          if (animation_result.status == anim_custom_process_animation_result_status_t::End ||
              animation_result.status == anim_custom_process_animation_result_status_t::Looped) {
            if (evol._evolution_pending_animation_index >= 0) {
              animation_result.status = anim_custom_process_animation_result_status_t::End;
              evol._swap_animation = true;
              trigger_reload_animation(animation_ctx);
            }
          }
        } else {
          anim_custom_start_or_process_animation(ctx, animation_state_row_t::AfterEvolution,
                                                 animation_state_row_t::Idle, new_animation_result, new_state,
                                                 current_state, current_frames, current_config);
        }
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
    break;
  case animation_state_row_t::AfterEvolution:
    if (current_frames.feature_evolving) {
      if (conditions.go_next_frame) {
        anim_custom_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                               current_state, current_frames, current_config);
      }
    } else {
      anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
    break;
  }

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}
static anim_next_frame_result_t
anim_custom_key_pressed_next_frame(animation_thread_context_t& ctx, animation_state_t& state,
                                   [[maybe_unused]] const platform::input::input_context_t *input,
                                   [[maybe_unused]] const platform::update::update_context_t *upd,
                                   [[maybe_unused]] const platform::audio::audio_context_t *audio,
                                   [[maybe_unused]] const animation_trigger_t& trigger) {
  using namespace assets;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm != BONGOCAT_NULLPTR);
  animation_shared_memory_t& anim_shm = *ctx.shm;
  const auto *input_shm = input ? input->shm.ptr : BONGOCAT_NULLPTR;
  // const auto* update_shm = upd ? upd->shm.ptr : BONGOCAT_NULLPTR;
  const auto current_state = state;
  const auto& current_animation_result = anim_shm.animation_player_result;
  [[maybe_unused]] const int anim_index = anim_shm.anim_index;
  assert(get_current_animation(ctx).type == animation_t::type_t::Custom);
  const auto& current_frames = get_current_animation(ctx).custom;

  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;

  const auto conditions =
      get_anim_conditions(ctx, input, upd, audio, current_state, anim_shm.evolution, trigger, current_config);

  bool show_happy = false;
  if (current_frames.feature_writing_happy) {
    if (input_shm && input_shm->kpm > 0) {
      if (current_config.happy_kpm > 0 && input_shm->kpm >= current_config.happy_kpm) {
        show_happy = CUSTOM_HAPPY_CHANCE_PERCENT >= 100 || ctx._rng.range(0, 99) < CUSTOM_HAPPY_CHANCE_PERCENT;
      }
    }
  }

  // in Writing mode/start writing
  switch (current_state.row_state) {
  case animation_state_row_t::StartMoving:
  case animation_state_row_t::Moving:
  case animation_state_row_t::EndMoving:
    // moving is handle in anim_custom_handle_movement
    break;
  case animation_state_row_t::Happy:
    // end happy animation in idle
    break;
  case animation_state_row_t::Test:
  case animation_state_row_t::Boring:
  case animation_state_row_t::Idle:
    if (current_frames.feature_writing_happy && show_happy) {
      // show happy animation (KPM)
      anim_custom_restart_animation(ctx, animation_state_row_t::Happy, animation_state_row_t::Writing,
                                    animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    } else if (current_frames.feature_writing) {
      // start writing
      const auto animation_result = anim_custom_restart_animation(
          ctx, animation_state_row_t::StartWriting, animation_state_row_t::Writing, animation_state_row_t::EndWriting,
          new_animation_result, new_state, current_state, current_frames, current_config);
      if (current_frames.feature_writing_toggle_frames_random &&
          animation_result.row_state == animation_state_row_t::Writing &&
          (animation_result.status == anim_custom_process_animation_result_status_t::Started ||
           animation_result.status == anim_custom_process_animation_result_status_t::NextAnimationStarted ||
           animation_result.status == anim_custom_process_animation_result_status_t::Looped) &&
          current_frames.writing.valid && current_frames.writing.start_col >= 0 &&
          current_frames.writing.end_col >= 0) {
        new_animation_result.sprite_sheet_col =
            static_cast<int32_t>(ctx._rng.range(static_cast<uint32_t>(current_frames.writing.start_col),
                                                static_cast<uint32_t>(current_frames.writing.end_col)));
      }
      if (animation_result.row_state == animation_state_row_t::Writing ||
          animation_result.row_state == animation_state_row_t::EndWriting) {
        // reset release counter after writing is started (for real)
        new_state.hold_frame_after_release = true;
        new_state.hold_frame_ms = 0;
      }
    }
    break;
  case animation_state_row_t::StartWriting:
    // start end writing and process animation in anim_custom_idle_next_frame
    break;
  case animation_state_row_t::Writing:
    if (current_frames.feature_writing) {
      if (current_frames.feature_writing_happy && show_happy && conditions.is_writing) {
        // show happy animation (KPM)
        anim_custom_restart_animation(ctx, animation_state_row_t::Happy, animation_state_row_t::Writing,
                                      animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                      current_frames, current_config);
        new_state.hold_frame_ms = 0;
      } else if (current_frames.feature_writing_happy && current_state.row_state == animation_state_row_t::Happy) {
        // wait for happy animation to end
        new_state.hold_frame_ms = 0;
      } else if (current_frames.feature_writing_toggle_frames) {
        // keep writing
        anim_custom_process_animation(new_animation_result, new_state, current_state, current_frames);
      } else {
        // reset hold frame so we can continue writing
        new_state.hold_frame_ms = 0;
        // start end writing and process animation in anim_custom_idle_next_frame
      }
    }
    break;
  case animation_state_row_t::EndWriting:
    // start end writing and process animation in anim_custom_idle_next_frame
    break;
  case animation_state_row_t::FallASleep:
  case animation_state_row_t::FallASleepIdle:
  case animation_state_row_t::Sleep:
  case animation_state_row_t::IdleSleep:
    if (conditions.is_idle_sleep) {
      anim_custom_process_animation_result_t animation_result{.row_state = current_state.row_state};
      if (current_frames.feature_sleep_wake_up) {
        // wake up, end current sleep animation
        animation_result = anim_custom_restart_animation(
            ctx, animation_state_row_t::WakeUp, animation_state_row_t::Idle, animation_state_row_t::Idle,
            new_animation_result, new_state, current_state, current_frames, current_config);
      } else {
        // no wake up animation
        animation_result = anim_custom_restart_animation(ctx, animation_state_row_t::Idle, new_animation_result,
                                                         new_state, current_state, current_frames, current_config);
      }
      if (animation_result.row_state == animation_state_row_t::Idle) {
        ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
      }
    }
    break;
  case animation_state_row_t::WakeUp:
    // process animation in anim_custom_idle_next_frame
    break;
  case animation_state_row_t::StartWorking:
  case animation_state_row_t::Working:
  case animation_state_row_t::EndWorking:
    // start end working and process animation in anim_custom_idle_next_frame
    break;
  case animation_state_row_t::StartRunning:
  case animation_state_row_t::Running:
  case animation_state_row_t::EndRunning:
    // start end running and process animation in anim_custom_idle_next_frame
    break;
  case animation_state_row_t::StartEvolution:
  case animation_state_row_t::Evolution:
  case animation_state_row_t::AfterEvolution:
    // start end working and process animation in anim_custom_evolving_next_frame
    break;
  }

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}

static anim_next_frame_result_t
anim_custom_working_next_frame(animation_thread_context_t& ctx,
                               [[maybe_unused]] const platform::input::input_context_t *input,
                               [[maybe_unused]] const platform::update::update_context_t *upd,
                               [[maybe_unused]] const platform::audio::audio_context_t *audio, animation_state_t& state,
                               const animation_trigger_t& trigger) {
  using namespace assets;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm != BONGOCAT_NULLPTR);
  animation_shared_memory_t& anim_shm = *ctx.shm;
  // const auto* input_shm = input ? input->shm.ptr : BONGOCAT_NULLPTR;
  const auto *update_shm = upd ? upd->shm.ptr : BONGOCAT_NULLPTR;
  // const auto *audio_shm = audio ? audio->shm.ptr : BONGOCAT_NULLPTR;
  const auto current_state = state;
  const auto& current_animation_result = anim_shm.animation_player_result;
  [[maybe_unused]] const int anim_index = anim_shm.anim_index;
  // const platform::timestamp_ms_t last_key_pressed_timestamp = input_shm ? input_shm->last_key_pressed_timestamp :
  // platform::get_current_time_ms();
  assert(get_current_animation(ctx).type == animation_t::type_t::Custom);
  const auto& current_frames = get_current_animation(ctx).custom;

  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;

  const auto conditions =
      get_anim_conditions(ctx, input, upd, audio, current_state, anim_shm.evolution, trigger, current_config);

  /// @TODO: use state machine for animation (states)

  if (current_frames.feature_working) {
    if (conditions.process_working_animation) {
      // toggle frame, show attack animation
      const bool start_above_threshold = current_config.cpu_threshold >= platform::ENABLED_MIN_CPU_PERCENT &&
                                         (update_shm && update_shm->avg_cpu_usage >= current_config.cpu_threshold);
      const bool above_threshold = current_config.cpu_threshold >= platform::ENABLED_MIN_CPU_PERCENT &&
                                   (update_shm && (update_shm->avg_cpu_usage >= current_config.cpu_threshold ||
                                                   update_shm->max_cpu_usage >= current_config.cpu_threshold));
      const bool lower_threshold = current_config.cpu_threshold >= platform::ENABLED_MIN_CPU_PERCENT &&
                                   (update_shm && update_shm->avg_cpu_usage < current_config.cpu_threshold &&
                                    update_shm->max_cpu_usage < current_config.cpu_threshold);
      if (start_above_threshold && conditions.is_idle_sleep && conditions.ready_to_work) {
        // wake up from working
        anim_custom_process_animation_result_t animation_result{.row_state = current_state.row_state};
        if (current_frames.feature_sleep_wake_up) {
          // wake up, end current sleep animation
          animation_result = anim_custom_restart_animation(
              ctx, animation_state_row_t::WakeUp, animation_state_row_t::StartWorking, animation_state_row_t::Idle,
              new_animation_result, new_state, current_state, current_frames, current_config);
        } else {
          // no wake up animation
          animation_result =
              anim_custom_restart_animation(ctx, animation_state_row_t::StartWorking, new_animation_result, new_state,
                                            current_state, current_frames, current_config);
        }
        if (animation_result.row_state != animation_state_row_t::IdleSleep) {
          ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();
        }
        BONGOCAT_LOG_VERBOSE("Start Working: %d %d; %d%%", above_threshold, lower_threshold,
                             update_shm ? update_shm->avg_cpu_usage : 0.0);
      } else if (start_above_threshold && conditions.ready_to_work) {
        anim_custom_restart_animation(ctx, animation_state_row_t::StartWorking, animation_state_row_t::Working,
                                      animation_state_row_t::EndWorking, new_animation_result, new_state, current_state,
                                      current_frames, current_config);
        BONGOCAT_LOG_VERBOSE("Start Working: %d %d; %d%%", above_threshold, lower_threshold,
                             update_shm ? update_shm->avg_cpu_usage : 0.0);
      } else if (above_threshold) {
        if (conditions.is_working) {
          if (update_shm) {
            if (update_shm->cpu_active && current_state.row_state == animation_state_row_t::StartWorking) {
              anim_custom_start_or_process_animation(ctx, animation_state_row_t::Working,
                                                     animation_state_row_t::EndWorking, new_animation_result, new_state,
                                                     current_state, current_frames, current_config);
            } else if (!update_shm->cpu_active && (current_state.row_state == animation_state_row_t::StartWorking ||
                                                   state.row_state == animation_state_row_t::Working)) {
              // end working, cool down
              anim_custom_start_or_process_animation(ctx, animation_state_row_t::EndWorking,
                                                     animation_state_row_t::Idle, new_animation_result, new_state,
                                                     current_state, current_frames, current_config);
            } else if (!update_shm->cpu_active && current_state.row_state == animation_state_row_t::EndWorking) {
              // back to idle
              anim_custom_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                                     current_state, current_frames, current_config);
            }
          }
        }
      } else if (lower_threshold) {
        // End Working
        if (conditions.is_working && current_state.row_state != animation_state_row_t::EndMoving) {
          if (conditions.go_next_frame) {
            // end working, cool down
            anim_custom_start_or_process_animation(ctx, animation_state_row_t::EndWorking, animation_state_row_t::Idle,
                                                   new_animation_result, new_state, current_state, current_frames,
                                                   current_config);
            BONGOCAT_LOG_VERBOSE("Stop Working: %d %d; %d%%", above_threshold, lower_threshold,
                                 update_shm ? update_shm->avg_cpu_usage : 0.0);
          }
        }
      } else {
        // Cancel Working
        if (conditions.is_working && current_state.row_state != animation_state_row_t::EndMoving &&
            (update_shm && !update_shm->cpu_active)) {
          // back to idle
          anim_custom_start_or_process_animation(ctx, animation_state_row_t::EndMoving, animation_state_row_t::Idle,
                                                 new_animation_result, new_state, current_state, current_frames,
                                                 current_config);
          BONGOCAT_LOG_VERBOSE("Stop Working: %d %d; %d%%", above_threshold, lower_threshold,
                               update_shm ? update_shm->avg_cpu_usage : 0.0);
        }
      }
    }
  } else {
    // Cancel Working
    if (conditions.is_working && update_shm && !update_shm->cpu_active) {
      // back to idle
      anim_custom_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                             current_state, current_frames, current_config);
    }
  }

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}

static anim_next_frame_result_t
anim_custom_running_next_frame(animation_thread_context_t& ctx, const platform::input::input_context_t *input,
                               const platform::update::update_context_t *upd,
                               [[maybe_unused]] const platform::audio::audio_context_t *audio, animation_state_t& state,
                               const animation_trigger_t& trigger) {
  using namespace assets;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm != BONGOCAT_NULLPTR);
  animation_shared_memory_t& anim_shm = *ctx.shm;
  // const auto* input_shm = input ? input->shm.ptr : BONGOCAT_NULLPTR;
  const auto *update_shm = upd ? upd->shm.ptr : BONGOCAT_NULLPTR;
  const auto current_state = state;
  const auto& current_animation_result = anim_shm.animation_player_result;
  [[maybe_unused]] const int anim_index = anim_shm.anim_index;
  // const platform::timestamp_ms_t last_key_pressed_timestamp = input_shm.last_key_pressed_timestamp;
  assert(get_current_animation(ctx).type == animation_t::type_t::Custom);
  const auto& current_frames = get_current_animation(ctx).custom;

  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;

  const auto conditions =
      get_anim_conditions(ctx, input, upd, audio, current_state, anim_shm.evolution, trigger, current_config);

  /// @TODO: use state machine for animation (states)

  if (current_frames.feature_running) {
    if (conditions.process_running_animation) {
      // toggle frame, show running animation
      const bool start_above_threshold = current_config.cpu_threshold >= platform::ENABLED_MIN_CPU_PERCENT &&
                                         (update_shm && update_shm->avg_cpu_usage >= current_config.cpu_threshold);
      const bool above_threshold = current_config.cpu_threshold >= platform::ENABLED_MIN_CPU_PERCENT &&
                                   (update_shm && (update_shm->avg_cpu_usage >= current_config.cpu_threshold ||
                                                   update_shm->max_cpu_usage >= current_config.cpu_threshold));
      const bool lower_threshold = current_config.cpu_threshold >= platform::ENABLED_MIN_CPU_PERCENT &&
                                   (update_shm && (update_shm->avg_cpu_usage < current_config.cpu_threshold &&
                                                   update_shm->max_cpu_usage < current_config.cpu_threshold));

      if (start_above_threshold && conditions.ready_to_work) {
        anim_custom_restart_animation(ctx, animation_state_row_t::StartRunning, animation_state_row_t::Running,
                                      animation_state_row_t::EndRunning, new_animation_result, new_state, current_state,
                                      current_frames, current_config);
        BONGOCAT_LOG_VERBOSE("Start Running: %d %d; %d%%", above_threshold, lower_threshold,
                             update_shm ? update_shm->avg_cpu_usage : 0.0);
      } else if (above_threshold && conditions.is_running) {
        if (update_shm) {
          if (update_shm->cpu_active && current_state.row_state == animation_state_row_t::StartRunning) {
            anim_custom_start_or_process_animation(ctx, animation_state_row_t::Running,
                                                   animation_state_row_t::EndRunning, new_animation_result, new_state,
                                                   current_state, current_frames, current_config);
          } else if (!update_shm->cpu_active && (current_state.row_state == animation_state_row_t::StartRunning ||
                                                 state.row_state == animation_state_row_t::Running)) {
            // end running, cool down
            anim_custom_start_or_process_animation(ctx, animation_state_row_t::EndRunning,
                                                   animation_state_row_t::Running, new_animation_result, new_state,
                                                   current_state, current_frames, current_config);
          } else if (!update_shm->cpu_active && current_state.row_state == animation_state_row_t::EndRunning) {
            // back to idle
            anim_custom_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                                   current_state, current_frames, current_config);
          }
        }
      } else if (lower_threshold) {
        // End Running
        if (conditions.is_running && current_state.row_state != animation_state_row_t::EndRunning) {
          if (conditions.go_next_frame_running) {
            // end running, cool down
            anim_custom_start_or_process_animation(ctx, animation_state_row_t::EndRunning, animation_state_row_t::Idle,
                                                   new_animation_result, new_state, current_state, current_frames,
                                                   current_config);
            BONGOCAT_LOG_VERBOSE("Stop Running: %d %d; %d%%", above_threshold, lower_threshold,
                                 update_shm ? update_shm->avg_cpu_usage : 0.0);
          }
        }
      } else {
        // Cancel Running
        if (conditions.is_running && current_state.row_state != animation_state_row_t::EndRunning &&
            (update_shm && !update_shm->cpu_active)) {
          // back to idle
          anim_custom_start_or_process_animation(ctx, animation_state_row_t::EndRunning, animation_state_row_t::Idle,
                                                 new_animation_result, new_state, current_state, current_frames,
                                                 current_config);
          BONGOCAT_LOG_VERBOSE("Stop Running: %d %d; %d%%", above_threshold, lower_threshold,
                               update_shm ? update_shm->avg_cpu_usage : 0.0);
        }
      }
    }
  } else {
    // Cancel Running
    if (conditions.is_running && update_shm && !update_shm->cpu_active) {
      // back to idle
      anim_custom_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                             current_state, current_frames, current_config);
    }
  }

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}

static anim_next_frame_result_t anim_custom_evolving_next_frame(animation_context_t& animation_ctx,
                                                                animation_state_t& state,
                                                                const animation_trigger_t& trigger) {
  using namespace assets;

  animation_thread_context_t& ctx = animation_ctx.thread_context;
  [[maybe_unused]] const platform::input::input_context_t *input = animation_ctx._input;
  [[maybe_unused]] const platform::update::update_context_t *upd = animation_ctx._update;
  [[maybe_unused]] const platform::audio::audio_context_t *audio = animation_ctx._audio;
  auto& anim_shm = *ctx.shm;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm);
  const auto current_state = state;
  const auto& current_animation_result = anim_shm.animation_player_result;
  [[maybe_unused]] const int anim_index = anim_shm.anim_index;
  // const platform::timestamp_ms_t last_key_pressed_timestamp = input_shm.last_key_pressed_timestamp;
  assert(get_current_animation(ctx).type == animation_t::type_t::Custom);
  const auto& current_frames = get_current_animation(ctx).custom;
  auto& evol = anim_shm.evolution;

  auto new_animation_result = anim_shm.animation_player_result;
  auto new_state = state;

  const auto conditions =
      get_anim_conditions(ctx, input, upd, audio, current_state, anim_shm.evolution, trigger, current_config);

  /// @TODO: use state machine for animation (states)

  /// @TODO: add animation process for custom evolution sprite
  if (current_frames.feature_evolving) {
    if (!conditions.is_evolving && conditions.start_evolving) {
      anim_custom_restart_animation(ctx, animation_state_row_t::StartEvolution, animation_state_row_t::Evolution,
                                    animation_state_row_t::AfterEvolution, new_animation_result, new_state,
                                    current_state, current_frames, current_config);
      BONGOCAT_LOG_VERBOSE("Start Evolving");
    } else if (conditions.process_evolving_animation) {
      // evolving
      if (current_state.swap_animation_done) {
        if (current_state.row_state == animation_state_row_t::StartEvolution ||
            current_state.row_state == animation_state_row_t::Evolution) {
          anim_custom_start_or_process_animation(ctx, animation_state_row_t::AfterEvolution,
                                                 animation_state_row_t::Idle, new_animation_result, new_state,
                                                 current_state, current_frames, current_config);
        } else if (current_state.row_state == animation_state_row_t::AfterEvolution) {
          // back to idle
          anim_custom_start_or_process_animation(ctx, animation_state_row_t::Idle, animation_state_row_t::Idle,
                                                 new_animation_result, new_state, current_state, current_frames,
                                                 current_config);
        }
        new_state.swap_animation_done = false;
        BONGOCAT_LOG_VERBOSE("After Evolving");
      } else {
        // continues animations
        if (conditions.process_evolving_animation && !evol._swap_animation) {
          if (current_state.row_state == animation_state_row_t::StartEvolution) {
            const auto animation_result = anim_custom_start_or_process_animation(
                ctx, animation_state_row_t::Evolution, animation_state_row_t::AfterEvolution, new_animation_result,
                new_state, current_state, current_frames, current_config);
            if (animation_result.row_state == animation_state_row_t::Evolution ||
                current_state.row_state == animation_state_row_t::AfterEvolution) {
              if (evol._evolution_pending_animation_index >= 0) {
                evol._swap_animation = true;
                trigger_reload_animation(animation_ctx);
              }
            }
          } else if (state.row_state == animation_state_row_t::Evolution) {
            // end evol, cool down
            const auto animation_result = anim_custom_start_or_process_animation(
                ctx, animation_state_row_t::AfterEvolution, animation_state_row_t::Idle, new_animation_result,
                new_state, current_state, current_frames, current_config);
            if (animation_result.row_state == animation_state_row_t::AfterEvolution) {
              // has still pending evolution ? (no "StartEvolution" animation)
              if (evol._evolution_pending_animation_index >= 0) {
                evol._swap_animation = true;
                trigger_reload_animation(animation_ctx);
              }
            }
          } else if (current_state.row_state == animation_state_row_t::AfterEvolution) {
            // back to idle
            anim_custom_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                                   current_state, current_frames, current_config);
          } else if (conditions.process_evolving_animation && evol._swap_animation) {
            // cancel evol ? -- no animation for evol
            evol._swap_animation = false;
          }
        }
      }
    } else if (current_state.swap_animation_done) {
      // animation change is done, but no after animation, yet ?
      new_state.swap_animation_done = false;
      anim_custom_restart_animation(ctx, animation_state_row_t::AfterEvolution, animation_state_row_t::Idle,
                                    animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                    current_frames, current_config);
    }
  } else {
    // Cancel Working
    if (!conditions.is_evolving) {
      // back to idle
      anim_custom_start_or_process_animation(ctx, animation_state_row_t::Idle, new_animation_result, new_state,
                                             current_state, current_frames, current_config);
    }
  }

  return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                     current_state, current_config);
}
static anim_next_frame_result_t anim_custom_audio_peak_next_frame(animation_thread_context_t& ctx,
                                                                  animation_state_t& state) {
  using namespace assets;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm);
  animation_shared_memory_t& anim_shm = *ctx.shm;
  assert(get_current_animation(ctx).type == animation_t::type_t::Custom);
  const auto& current_frames = get_current_animation(ctx).custom;
  // only start happy from idle
  if (!current_frames.feature_writing_happy || !current_frames.happy.valid ||
      state.row_state != animation_state_row_t::Idle) {
    return {};
  }

  if (current_frames.feature_dancing) {
    const auto current_state = state;
    const auto& current_animation_result = anim_shm.animation_player_result;
    auto new_animation_result = anim_shm.animation_player_result;
    auto new_state = state;
    anim_custom_restart_animation(ctx, animation_state_row_t::Happy, animation_state_row_t::Idle,
                                  animation_state_row_t::Idle, new_animation_result, new_state, current_state,
                                  current_frames, current_config);

    return anim_update_animation_state(anim_shm, state, new_animation_result, new_state, current_animation_result,
                                       current_state, current_config);
  }

  return {};
}
#endif

static anim_next_frame_result_t anim_handle_idle_animation(animation_context_t& animation_ctx, animation_state_t& state,
                                                           const anim_handle_key_press_result_t& trigger_result) {
  using namespace assets;

  animation_thread_context_t& ctx = animation_ctx.thread_context;
  [[maybe_unused]] const platform::input::input_context_t *input = animation_ctx._input;
  [[maybe_unused]] const platform::update::update_context_t *upd = animation_ctx._update;
  [[maybe_unused]] const platform::audio::audio_context_t *audio = animation_ctx._audio;
  const animation_shared_memory_t& anim_shm = *ctx.shm;
  // const auto& input_shm = *input.shm;
  // auto& animation_player_data = anim_shm.animation_player_data;
  // const int current_frame = animation_player_data.frame_index;
  // const int current_row = animation_player_data.sprite_sheet_row;
  // const animation_state_row_t current_row_state = state.row_state;
  // const int anim_index = anim_shm.anim_index;

  switch (anim_shm.anim_type) {
  case config::config_animation_sprite_sheet_layout_t::None:
    break;
  case config::config_animation_sprite_sheet_layout_t::Bongocat: {
#ifdef FEATURE_BONGOCAT_EMBEDDED_ASSETS
    return anim_bongocat_idle_next_frame(ctx, input, upd, audio, state, trigger_result);
#endif
  } break;
  case config::config_animation_sprite_sheet_layout_t::Dm: {
#ifdef FEATURE_ENABLE_DM_EMBEDDED_ASSETS
    return anim_dm_idle_next_frame(ctx, input, upd, audio, state, trigger_result);
#endif
  } break;
  case config::config_animation_sprite_sheet_layout_t::Pkmn: {
#ifdef FEATURE_PKMN_EMBEDDED_ASSETS
    return anim_pkmn_idle_next_frame(ctx, input, upd, audio, state, trigger_result);
#endif
  } break;
  case config::config_animation_sprite_sheet_layout_t::MsAgent: {
#ifdef FEATURE_MS_AGENT_EMBEDDED_ASSETS
    return anim_ms_agent_idle_next_frame(ctx, input, upd, audio, state, trigger_result);
#endif
  } break;
  case config::config_animation_sprite_sheet_layout_t::Custom: {
#ifdef FEATURE_CUSTOM_SPRITE_SHEETS_ANIMATION
    return anim_custom_idle_next_frame(animation_ctx, state, trigger_result);
#endif
  } break;
  }
  return {};
}

static anim_next_frame_result_t anim_handle_audio_peak(animation_context_t& animation_ctx, animation_state_t& state) {
  [[maybe_unused]] animation_thread_context_t& ctx = animation_ctx.thread_context;
  assert(ctx.shm != BONGOCAT_NULLPTR);
  const animation_shared_memory_t& anim_shm = *ctx.shm;

  switch (anim_shm.anim_type) {
  case config::config_animation_sprite_sheet_layout_t::None:
  case config::config_animation_sprite_sheet_layout_t::Bongocat:
  case config::config_animation_sprite_sheet_layout_t::Pkmn:
    // no happy animation (frames)
    break;
  case config::config_animation_sprite_sheet_layout_t::Dm: {
#ifdef FEATURE_ENABLE_DM_EMBEDDED_ASSETS
    return anim_dm_audio_peak_next_frame(ctx, state);
#endif
  } break;
  case config::config_animation_sprite_sheet_layout_t::MsAgent: {
#ifdef FEATURE_MS_AGENT_EMBEDDED_ASSETS
    return anim_ms_agent_audio_peak_next_frame(ctx, state);
#endif
  } break;
  case config::config_animation_sprite_sheet_layout_t::Custom: {
#ifdef FEATURE_CUSTOM_SPRITE_SHEETS_ANIMATION
    return anim_custom_audio_peak_next_frame(ctx, state);
#endif
  } break;
  }
  return {};
}

static void anim_update_audio_state([[maybe_unused]] animation_context_t& animation_ctx, animation_state_t& state) {
#ifdef BONGOCAT_ENABLE_AUDIO_MODULE
  if (animation_ctx._audio == BONGOCAT_NULLPTR) {
    state.audio_speed_factor = 1.0;
    state.audio_beat_sync = false;
    return;
  }
  platform::audio::audio_context_t& audio = *animation_ctx._audio;
  if (!audio.shm) {
    state.audio_speed_factor = 1.0;
    state.audio_beat_sync = false;
    return;
  }
  const auto& audio_shm = *audio.shm;
  state.audio_speed_factor = audio_shm.active && audio_shm.speed_factor > 0.0 ? audio_shm.speed_factor : 1.0;
  state.audio_beat_sync = audio_shm.active && audio_shm.beat_sync;
#else
  state.audio_speed_factor = 1.0;
  state.audio_beat_sync = false;
#endif
}

static anim_handle_key_press_result_t anim_handle_animation_trigger(animation_context_t& animation_ctx,
                                                                    animation_state_t& state,
                                                                    const animation_trigger_t& trigger) {
  using namespace assets;

  animation_thread_context_t& ctx = animation_ctx.thread_context;
  [[maybe_unused]] const platform::input::input_context_t *input = animation_ctx._input;
  [[maybe_unused]] const platform::update::update_context_t *upd = animation_ctx._update;
  [[maybe_unused]] const platform::audio::audio_context_t *audio = animation_ctx._audio;

  // read-only config
  assert(ctx._local_copy_config != BONGOCAT_NULLPTR);
  assert(ctx.shm != BONGOCAT_NULLPTR);
  assert(animation_ctx._config != BONGOCAT_NULLPTR);
  const config::config_t& current_config = *ctx._local_copy_config;

  assert(ctx.shm != BONGOCAT_NULLPTR);
  const animation_shared_memory_t& anim_shm = *ctx.shm;
  // const auto& input_shm = *input.shm;
  const auto current_state = state;
  // const auto& current_animation_result = anim_shm.animation_player_result;
  [[maybe_unused]] const int anim_index = anim_shm.anim_index;

  const auto conditions =
      get_anim_conditions(ctx, input, upd, audio, current_state, anim_shm.evolution, trigger, current_config);

  anim_next_frame_result_t update_frame_result{};

  // audio: update speed factor (BPM) and show happy animation on peak
  // (AudioUpdate itself only wakes up the animation thread, idle animation gets processed in
  // anim_handle_idle_animation)
  if (has_flag(trigger.anim_cause, trigger_animation_cause_mask_t::AudioUpdate) ||
      has_flag(trigger.anim_cause, trigger_animation_cause_mask_t::AudioPeak) ||
      has_flag(trigger.anim_cause, trigger_animation_cause_mask_t::AudioStop)) {
    anim_update_audio_state(animation_ctx, state);
  }
  if (has_flag(trigger.anim_cause, trigger_animation_cause_mask_t::AudioPeak) && !conditions.any_key_pressed &&
      !conditions.is_evolving && conditions.is_dancing) {
    update_frame_result = anim_handle_audio_peak(animation_ctx, state);
    if (update_frame_result.frame_changed) {
      BONGOCAT_LOG_VERBOSE("Audio peak detected - switching to happy frame %d", update_frame_result.new_col);
    }
  }

  if (has_flag(trigger.anim_cause, trigger_animation_cause_mask_t::CpuUpdate)) {
    // handle working animation
    switch (anim_shm.anim_type) {
    case config::config_animation_sprite_sheet_layout_t::None:
      break;
    case config::config_animation_sprite_sheet_layout_t::Bongocat:
      break;
    case config::config_animation_sprite_sheet_layout_t::Dm: {
#ifdef FEATURE_ENABLE_DM_EMBEDDED_ASSETS
      update_frame_result = anim_dm_working_next_frame(ctx, input, upd, audio, state, trigger);
#endif
    } break;
    case config::config_animation_sprite_sheet_layout_t::Pkmn:
      break;
    case config::config_animation_sprite_sheet_layout_t::MsAgent: {
#ifdef FEATURE_MS_AGENT_EMBEDDED_ASSETS
      /// @TODO: add working animation for MS agents
      // update_frame_result = anim_ms_agent_working_next_frame(ctx, input, upd, state, trigger);
#endif
    } break;
    case config::config_animation_sprite_sheet_layout_t::Custom: {
#ifdef FEATURE_CUSTOM_SPRITE_SHEETS_ANIMATION
      update_frame_result = anim_custom_working_next_frame(ctx, input, upd, audio, state, trigger);
#endif
    } break;
    }
    // handle running animation
    switch (anim_shm.anim_type) {
    case config::config_animation_sprite_sheet_layout_t::None:
      break;
    case config::config_animation_sprite_sheet_layout_t::Bongocat:
      break;
    case config::config_animation_sprite_sheet_layout_t::Dm:
      break;
    case config::config_animation_sprite_sheet_layout_t::Pkmn:
      break;
    case config::config_animation_sprite_sheet_layout_t::MsAgent:
      break;
    case config::config_animation_sprite_sheet_layout_t::Custom: {
#ifdef FEATURE_CUSTOM_SPRITE_SHEETS_ANIMATION
      update_frame_result = anim_custom_running_next_frame(ctx, input, upd, audio, state, trigger);
#endif
    } break;
    }
    BONGOCAT_LOG_VERBOSE("CPU update detected - switching to frame %d (%zu)", update_frame_result.new_col,
                         trigger.anim_cause);
  }

  // handle key press animation
  if (has_flag(trigger.anim_cause, trigger_animation_cause_mask_t::KeyPress)) {
    switch (anim_shm.anim_type) {
    case config::config_animation_sprite_sheet_layout_t::None:
      break;
    case config::config_animation_sprite_sheet_layout_t::Bongocat: {
#ifdef FEATURE_BONGOCAT_EMBEDDED_ASSETS
      update_frame_result = anim_bongocat_key_pressed_next_frame(ctx, state, input, upd, audio, trigger);
#endif
    } break;
    case config::config_animation_sprite_sheet_layout_t::Dm: {
#ifdef FEATURE_ENABLE_DM_EMBEDDED_ASSETS
      update_frame_result = anim_dm_key_pressed_next_frame(ctx, input, upd, audio, state, trigger);
#endif
    } break;
    case config::config_animation_sprite_sheet_layout_t::Pkmn: {
#ifdef FEATURE_PKMN_EMBEDDED_ASSETS
      update_frame_result = anim_pkmn_key_pressed_next_frame(ctx, input, upd, audio, state, trigger);
#endif
    } break;
    case config::config_animation_sprite_sheet_layout_t::MsAgent: {
#ifdef FEATURE_MS_AGENT_EMBEDDED_ASSETS
      update_frame_result = anim_ms_agent_key_pressed_next_frame(ctx, state, input, upd, trigger);
#endif
    } break;
    case config::config_animation_sprite_sheet_layout_t::Custom: {
#ifdef FEATURE_CUSTOM_SPRITE_SHEETS_ANIMATION
      update_frame_result = anim_custom_key_pressed_next_frame(ctx, state, input, upd, audio, trigger);
#endif
    } break;
    }
    BONGOCAT_LOG_VERBOSE("Key press detected - switching to frame %d (%zu)", update_frame_result.new_col,
                         trigger.anim_cause);
  }

  if constexpr (features::EnableEvolution) {
    if (has_flag(trigger.anim_cause, trigger_animation_cause_mask_t::StartEvolution)) {
      // handle evolution animation
      switch (anim_shm.anim_type) {
      case config::config_animation_sprite_sheet_layout_t::None:
        break;
      case config::config_animation_sprite_sheet_layout_t::Bongocat:
        break;
      case config::config_animation_sprite_sheet_layout_t::Dm: {
#ifdef FEATURE_ENABLE_DM_EMBEDDED_ASSETS
        update_frame_result = anim_dm_evolving_next_frame(animation_ctx, state, trigger);
#endif
      } break;
      case config::config_animation_sprite_sheet_layout_t::Pkmn:
#ifdef FEATURE_PKMN_EMBEDDED_ASSETS
        update_frame_result = anim_pkmn_evolving_next_frame(animation_ctx, state, trigger);
#endif
        break;
      case config::config_animation_sprite_sheet_layout_t::MsAgent:
        break;
      case config::config_animation_sprite_sheet_layout_t::Custom: {
#ifdef FEATURE_CUSTOM_SPRITE_SHEETS_ANIMATION
        update_frame_result = anim_custom_evolving_next_frame(animation_ctx, state, trigger);
#endif
      } break;
      }
      BONGOCAT_LOG_VERBOSE("Start Evolution - switching to frame %d (%zu)", update_frame_result.new_col,
                           trigger.anim_cause);
    } else if (conditions.is_evolving) {
      // handle evolution animation
      switch (anim_shm.anim_type) {
      case config::config_animation_sprite_sheet_layout_t::None:
        break;
      case config::config_animation_sprite_sheet_layout_t::Bongocat:
        break;
      case config::config_animation_sprite_sheet_layout_t::Dm: {
#ifdef FEATURE_ENABLE_DM_EMBEDDED_ASSETS
        update_frame_result = anim_dm_evolving_next_frame(animation_ctx, state, trigger);
#endif
      } break;
      case config::config_animation_sprite_sheet_layout_t::Pkmn:
#ifdef FEATURE_PKMN_EMBEDDED_ASSETS
        update_frame_result = anim_pkmn_evolving_next_frame(animation_ctx, state, trigger);
#endif
        break;
      case config::config_animation_sprite_sheet_layout_t::MsAgent:
        break;
      case config::config_animation_sprite_sheet_layout_t::Custom: {
#ifdef FEATURE_CUSTOM_SPRITE_SHEETS_ANIMATION
        update_frame_result = anim_custom_evolving_next_frame(animation_ctx, state, trigger);
#endif
      } break;
      }
    }
  }

  return {.trigger = trigger, .update_frame_result = update_frame_result};
}

struct anim_update_state_result_t {
  bool hold_frame{false};
  bool key_pressed{false};
  bool rerender{false};
  anim_conditions_t conditions;
};
static anim_update_state_result_t anim_update_state(animation_context_t& animation_ctx, animation_state_t& state,
                                                    const animation_trigger_t& trigger) {
  // assert(animation_ctx._input);
  // assert(animation_ctx._update);
  platform::input::input_context_t *input = animation_ctx._input;
  platform::update::update_context_t *upd = animation_ctx._update;
  platform::audio::audio_context_t *audio = animation_ctx._audio;
  animation_thread_context_t& ctx = animation_ctx.thread_context;

  platform::LockGuardOptional input_guard(input ? &input->input_lock.pt_mutex : BONGOCAT_NULLPTR);
  platform::LockGuardOptional update_guard(upd ? &upd->update_lock.pt_mutex : BONGOCAT_NULLPTR);
  platform::LockGuardOptional audio_guard(audio ? &audio->audio_lock.pt_mutex : BONGOCAT_NULLPTR);

  state.frame_delta_ms_counter += state.frame_time_ms;
  state.update_delta_ms_counter += state.frame_time_ms;

  if constexpr (features::EnableAudioModule) {
    if (audio != BONGOCAT_NULLPTR && audio->shm) {
      // read-only config
      assert(ctx._local_copy_config != BONGOCAT_NULLPTR);
      assert(ctx.shm != BONGOCAT_NULLPTR);
      assert(animation_ctx._config != BONGOCAT_NULLPTR);
      assert(audio != BONGOCAT_NULLPTR && audio->shm != BONGOCAT_NULLPTR);
      const config::config_t& current_config = *ctx._local_copy_config;
      // const animation_shared_memory_t& anim_shm = *ctx.shm;
      const platform::audio::audio_shared_memory_t& audio_shm = *audio->shm;

      // keep awake when playing music, can sleep when silence
      if (current_config.enable_audio && audio_shm.active) {
        state.last_audio_activity_ms = platform::get_current_time_ms();
      }
    }
  }

  anim_update_state_result_t ret = [&] {
    // read-only config
    assert(ctx._local_copy_config != BONGOCAT_NULLPTR);
    assert(ctx.shm != BONGOCAT_NULLPTR);
    assert(animation_ctx._config != BONGOCAT_NULLPTR);
    const config::config_t& current_config = *ctx._local_copy_config;
    const animation_shared_memory_t& anim_shm = *ctx.shm;

    const auto trigger_result = anim_handle_animation_trigger(animation_ctx, state, trigger);
    const auto key_pressed = has_flag(trigger_result.trigger.anim_cause, trigger_animation_cause_mask_t::KeyPress) &&
                             trigger_result.trigger.any_key_press_counter > 0;
    state._hold_write_animation_started =
        !state._hold_write_animation_started && key_pressed && trigger_result.update_frame_result.frame_changed;
    /// @NOTE: need refactor ... flag is needed so write animation don't reset back immidiatly after pressing key, see
    /// state.hold_frame_... below
    if (state._hold_write_animation_started) {
      BONGOCAT_LOG_VERBOSE("Writing started animation triggered");
    }

    const bool dance_step_due =
        features::EnableAudioModule &&
        get_anim_conditions(ctx, input, upd, audio, state, anim_shm.evolution, trigger_result.trigger, current_config)
                .process_idle_animation == process_idle_animation_t::Dancing;
    const auto idle_update_result = anim_handle_idle_animation(animation_ctx, state, trigger_result);
    if (dance_step_due && idle_update_result.frame_changed && !key_pressed) {
      state.last_dance_frame_ms = platform::get_current_time_ms();
    }
    const auto hold_frame =
        key_pressed || idle_update_result.frame_changed || idle_update_result.rerender || state.swap_animation_done;
    const auto rerender = idle_update_result.rerender || trigger_result.update_frame_result.rerender;

    if (idle_update_result.frame_changed) {
      BONGOCAT_LOG_VERBOSE("Trigger frame changed");
    }
    if (key_pressed) {
      BONGOCAT_LOG_VERBOSE("Trigger key press animation");
    }
    if (idle_update_result.moved) {
      BONGOCAT_LOG_VERBOSE("Trigger movement animation");
    }
    if (idle_update_result.rerender) {
      BONGOCAT_LOG_VERBOSE("Trigger rerender");
    }

    auto conditions =
        get_anim_conditions(ctx, input, upd, audio, state, anim_shm.evolution, trigger_result.trigger, current_config);
    return anim_update_state_result_t{
        .hold_frame = hold_frame,
        .key_pressed = key_pressed,
        .rerender = rerender,
        .conditions = conditions,
    };
  }();

  assert(animation_ctx.thread_context.shm != BONGOCAT_NULLPTR);
  if (!state.hold_frame_after_release && ret.hold_frame) {
    state.hold_frame_after_release = true;
  } else if (state.hold_frame_after_release && (!ret.key_pressed && !ret.hold_frame) &&
             (ret.conditions.release_frame_after_press || ret.conditions.left_release_frame_after_press ||
              ret.conditions.right_release_frame_after_press)) {
    state.hold_frame_after_release = false;
    state.hold_frame_ms = 0;
    state.left_hold_frame_ms = 0;
    state.right_hold_frame_ms = 0;
    if (animation_ctx.thread_context.shm->anim_type == config::config_animation_sprite_sheet_layout_t::Bongocat) {
      if (ret.conditions.left_release_frame_after_press) {
        state._current_hand_mapping =
            flag_remove(state._current_hand_mapping, platform::input::input_hand_mapping_t::Left);
      }
      if (ret.conditions.right_release_frame_after_press) {
        state._current_hand_mapping =
            flag_remove(state._current_hand_mapping, platform::input::input_hand_mapping_t::Right);
      }
      state._current_hand_mapping =
          flag_remove(state._current_hand_mapping, platform::input::input_hand_mapping_t::Both);

      /// @FIXME: bongocat reset to idle frame after button press
      /// @WORKAROUND: fallback, back to idle
      if (ret.conditions.is_writing) {
        // read-only config
        assert(ctx._local_copy_config != BONGOCAT_NULLPTR);
        assert(ctx.shm != BONGOCAT_NULLPTR);
        assert(animation_ctx._config != BONGOCAT_NULLPTR);
        const config::config_t& current_config = *ctx._local_copy_config;
        animation_shared_memory_t& anim_shm = *ctx.shm;

        const auto trigger_result = anim_handle_animation_trigger(animation_ctx, state, trigger);
        assert(animation_ctx.thread_context.shm->anim_type == config::config_animation_sprite_sheet_layout_t::Bongocat);
        anim_bongocat_restart_animation(ctx, input, animation_state_row_t::Idle, anim_shm.animation_player_result,
                                        state, state, get_current_animation(ctx).bongocat);
        ret.rerender = true;
        ret.hold_frame = false;
        ret.conditions = get_anim_conditions(ctx, input, upd, audio, state, anim_shm.evolution, trigger_result.trigger,
                                             current_config);
      }
    }
  } else if (state.hold_frame_after_release) {
    if (animation_ctx.thread_context.shm->anim_type == config::config_animation_sprite_sheet_layout_t::Bongocat) {
      // Extend the given paw's deadline
      switch (state._current_hand_mapping) {
      case platform::input::input_hand_mapping_t::None:
        state.hold_frame_ms += state.frame_time_ms;
        break;
      case platform::input::input_hand_mapping_t::Left:
        state.left_hold_frame_ms += state.frame_time_ms;
        state.hold_frame_ms += state.left_hold_frame_ms;
        break;
      case platform::input::input_hand_mapping_t::Right:
        state.right_hold_frame_ms += state.frame_time_ms;
        state.hold_frame_ms += state.right_hold_frame_ms;
        break;
      case platform::input::input_hand_mapping_t::Both:
        state.left_hold_frame_ms += state.frame_time_ms;
        state.right_hold_frame_ms += state.frame_time_ms;
        state.hold_frame_ms += state.frame_time_ms;
        break;
      }
    } else {
      state.hold_frame_ms += state.frame_time_ms;
    }
  }

  return ret;
}

static bool anim_evolution_stat(animation_context_t& animation_ctx, animation_evolution_t& state,
                                [[maybe_unused]] const animation_trigger_t& trigger) {
  // assert(animation_ctx._input);
  // platform::input::input_context_t& input = *animation_ctx._input;
  platform::update::update_context_t& upd = *animation_ctx._update;
  animation_thread_context_t& ctx = animation_ctx.thread_context;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  {
    platform::LockGuard update_guard(upd.update_lock);
    assert(upd.shm);

    state.uptime_sec = upd.shm->uptime_sec;
    state.time_since_start_sec = upd.shm->time_since_start_sec;

    state.current_stage_life_time_sec = [&]() -> platform::time_sec_t {
      switch (current_config.evolution) {
      case config::evolution_time_mode_t::NONE:
        return 0;
      case config::evolution_time_mode_t::NORMAL: {
        const platform::timestamp_ms_t now = platform::get_current_time_ms();
        return (now - state.last_evolution_timestamp) / 1000;
      } break;
      case config::evolution_time_mode_t::PROGRAM_START:
        return state.time_since_start_sec;
      case config::evolution_time_mode_t::UPTIME:
        return state.uptime_sec;
      }

      return 0;
    }();

    const auto level_life_time_sec = [&]() -> platform::time_sec_t {
      switch (current_config.evolution) {
      case config::evolution_time_mode_t::NONE:
        return 0;
      case config::evolution_time_mode_t::NORMAL:
      case config::evolution_time_mode_t::PROGRAM_START:
        return state.last_animation_name_change_timestamp;
      case config::evolution_time_mode_t::UPTIME:
        return state.uptime_sec;
      }

      return 0;
    }();
    assert(EVOLUTION_LEVEL_PER_SEC > 0);
    state._lvl = static_cast<int32_t>(
        (static_cast<double>(level_life_time_sec) * current_config.evolution_speed_factor) / EVOLUTION_LEVEL_PER_SEC);
  }

  if (!state._evolution_pending) {
    const auto& evol_data = state.data;
    // check for evolution
    if ((evol_data.conditions.min_lvl >= MIN_ANIMATION_EVOLUTION_LEVEL ||
         state.data.conditions.next_evolution_time_sec > 0) &&
        evol_data.num_animation_indices > 0) {
      const bool can_evol =
          (evol_data.conditions.min_lvl >= MIN_ANIMATION_EVOLUTION_LEVEL &&
           state._lvl >= evol_data.conditions.min_lvl) ||
          (evol_data.conditions.next_evolution_time_sec > 0 && current_config.evolution_speed_factor > 0 &&
           (static_cast<double>(state.current_stage_life_time_sec) * current_config.evolution_speed_factor) >=
               static_cast<double>(evol_data.conditions.next_evolution_time_sec));

      if (can_evol) {
        assert(evol_data.num_animation_indices > 0);
        // assert(evol_data.num_animation_indices <= UINT32_MAX);

        //  randomize evolution
        const size_t next_animation_index =
            ctx._rng.range(0, static_cast<uint32_t>(evol_data.num_animation_indices) - 1);
        // assert(evol_data.num_animation_indices <= SIZE_MAX);

        //  prep evol
        assert(next_animation_index <= SSIZE_MAX);
        assert(evol_data.num_animation_indices <= SSIZE_MAX);
        assert(evol_data.num_animation_indices > 0);
        const size_t new_anime_index = next_animation_index % evol_data.num_animation_indices;
        assert(evol_data.animation_indices[new_anime_index] <= SSIZE_MAX);
        state._evolution_pending_animation_index = static_cast<ssize_t>(evol_data.animation_indices[new_anime_index]);
        state._evolution_pending = true;
      }
    }
  }

  return state._evolution_pending;
}

// =============================================================================
// ANIMATION THREAD MANAGEMENT MODULE
// =============================================================================

struct update_config_reload_sprite_sheet_result_t {
  int32_t old_anim_index{0};
  int32_t new_anim_index{0};
  bool evolution{false};
  bool animation_name_change{false};
};
struct update_config_reload_sprite_sheet_options_t {
  bool force_reload{false};
};
update_config_reload_sprite_sheet_result_t
update_config_reload_sprite_sheet(animation_thread_context_t& ctx,
                                  update_config_reload_sprite_sheet_options_t options = {});

static void anim_init_state(animation_thread_context_t& ctx) {
  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;
  assert(current_config.fps > 0);

  const auto now = platform::get_current_time_ms();

  ctx._state.hold_frame_ms = 0;
  ctx._state.left_hold_frame_ms = 0;
  ctx._state.right_hold_frame_ms = 0;
  ctx._state.frame_delta_ms_counter = 0;
  ctx._state.update_delta_ms_counter = 0;
  ctx._state.frame_time_ns = 1000000000LL / current_config.fps;
  ctx._state.frame_time_ms = ctx._state.frame_time_ns / 1000000LL;
  ctx._state.last_frame_update_ms = now;
  ctx._state.last_frame_change_ms = now;
  ctx._state.row_state = animation_state_row_t::Idle;
  ctx._state._current_hand_mapping = platform::input::input_hand_mapping_t::None;
  ctx._state.last_dance_frame_ms = now;
  ctx._state.was_dancing = false;
  ctx._state.start_activity_ms = now;
  ctx._state.last_audio_activity_ms = now;
}

static void anim_init_evol(animation_context_t& animation_ctx, animation_evolution_t& state) {
  if constexpr (features::EnableUpdateModule) {
    // assert(animation_ctx._input);
    // platform::input::input_context_t& input = *animation_ctx._input;
    assert(animation_ctx._update != BONGOCAT_NULLPTR);
    platform::update::update_context_t& upd = *animation_ctx._update;
    animation_thread_context_t& ctx = animation_ctx.thread_context;

    // read-only config
    assert(ctx._local_copy_config);
    const config::config_t& current_config = *ctx._local_copy_config;

    {
      platform::LockGuard update_guard(upd.update_lock);
      assert(upd.shm);

      const platform::timestamp_ms_t now = platform::get_current_time_ms();

      state.uptime_sec = upd.shm->uptime_sec;
      state.time_since_start_sec = upd.shm->time_since_start_sec;
      state.last_evolution_timestamp = now;
      state.last_animation_name_change_timestamp = now;

      state.current_stage_life_time_sec = [&]() -> platform::time_sec_t {
        switch (current_config.evolution) {
        case config::evolution_time_mode_t::NONE:
          return 0;
        case config::evolution_time_mode_t::NORMAL:
          return now;
        case config::evolution_time_mode_t::PROGRAM_START:
          return state.time_since_start_sec;
        case config::evolution_time_mode_t::UPTIME:
          return state.uptime_sec;
        }

        return 0;
      }();

      state._lvl = MIN_ANIMATION_EVOLUTION_LEVEL;
    }
  } else {
    BONGOCAT_LOG_WARNING("animation: update thread/module is needed for anim_init_evol");
  }
}

static void cleanup_anim_thread(void *arg) {
  assert(arg);
  animation_context_t& animation_context = *static_cast<animation_context_t *>(arg);

  atomic_store(&animation_context.thread_context._animation_running, false);

  animation_context.thread_context.config_updated.notify_all();

  animation_context.thread_context._state = {};

  BONGOCAT_LOG_INFO("Animation thread cleanup completed (via pthread_cancel)");
}

static void *anim_thread(void *arg) {
  pthread_setname_np(pthread_self(), platform::THREAD_NAME_ANIMATION);
  using namespace assets;

  assert(arg);
  auto& trigger_ctx = *static_cast<animation_context_t *>(arg);

  // sanity checks
  assert(trigger_ctx._config != BONGOCAT_NULLPTR);
#ifdef BONGOCAT_ENABLE_INPUT_MODULE
  assert(trigger_ctx._input != BONGOCAT_NULLPTR);
#endif
#ifdef BONGOCAT_ENABLE_UPDATE_MODULE
  assert(trigger_ctx._update != BONGOCAT_NULLPTR);
#endif
#ifdef BONGOCAT_ENABLE_AUDIO_MODULE
  assert(trigger_ctx._audio != BONGOCAT_NULLPTR);
#endif
  assert(trigger_ctx._configs_reloaded_cond != BONGOCAT_NULLPTR);
  assert(trigger_ctx.thread_context.shm);
  assert(trigger_ctx.trigger_efd._fd >= 0);
  assert(trigger_ctx.render_efd._fd >= 0);
  assert(trigger_ctx.reload_animation_efd._fd >= 0);
  assert(trigger_ctx.thread_context.update_config_efd._fd >= 0);

  // init animation state
  {
    platform::LockGuard guard(trigger_ctx.thread_context.anim_lock);
    animation_thread_context_t& ctx = trigger_ctx.thread_context;

    assert(ctx.shm);
    // assert(input.shm);
    animation_shared_memory_t& anim_shm = *ctx.shm;
    // const auto& input_shm = *input.shm;
    // auto& current_state = state;
    auto& current_animation_result = anim_shm.animation_player_result;
    [[maybe_unused]] const int anim_index = anim_shm.anim_index;

    // read-only config
    assert(ctx._local_copy_config);
    const config::config_t& current_config = *ctx._local_copy_config;

    ctx._state = {};
    anim_init_state(ctx);
    ctx.shm->last_wakeup_timestamp = platform::get_current_time_ms();

    // setup animation player
    switch (current_config.animation_sprite_sheet_layout) {
    case config::config_animation_sprite_sheet_layout_t::None:
      break;
    case config::config_animation_sprite_sheet_layout_t::Bongocat:
#ifdef FEATURE_BONGOCAT_EMBEDDED_ASSETS
      current_animation_result.sprite_sheet_col = current_config.idle_frame;
      current_animation_result.sprite_sheet_row = BONGOCAT_SPRITE_SHEET_ROW;
      ctx._state.animations_index = 0;
      ctx._state.row_state = animation_state_row_t::Idle;
#endif
      break;
    case config::config_animation_sprite_sheet_layout_t::Dm:
#ifdef FEATURE_ENABLE_DM_EMBEDDED_ASSETS
      current_animation_result.sprite_sheet_col = current_config.idle_frame;
      current_animation_result.sprite_sheet_row = DM_SPRITE_SHEET_ROW;
      ctx._state.animations_index = 0;
      ctx._state.row_state = animation_state_row_t::Idle;
#endif
      break;
    case config::config_animation_sprite_sheet_layout_t::Pkmn:
#ifdef FEATURE_PKMN_EMBEDDED_ASSETS
      current_animation_result.sprite_sheet_col = current_config.idle_frame;
      current_animation_result.sprite_sheet_row = PKMN_SPRITE_SHEET_ROW;
      ctx._state.animations_index = 0;
      ctx._state.row_state = animation_state_row_t::Idle;
#endif
      break;
    case config::config_animation_sprite_sheet_layout_t::MsAgent: {
#ifdef FEATURE_MS_AGENT_EMBEDDED_ASSETS
      assert(anim_shm.anim_index >= 0);
      const ms_agent_animation_indices_t animation_indices =
          get_ms_agent_animation_indices(static_cast<size_t>(anim_shm.anim_index));
      current_animation_result.sprite_sheet_col = current_config.idle_frame;
      current_animation_result.sprite_sheet_row = MS_AGENT_SPRITE_SHEET_ROW_IDLE;
      ctx._state.start_col_index = animation_indices.start_index_frame_idle;
      ctx._state.end_col_index = animation_indices.end_index_frame_idle;
      ctx._state.row_state = animation_state_row_t::Idle;
#endif
    } break;
    case config::config_animation_sprite_sheet_layout_t::Custom: {
#ifdef FEATURE_MISC_EMBEDDED_ASSETS
      assert(anim_shm.anim_index >= 0);
      if (static_cast<size_t>(anim_shm.anim_index) <= MAX_MISC_ANIM_INDEX) {
        const custom_animation_settings_t custom_columns =
            get_misc_sprite_sheet_columns(static_cast<size_t>(anim_shm.anim_index));
        current_animation_result.sprite_sheet_col = current_config.idle_frame;
        current_animation_result.sprite_sheet_row = CUSTOM_SPRITE_SHEET_ROW_IDLE;
        ctx._state.start_col_index = 0;
        ctx._state.end_col_index = custom_columns.idle_frames > 0 ? custom_columns.idle_frames - 1 : 0;
        ctx._state.row_state = animation_state_row_t::Idle;
      }
#endif
#ifdef FEATURE_CUSTOM_SPRITE_SHEETS
      assert(anim_shm.anim_index >= 0);
      if (static_cast<size_t>(anim_shm.anim_index) == CUSTOM_ANIM_INDEX) {
        current_animation_result.sprite_sheet_col = current_config.idle_frame;
        current_animation_result.sprite_sheet_row = current_config.custom_sprite_sheet_settings.idle_row_index >= 0
                                                        ? current_config.custom_sprite_sheet_settings.idle_row_index
                                                        : static_cast<int32_t>(CUSTOM_SPRITE_SHEET_ROW_IDLE);
        ctx._state.start_col_index = 0;
        ctx._state.end_col_index = current_config.custom_sprite_sheet_settings.idle_frames > 0
                                       ? current_config.custom_sprite_sheet_settings.idle_frames - 1
                                       : 0;
        ctx._state.row_state = animation_state_row_t::Idle;
      }
#endif
    } break;
    }
  }

  BONGOCAT_LOG_DEBUG("Animation thread main loop started");

  /// @TODO: animation may loaded twice; resuce load when having fractional scaling
  // update physical cat height
  {
    platform::LockGuard guard(trigger_ctx.thread_context.anim_lock);
    animation_thread_context_t& ctx = trigger_ctx.thread_context;

    assert(ctx.shm);
    // assert(input.shm);
    animation_shared_memory_t& anim_shm = *ctx.shm;
    // const auto& input_shm = *input.shm;
    // auto& current_state = state;
    // auto& current_animation_result = anim_shm.animation_player_result;
    [[maybe_unused]] const int anim_index = anim_shm.anim_index;

    // read-only config
    assert(ctx._local_copy_config);
    const config::config_t& current_config = *ctx._local_copy_config;

    if (trigger_ctx.thread_context.shm->scale120 != animation_shared_memory_t::DEFAULT_PREFER_SCALE120) {
      trigger_ctx.thread_context.shm->cat_height_phys = details::phys_dim({
          .logical = current_config.cat_height,
          .scale120 = trigger_ctx.thread_context.shm->scale120,
      });
      trigger_reload_animation(trigger_ctx);
      BONGOCAT_LOG_DEBUG("Load Animation with scaling: scale %d/120; cat_height=%d => cat_height_phys=%d",
                         trigger_ctx.thread_context.shm->scale120, current_config.cat_height,
                         trigger_ctx.thread_context.shm->cat_height_phys);
    }
  }

  // update evol
  if constexpr (features::EnableEvolution) {
    platform::LockGuard guard(trigger_ctx.thread_context.anim_lock);
    animation_thread_context_t& ctx = trigger_ctx.thread_context;

    assert(ctx.shm);
    // assert(input.shm);
    animation_shared_memory_t& anim_shm = *ctx.shm;

    anim_init_evol(trigger_ctx, anim_shm.evolution);
  }

  // trigger initial render
  platform::wayland::request_render(trigger_ctx);

  pthread_cleanup_push(cleanup_anim_thread, arg);

  // local thread context
  timespec next_frame_time{};
  clock_gettime(CLOCK_MONOTONIC, &next_frame_time);

  while (atomic_load(&trigger_ctx.thread_context._animation_running)) {
    pthread_testcancel();  // optional, but makes cancellation more responsive

    animation_thread_context_t& ctx = trigger_ctx.thread_context;

    // read from config
    platform::time_ms_t timeout_ms;
    int32_t fps = 1;
    {
      assert(ctx._local_copy_config);
      const config::config_t& current_config = *ctx._local_copy_config;

      fps = current_config.fps;
      timeout_ms = current_config.fps > 0 ? 1000 / current_config.fps / 3 : POOL_MIN_TIMEOUT_MS;
      timeout_ms = timeout_ms < POOL_MIN_TIMEOUT_MS ? POOL_MIN_TIMEOUT_MS : timeout_ms;
      timeout_ms = timeout_ms > POOL_MAX_TIMEOUT_MS ? POOL_MAX_TIMEOUT_MS : timeout_ms;
    }

    trigger_animation_cause_mask_t triggered_anim_cause = trigger_animation_cause_mask_t::NONE;
    int any_key_press_counter = 0;

    bool reload_config = false;
    uint64_t new_gen{0};
    bool reload_animation = false;

    /// event poll
    constexpr size_t fds_update_config_index = 0;
    constexpr size_t fds_animation_trigger_index = 1;
    constexpr size_t fds_reload_animation_index = 2;
    constexpr nfds_t fds_count = 3;
    pollfd fds[fds_count] = {
        {.fd = trigger_ctx.thread_context.update_config_efd._fd, .events = POLLIN, .revents = 0},
        {.fd = trigger_ctx.trigger_efd._fd,                      .events = POLLIN, .revents = 0},
        {.fd = trigger_ctx.reload_animation_efd._fd,             .events = POLLIN, .revents = 0},
    };

    assert(timeout_ms <= INT_MAX);
    const int poll_result = poll(fds, fds_count, static_cast<int>(timeout_ms));
    if (poll_result < 0) {
      if (errno == EINTR) {
        continue;  // Interrupted by signal
      }
      BONGOCAT_LOG_ERROR("animation: Poll error: %s", strerror(errno));
      break;
    }
    if (poll_result > 0) {
      // cancel pooling (when not running anymore)
      if (!atomic_load(&ctx._animation_running)) {
        // draining pools
        for (size_t i = 0; i < fds_count; i++) {
          platform::drain_event(fds[i], MAX_ATTEMPTS);
        }
        break;
      }

      // Handle config update
      if (fds[fds_update_config_index].revents & POLLIN) {
        BONGOCAT_LOG_DEBUG("animation: Receive update config event");
        platform::drain_event(fds[fds_update_config_index], MAX_ATTEMPTS, "update config eventfd");
        new_gen = atomic_load(trigger_ctx._config_generation);
        reload_config = new_gen > 0;
      }

      // Handle reload animation
      if (fds[fds_reload_animation_index].revents & POLLIN) {
        BONGOCAT_LOG_DEBUG("animation: Receive reload animation event");
        platform::drain_event(fds[fds_reload_animation_index], MAX_ATTEMPTS, "reload animation eventfd");
        reload_animation = true;
      }

      // animation trigger event
      if (fds[fds_animation_trigger_index].revents & POLLIN) {
        BONGOCAT_LOG_VERBOSE("Receive animation trigger event");
        uint64_t u;
        ssize_t rc;
        int attempts = 0;
        static_assert(MAX_ATTEMPTS <= INT_MAX);
        while ((rc = read(trigger_ctx.trigger_efd._fd, &u, sizeof(u))) == sizeof(u) &&
               attempts < static_cast<int>(MAX_ATTEMPTS)) {
          attempts++;
          const auto cause = static_cast<trigger_animation_cause_mask_t>(u);
          switch (cause) {
          case trigger_animation_cause_mask_t::NONE:
            break;
          case trigger_animation_cause_mask_t::Init:
            triggered_anim_cause = flag_add(triggered_anim_cause, cause);
            break;
          case trigger_animation_cause_mask_t::KeyPress:
            any_key_press_counter++;
            triggered_anim_cause = flag_add(triggered_anim_cause, cause);
            break;
          case trigger_animation_cause_mask_t::IdleUpdate:
            triggered_anim_cause = flag_add(triggered_anim_cause, cause);
            break;
          case trigger_animation_cause_mask_t::CpuUpdate:
            triggered_anim_cause = flag_add(triggered_anim_cause, cause);
            break;
          case trigger_animation_cause_mask_t::UpdateConfig:
            triggered_anim_cause = flag_add(triggered_anim_cause, cause);
            break;
          case trigger_animation_cause_mask_t::Timeout:
            triggered_anim_cause = flag_add(triggered_anim_cause, cause);
            break;
          case trigger_animation_cause_mask_t::EvolutionUpdate:
            triggered_anim_cause = flag_add(triggered_anim_cause, cause);
            break;
          case trigger_animation_cause_mask_t::StartEvolution:
            triggered_anim_cause = flag_add(triggered_anim_cause, cause);
            break;
          case trigger_animation_cause_mask_t::AudioUpdate:
            triggered_anim_cause = flag_add(triggered_anim_cause, cause);
            break;
          case trigger_animation_cause_mask_t::AudioPeak:
            triggered_anim_cause = flag_add(triggered_anim_cause, cause);
            break;
          case trigger_animation_cause_mask_t::AudioStop:
            triggered_anim_cause = flag_add(triggered_anim_cause, cause);
            break;
          }
        }
        if (rc < 0) {
          check_errno("animation trigger eventfd");
        }

        BONGOCAT_LOG_VERBOSE("animation trigger: %zu", triggered_anim_cause);
      } else {
        triggered_anim_cause = flag_add(triggered_anim_cause, trigger_animation_cause_mask_t::Timeout);
        triggered_anim_cause = flag_add(triggered_anim_cause, trigger_animation_cause_mask_t::CpuUpdate);
        if constexpr (features::EnableEvolution) {
          triggered_anim_cause = flag_add(triggered_anim_cause, trigger_animation_cause_mask_t::EvolutionUpdate);
        }
      }
    }

    // Update Evol
    if constexpr (features::EnableEvolution) {
      if (has_flag(triggered_anim_cause, trigger_animation_cause_mask_t::EvolutionUpdate)) {
        platform::LockGuard guard(trigger_ctx.thread_context.anim_lock);
        assert(ctx.shm);
        const bool evolved = anim_evolution_stat(trigger_ctx, ctx.shm->evolution,
                                                 {
                                                     .anim_cause = triggered_anim_cause,
                                                     .any_key_press_counter = any_key_press_counter,
                                                 });
        if (evolved) {
          triggered_anim_cause = flag_add(triggered_anim_cause, trigger_animation_cause_mask_t::StartEvolution);
        }
      }
    }

    // Update Animations
    {
      platform::LockGuard guard(trigger_ctx.thread_context.anim_lock);
      assert(ctx.shm);
      const auto anim_result = anim_update_state(trigger_ctx, ctx._state,
                                                 {
                                                     .anim_cause = triggered_anim_cause,
                                                     .any_key_press_counter = any_key_press_counter,
                                                 });
      if (anim_result.rerender) {
        constexpr uint64_t u = 1;
        if (write(trigger_ctx.render_efd._fd, &u, sizeof(uint64_t)) >= 0) {
          BONGOCAT_LOG_VERBOSE("animation: animation render event");
        } else {
          BONGOCAT_LOG_ERROR("animation: Failed to write to notify pipe in animation: %s", strerror(errno));
        }
      }

      // keep last state of dancing for next frame
      if constexpr (features::EnableAudioModule) {
        ctx._state.was_dancing = anim_result.conditions.is_dancing;
      }

      // Advance next frame time by exactly one frame
      next_frame_time.tv_nsec += ctx._state.frame_time_ns;
      while (next_frame_time.tv_nsec >= 1000000000LL) {
        next_frame_time.tv_nsec -= 1000000000LL;
        next_frame_time.tv_sec += 1;
      }

      timespec now{};
      clock_gettime(CLOCK_MONOTONIC, &now);

      // If we're already past the next frame time, catch up (skip missed frames)
      if ((now.tv_sec > next_frame_time.tv_sec) ||
          (now.tv_sec == next_frame_time.tv_sec && now.tv_nsec > next_frame_time.tv_nsec)) {
        // Skip ahead until next_frame_time is >= now
        do {
          next_frame_time.tv_nsec += ctx._state.frame_time_ns;
          while (next_frame_time.tv_nsec >= 1000000000LL) {
            next_frame_time.tv_nsec -= 1000000000LL;
            next_frame_time.tv_sec += 1;
          }
        } while ((now.tv_sec > next_frame_time.tv_sec) ||
                 (now.tv_sec == next_frame_time.tv_sec && now.tv_nsec > next_frame_time.tv_nsec));

        ctx._state.time_until_next_frame_ms = 0;
        // BONGOCAT_LOG_VERBOSE("Animation skipped frame(s) to catch up");
      } else {
        // Sleep until the next frame using absolute time
        const auto sec_diff = next_frame_time.tv_sec - now.tv_sec;
        const auto nsec_diff = next_frame_time.tv_nsec - now.tv_nsec;
        ctx._state.time_until_next_frame_ms =
            static_cast<platform::time_ms_t>((sec_diff * 1000L) + ((nsec_diff + 999999LL) / 1000000LL));

        platform::sleep_until_or_wake(ctx.update_config_efd._fd, next_frame_time);
      }

      // Update variables from config in case FPS changed
      ctx._state.frame_time_ns = (fps > 0) ? 1000000000LL / fps : 1000000000LL / DEFAULT_FPS;
      ctx._state.frame_time_ms = ctx._state.frame_time_ns / 1000000LL;
    }

    // handle update config
    if (reload_config) {
      assert(trigger_ctx._config_generation != BONGOCAT_NULLPTR);
      assert(trigger_ctx._configs_reloaded_cond != BONGOCAT_NULLPTR);
      assert(trigger_ctx._config != BONGOCAT_NULLPTR);

      update_config(ctx, *trigger_ctx._config, new_gen);
      reload_animation = false;  // animation reload already done in update_config

      // wait for reload config to be done (all configs)
      const int rc = trigger_ctx._configs_reloaded_cond->timedwait(
          [&] {
            return atomic_load(trigger_ctx._config_generation) >= new_gen ||
                   !atomic_load(&trigger_ctx.thread_context._animation_running);
          },
          COND_RELOAD_CONFIGS_TIMEOUT_MS);
      if (rc == ETIMEDOUT) {
        BONGOCAT_LOG_WARNING("animation: Timed out waiting for reload eventfd: %s", strerror(errno));
      }
      if constexpr (features::Debug) {
        if (atomic_load(&trigger_ctx.thread_context.config_seen_generation) <
            atomic_load(trigger_ctx._config_generation)) {
          BONGOCAT_LOG_VERBOSE(
              "animation: trigger_ctx.anim.config_seen_generation < trigger_ctx._config_generation; %d < %d",
              atomic_load(&trigger_ctx.thread_context.config_seen_generation),
              atomic_load(trigger_ctx._config_generation));
        }
      }
      // assert(atomic_load(&trigger_ctx.anim.config_seen_generation) >= atomic_load(trigger_ctx._config_generation));
      atomic_store(&trigger_ctx.thread_context.config_seen_generation, atomic_load(trigger_ctx._config_generation));
      trigger_ctx.thread_context.config_updated.notify_all();
      BONGOCAT_LOG_INFO("animation: Animation config reloaded (gen=%u)", new_gen);
      reload_config = false;
    }
    // handle animation reload
    if (reload_animation) {
      details::update_cat_height_physical(ctx);
      const auto reload_result = update_config_reload_sprite_sheet(ctx);

      constexpr uint64_t u = 1;
      if (write(trigger_ctx.render_efd._fd, &u, sizeof(uint64_t)) >= 0) {
        BONGOCAT_LOG_VERBOSE("animation: animation render event");
      } else {
        BONGOCAT_LOG_ERROR("animation: Failed to write to notify pipe in animation: %s", strerror(errno));
      }

      if (reload_result.evolution) {
        {
          platform::LockGuard guard(ctx.anim_lock);
          ctx.shm->evolution.last_evolution_timestamp = platform::get_current_time_ms();
        }
        ctx._state.swap_animation_done = true;
        BONGOCAT_LOG_VERBOSE("animation: Animation reloaded after evolution: %d -> %d", reload_result.old_anim_index,
                             reload_result.new_anim_index);
      }

      if constexpr (features::EnableAudioModule) {
        ctx._state.was_dancing = false;
      }

      reload_animation = false;
    }
  }

  // Will run only on normal return
  pthread_cleanup_pop(1);  // 1 = call cleanup even if not canceled

  // done when callback cleanup_anim_context
  // cleanup_anim_context(arg);

  BONGOCAT_LOG_INFO("Animation thread main loop exited");

  return BONGOCAT_NULLPTR;
}

// =============================================================================
// PUBLIC API IMPLEMENTATION
// =============================================================================

bongocat_error_t start(animation_context_t& animation_ctx, platform::input::input_context_t *input,
                       platform::update::update_context_t *upd, platform::audio::audio_context_t *audio,
                       const config::config_t& config, platform::CondVariable& configs_reloaded_cond,
                       atomic_uint64_t& config_generation) {
  BONGOCAT_LOG_INFO("Initializing animation system");

  assert(animation_ctx.thread_context._local_copy_config);
  update_config(animation_ctx.thread_context, config, atomic_load(&config_generation));

  // set extern/global references
  animation_ctx._input = input;
  animation_ctx._update = upd;
  animation_ctx._audio = audio;
  animation_ctx._config = &config;
  animation_ctx._configs_reloaded_cond = &configs_reloaded_cond;
  animation_ctx._config_generation = &config_generation;
  atomic_store(&animation_ctx.ready, true);
  animation_ctx.init_cond.notify_all();

  animation_ctx._configs_reloaded_cond->notify_all();

  BONGOCAT_LOG_INFO("Starting animation thread");
  // start animation thread
  atomic_store(&animation_ctx.thread_context._animation_running, true);
  const int result =
      pthread_create(&animation_ctx.thread_context._anim_thread, BONGOCAT_NULLPTR, anim_thread, &animation_ctx);
  if (result != 0) {
    atomic_store(&animation_ctx.thread_context._animation_running, false);
    BONGOCAT_LOG_ERROR("Failed to create animation thread: %s", strerror(result));
    return bongocat_error_t::BONGOCAT_ERROR_THREAD;
  }

  BONGOCAT_LOG_DEBUG("Animation thread started successfully");
  return bongocat_error_t::BONGOCAT_SUCCESS;
}

void trigger(animation_context_t& animation_ctx, trigger_animation_cause_mask_t cause) {
  const auto u = static_cast<uint64_t>(cause);
  if (write(animation_ctx.trigger_efd._fd, &u, sizeof(uint64_t)) >= 0) {
    BONGOCAT_LOG_VERBOSE("Write animation trigger event: %zu", cause);
  } else {
    BONGOCAT_LOG_ERROR("Failed to write to notify pipe in animation: %s", strerror(errno));
  }
}

void trigger_update_config(animation_context_t& animation_ctx, const config::config_t& config,
                           uint64_t config_generation) {
  // assert(trigger_ctx.anim._local_copy_config != nullptr);
  // assert(trigger_ctx.anim.shm != nullptr);

  animation_ctx._config = &config;
  if (write(animation_ctx.thread_context.update_config_efd._fd, &config_generation, sizeof(uint64_t)) >= 0) {
    BONGOCAT_LOG_VERBOSE("Write animation trigger update config");
  } else {
    BONGOCAT_LOG_ERROR("Failed to write to notify pipe in animation: %s", strerror(errno));
  }
}

void trigger_reload_animation(animation_context_t& animation_ctx) {
  // assert(trigger_ctx.anim._local_copy_config != nullptr);
  // assert(trigger_ctx.anim.shm != nullptr);

  constexpr uint64_t u = 1;
  if (write(animation_ctx.reload_animation_efd._fd, &u, sizeof(uint64_t)) >= 0) {
    BONGOCAT_LOG_VERBOSE("Write animation trigger reload animation");
  } else {
    BONGOCAT_LOG_ERROR("Failed to write to notify pipe in animation: %s", strerror(errno));
  }
}

BONGOCAT_NODISCARD static animation_evolution_stage_indices_t
get_evolution_stage_indices([[maybe_unused]] config::config_animation_sprite_sheet_layout_t layout,
                            [[maybe_unused]] config::config_animation_dm_set_t dm_set,
                            [[maybe_unused]] config::config_animation_custom_set_t custom_set,
                            [[maybe_unused]] const animation_evolution_stage_t& stage) {
#ifdef FEATURE_EVOLUTION
  switch (stage.type) {
  case animation_evolution_stage_t::type_t::None:
    break;
  case animation_evolution_stage_t::type_t::Dm:
    if (layout != config::config_animation_sprite_sheet_layout_t::Dm) {
      break;
    }
    switch (dm_set) {
    case config::config_animation_dm_set_t::None:
      break;
    case config::config_animation_dm_set_t::min_dm:
#  ifdef FEATURE_MIN_DM_EMBEDDED_ASSETS
      return assets::get_min_dm_evolution_stage_indices(stage.level);
#  endif
      break;
    case config::config_animation_dm_set_t::dm:
#  ifdef FEATURE_DM_EMBEDDED_ASSETS
      return assets::get_dm_evolution_stage_indices(stage.level);
#  endif
      break;
    case config::config_animation_dm_set_t::dm20:
#  ifdef FEATURE_DM20_EMBEDDED_ASSETS
      return assets::get_dm20_evolution_stage_indices(stage.level);
#  endif
      break;
    case config::config_animation_dm_set_t::dmx:
#  ifdef FEATURE_DMX_EMBEDDED_ASSETS
      return assets::get_dmx_evolution_stage_indices(stage.level);
#  endif
      break;
    case config::config_animation_dm_set_t::pen:
#  ifdef FEATURE_PEN_EMBEDDED_ASSETS
      return assets::get_pen_evolution_stage_indices(stage.level);
#  endif
      break;
    case config::config_animation_dm_set_t::pen20:
#  ifdef FEATURE_PEN20_EMBEDDED_ASSETS
      return assets::get_pen20_evolution_stage_indices(stage.level);
#  endif
      break;
    case config::config_animation_dm_set_t::dmc:
#  ifdef FEATURE_DMC_EMBEDDED_ASSETS
      return assets::get_dmc_evolution_stage_indices(stage.level);
#  endif
      break;
    case config::config_animation_dm_set_t::dmall:
#  ifdef FEATURE_DMALL_EMBEDDED_ASSETS
      return assets::get_dmall_evolution_stage_indices(stage.level);
#  endif
      break;
    }
    break;
  case animation_evolution_stage_t::type_t::Pkmn:
    if (layout == config::config_animation_sprite_sheet_layout_t::Pkmn) {
#  ifdef FEATURE_PKMN_EMBEDDED_ASSETS
      return assets::get_pkmn_evolution_stage_indices(stage.stage);
#  endif
    } else if (layout == config::config_animation_sprite_sheet_layout_t::Custom &&
               custom_set == config::config_animation_custom_set_t::pmd) {
#  ifdef FEATURE_PMD_EMBEDDED_ASSETS
      return assets::get_pmd_evolution_stage_indices(stage.stage);
#  endif
    }
    break;
  }
#endif
  return {};
}

BONGOCAT_NODISCARD static int32_t rand_animation_index(animation_thread_context_t& ctx,
                                                       const config::config_t& config) {
  using namespace assets;
  assert(ctx._local_copy_config);
  assert(ctx.shm);
  platform::random_xoshiro128& rng = ctx._rng;

  if constexpr (features::EnableEvolution) {
    assert(ctx.shm);
    if (config.randomize_index && config.random_stage.type != animation_evolution_stage_t::type_t::None) {
      const auto stage_indices = get_evolution_stage_indices(config.animation_sprite_sheet_layout, ctx.shm->anim_dm_set,
                                                             ctx.shm->anim_custom_set, config.random_stage);
      if (stage_indices.indices != BONGOCAT_NULLPTR && stage_indices.count > 0) {
        assert(stage_indices.count <= UINT32_MAX);
        const size_t i = rng.range(0, static_cast<uint32_t>(stage_indices.count - 1));
        assert(i < stage_indices.count);
        assert(stage_indices.indices[i] <= INT32_MAX);
        return static_cast<int32_t>(stage_indices.indices[i]);
      }
      BONGOCAT_LOG_WARNING("No sprites found for random_stage '%s', randomize from the whole set",
                           config::to_string(config.random_stage));
    }
  }

  if (config.randomize_index) {
    if constexpr (features::EnableLazyLoadAssets) {
      switch (config.animation_sprite_sheet_layout) {
      case config::config_animation_sprite_sheet_layout_t::None:
        return config.animation_index;
      case config::config_animation_sprite_sheet_layout_t::Bongocat:
        static_assert(BONGOCAT_ANIM_COUNT <= INT32_MAX && BONGOCAT_ANIM_COUNT <= UINT32_MAX);
        return BONGOCAT_ANIM_COUNT > 0 ? static_cast<int32_t>(rng.range(0, BONGOCAT_ANIM_COUNT - 1)) : 0;
      case config::config_animation_sprite_sheet_layout_t::Dm:
        switch (ctx.shm->anim_dm_set) {
        case config::config_animation_dm_set_t::None:
          return config.animation_index;
        case config::config_animation_dm_set_t::min_dm:
          static_assert(MIN_DM_ANIM_COUNT <= INT32_MAX && MIN_DM_ANIM_COUNT <= UINT32_MAX);
          return MIN_DM_ANIM_COUNT > 0 ? static_cast<int32_t>(rng.range(0, MIN_DM_ANIM_COUNT - 1)) : 0;
        case config::config_animation_dm_set_t::dm:
          static_assert(DM_ANIM_COUNT <= INT32_MAX && DM_ANIM_COUNT <= UINT32_MAX);
          return DM_ANIM_COUNT > 0 ? static_cast<int32_t>(rng.range(0, DM_ANIM_COUNT - 1)) : 0;
        case config::config_animation_dm_set_t::dm20:
          static_assert(DM20_ANIM_COUNT <= INT32_MAX && DM20_ANIM_COUNT <= UINT32_MAX);
          return DM20_ANIM_COUNT > 0 ? static_cast<int32_t>(rng.range(0, DM20_ANIM_COUNT - 1)) : 0;
        case config::config_animation_dm_set_t::dmx:
          static_assert(DMX_ANIM_COUNT <= INT32_MAX && DMX_ANIM_COUNT <= UINT32_MAX);
          return DMX_ANIM_COUNT > 0 ? static_cast<int32_t>(rng.range(0, DMX_ANIM_COUNT - 1)) : 0;
        case config::config_animation_dm_set_t::pen:
          static_assert(PEN_ANIM_COUNT <= INT32_MAX && PEN_ANIM_COUNT <= UINT32_MAX);
          return PEN_ANIM_COUNT > 0 ? static_cast<int32_t>(rng.range(0, PEN_ANIM_COUNT - 1)) : 0;
        case config::config_animation_dm_set_t::pen20:
          static_assert(PEN20_ANIM_COUNT <= INT32_MAX && PEN20_ANIM_COUNT <= UINT32_MAX);
          return PEN20_ANIM_COUNT > 0 ? static_cast<int32_t>(rng.range(0, PEN20_ANIM_COUNT - 1)) : 0;
        case config::config_animation_dm_set_t::dmc:
          static_assert(DMC_ANIM_COUNT <= INT32_MAX && DMC_ANIM_COUNT <= UINT32_MAX);
          return DMC_ANIM_COUNT > 0 ? static_cast<int32_t>(rng.range(0, DMC_ANIM_COUNT - 1)) : 0;
        case config::config_animation_dm_set_t::dmall:
          static_assert(DMALL_ANIM_COUNT <= INT32_MAX && DMALL_ANIM_COUNT <= UINT32_MAX);
          return DMALL_ANIM_COUNT > 0 ? static_cast<int32_t>(rng.range(0, DMALL_ANIM_COUNT - 1)) : 0;
        }
        break;
      case config::config_animation_sprite_sheet_layout_t::Pkmn:
        static_assert(PKMN_ANIM_COUNT <= INT32_MAX && PKMN_ANIM_COUNT <= UINT32_MAX);
        return PKMN_ANIM_COUNT > 0 ? static_cast<int32_t>(rng.range(0, PKMN_ANIM_COUNT - 1)) : 0;
      case config::config_animation_sprite_sheet_layout_t::MsAgent:
        static_assert(MS_AGENTS_ANIM_COUNT <= INT32_MAX && MS_AGENTS_ANIM_COUNT <= UINT32_MAX);
        return MS_AGENTS_ANIM_COUNT > 0 ? static_cast<int32_t>(rng.range(0, MS_AGENTS_ANIM_COUNT - 1)) : 0;
      case config::config_animation_sprite_sheet_layout_t::Custom:
        switch (ctx.shm->anim_custom_set) {
        case config::config_animation_custom_set_t::None:
          break;
        case config::config_animation_custom_set_t::misc:
          static_assert(MISC_ANIM_COUNT <= INT32_MAX && MISC_ANIM_COUNT <= UINT32_MAX);
          return MISC_ANIM_COUNT > 0 ? static_cast<int32_t>(rng.range(0, MISC_ANIM_COUNT - 1)) : 0;
        case config::config_animation_custom_set_t::pmd:
          static_assert(PMD_ANIM_COUNT <= INT32_MAX && PMD_ANIM_COUNT <= UINT32_MAX);
          return PMD_ANIM_COUNT > 0 ? static_cast<int32_t>(rng.range(0, PMD_ANIM_COUNT - 1)) : 0;
        case config::config_animation_custom_set_t::custom:
          if (config.animation_index == CUSTOM_ANIM_INDEX) {
            return config.animation_index;
          }
          break;
        }
      }
    }
    if constexpr (!features::EnableLazyLoadAssets || features::EnablePreloadAssets) {
      switch (config.animation_sprite_sheet_layout) {
      case config::config_animation_sprite_sheet_layout_t::None:
        return config.animation_index;
      case config::config_animation_sprite_sheet_layout_t::Bongocat:
        assert(ctx.shm->bongocat_anims.count > 0);
        assert(ctx.shm->bongocat_anims.count <= INT32_MAX && ctx.shm->bongocat_anims.count <= UINT32_MAX);
        return ctx.shm->bongocat_anims.count > 0
                   ? static_cast<int32_t>(rng.range(0, static_cast<uint32_t>(ctx.shm->bongocat_anims.count - 1)))
                   : 0;
      case config::config_animation_sprite_sheet_layout_t::Dm:
        switch (ctx.shm->anim_dm_set) {
        case config::config_animation_dm_set_t::None:
          return config.animation_index;
        case config::config_animation_dm_set_t::min_dm:
          assert(ctx.shm->min_dm_anims.count > 0);
          assert(ctx.shm->min_dm_anims.count <= INT32_MAX && ctx.shm->min_dm_anims.count <= UINT32_MAX);
          return ctx.shm->min_dm_anims.count > 0
                     ? static_cast<int32_t>(rng.range(0, static_cast<uint32_t>(ctx.shm->min_dm_anims.count - 1)))
                     : 0;
        case config::config_animation_dm_set_t::dm:
          assert(ctx.shm->dm_anims.count > 0);
          assert(ctx.shm->dm_anims.count <= INT32_MAX && ctx.shm->dm_anims.count <= UINT32_MAX);
          return ctx.shm->dm_anims.count > 0
                     ? static_cast<int32_t>(rng.range(0, static_cast<uint32_t>(ctx.shm->dm_anims.count - 1)))
                     : 0;
        case config::config_animation_dm_set_t::dm20:
          assert(ctx.shm->dm20_anims.count > 0);
          assert(ctx.shm->dm20_anims.count <= INT32_MAX && ctx.shm->dm20_anims.count <= UINT32_MAX);
          return ctx.shm->dm20_anims.count > 0
                     ? static_cast<int32_t>(rng.range(0, static_cast<uint32_t>(ctx.shm->dm20_anims.count - 1)))
                     : 0;
        case config::config_animation_dm_set_t::dmx:
          assert(ctx.shm->dmx_anims.count > 0);
          assert(ctx.shm->dmx_anims.count <= INT32_MAX && ctx.shm->dmx_anims.count <= UINT32_MAX);
          return ctx.shm->dmx_anims.count > 0
                     ? static_cast<int32_t>(rng.range(0, static_cast<uint32_t>(ctx.shm->dmx_anims.count - 1)))
                     : 0;
        case config::config_animation_dm_set_t::pen:
          assert(ctx.shm->pen_anims.count > 0);
          assert(ctx.shm->pen_anims.count <= INT32_MAX && ctx.shm->pen_anims.count <= UINT32_MAX);
          return ctx.shm->pen_anims.count > 0
                     ? static_cast<int32_t>(rng.range(0, static_cast<uint32_t>(ctx.shm->pen_anims.count - 1)))
                     : 0;
        case config::config_animation_dm_set_t::pen20:
          assert(ctx.shm->pen20_anims.count > 0);
          assert(ctx.shm->pen20_anims.count <= INT32_MAX && ctx.shm->pen20_anims.count <= UINT32_MAX);
          return ctx.shm->pen20_anims.count > 0
                     ? static_cast<int32_t>(rng.range(0, static_cast<uint32_t>(ctx.shm->pen20_anims.count - 1)))
                     : 0;
        case config::config_animation_dm_set_t::dmc:
          assert(ctx.shm->dmc_anims.count > 0);
          assert(ctx.shm->dmc_anims.count <= INT32_MAX && ctx.shm->dmc_anims.count <= UINT32_MAX);
          return ctx.shm->dmc_anims.count > 0
                     ? static_cast<int32_t>(rng.range(0, static_cast<uint32_t>(ctx.shm->dmc_anims.count - 1)))
                     : 0;
        case config::config_animation_dm_set_t::dmall:
          assert(ctx.shm->dmall_anims.count > 0);
          assert(ctx.shm->dmall_anims.count <= INT32_MAX && ctx.shm->dmall_anims.count <= UINT32_MAX);
          return ctx.shm->dmall_anims.count > 0
                     ? static_cast<int32_t>(rng.range(0, static_cast<uint32_t>(ctx.shm->dmall_anims.count - 1)))
                     : 0;
        }
        break;
      case config::config_animation_sprite_sheet_layout_t::Pkmn:
        assert(ctx.shm->pkmn_anims.count > 0);
        assert(ctx.shm->pkmn_anims.count <= INT32_MAX && ctx.shm->pkmn_anims.count <= UINT32_MAX);
        return ctx.shm->pkmn_anims.count > 0
                   ? static_cast<int32_t>(rng.range(0, static_cast<uint32_t>(ctx.shm->pkmn_anims.count - 1)))
                   : 0;
      case config::config_animation_sprite_sheet_layout_t::MsAgent:
        assert(ctx.shm->ms_anims.count > 0);
        assert(ctx.shm->ms_anims.count <= INT32_MAX && ctx.shm->ms_anims.count <= UINT32_MAX);
        return ctx.shm->ms_anims.count > 0
                   ? static_cast<int32_t>(rng.range(0, static_cast<uint32_t>(ctx.shm->ms_anims.count - 1)))
                   : 0;
      case config::config_animation_sprite_sheet_layout_t::Custom:
        switch (ctx.shm->anim_custom_set) {
        case config::config_animation_custom_set_t::None:
          break;
        case config::config_animation_custom_set_t::misc:
          assert(ctx.shm->misc_anims.count > 0);
          assert(ctx.shm->misc_anims.count <= INT32_MAX && ctx.shm->misc_anims.count <= UINT32_MAX);
          return ctx.shm->misc_anims.count > 0
                     ? static_cast<int32_t>(rng.range(0, static_cast<uint32_t>(ctx.shm->misc_anims.count - 1)))
                     : 0;
        case config::config_animation_custom_set_t::pmd:
          assert(ctx.shm->pmd_anims.count > 0);
          assert(ctx.shm->pmd_anims.count <= INT32_MAX && ctx.shm->pmd_anims.count <= UINT32_MAX);
          return ctx.shm->pmd_anims.count > 0
                     ? static_cast<int32_t>(rng.range(0, static_cast<uint32_t>(ctx.shm->pmd_anims.count - 1)))
                     : 0;
        case config::config_animation_custom_set_t::custom:
          if (config.animation_index == CUSTOM_ANIM_INDEX) {
            return config.animation_index;
          }
          break;
        }
      }
    }
  }

  return config.animation_index;
}

update_config_reload_sprite_sheet_result_t
update_config_reload_sprite_sheet(animation_thread_context_t& ctx,
                                  update_config_reload_sprite_sheet_options_t options) {
  using namespace assets;

  // read-only config
  assert(ctx._local_copy_config);
  const config::config_t& current_config = *ctx._local_copy_config;

  platform::LockGuard guard(ctx.anim_lock);
  assert(ctx.shm);
  animation_shared_memory_t& anim_shm = *ctx.shm;

  const auto old_anim_type = anim_shm.anim_type;
  const auto old_anim_dm_set = anim_shm.anim_dm_set;
  const auto old_anim_custom_set = anim_shm.anim_custom_set;
  const auto old_anim_index = anim_shm.anim_index;
  const auto old_last_evolution_timestamp = anim_shm.evolution.last_evolution_timestamp;
  const auto old_anim_index_from_config = anim_shm._old_anim_index_from_config;
  const auto old_anim_index_changed = anim_shm._anim_index_changed;
  const auto rollback_animation = [&] {
    anim_shm.anim_type = old_anim_type;
    anim_shm.anim_dm_set = old_anim_dm_set;
    anim_shm.anim_custom_set = old_anim_custom_set;
    anim_shm.anim_index = old_anim_index;
    anim_shm._old_anim_index_from_config = old_anim_index_from_config;
    anim_shm._anim_index_changed = old_anim_index_changed;
  };

  update_config_reload_sprite_sheet_result_t ret;
  ret.old_anim_index = old_anim_index;

  anim_shm.anim_type = current_config.animation_sprite_sheet_layout;
  anim_shm.anim_dm_set = current_config.animation_dm_set;
  anim_shm.anim_custom_set = current_config.animation_custom_set;
  /// @NOTE: set dm_set, etc. first so rand_animation_index works

  // change anim_index from config
  anim_shm._anim_index_changed = [&] {
    if constexpr (features::EnableEvolution) {
      // don't reset animation when initial anim_index (from config didn't change, but evolution is enabled)
      if (anim_shm._old_anim_index_from_config == current_config.animation_index &&
          old_anim_index != anim_shm._old_anim_index_from_config && !current_config.randomize_on_reload &&
          has_flag(old_anim_index_changed, anim_index_changed_t::Evolution)) {
        // assume evolution has changed the anim_index
        // keep current animation, if base don't have changed
        return anim_index_changed_t::NoChange;
      }
    }

    if (current_config._keep_old_animation_index) {
      return anim_index_changed_t::NoChange;
    }
    if (current_config.randomize_index &&
        (current_config.randomize_on_reload ||
         current_config.random_stage.type != animation_evolution_stage_t::type_t::None)) {
      return anim_index_changed_t::Randomize;
    }
    if (anim_shm._old_anim_index_from_config != current_config.animation_index) {
      return anim_index_changed_t::FromConfig;
    }

    return anim_index_changed_t::None;
  }();
  anim_shm.anim_index = [&] {
    switch (anim_shm._anim_index_changed) {
    case anim_index_changed_t::None:
      return anim_shm.anim_index;
    case anim_index_changed_t::NoChange:
      return old_anim_index;
    case anim_index_changed_t::FromConfig:
      return current_config.animation_index;
    case anim_index_changed_t::Randomize:
      return rand_animation_index(ctx, current_config);
    case anim_index_changed_t::Evolution:
      break;
    }

    return anim_shm.anim_index;
  }();
  anim_shm._old_anim_index_from_config = current_config.animation_index;

  if constexpr (features::EnableEvolution) {
    // change anim_index from evolution
    if (anim_shm.evolution._evolution_pending && anim_shm.evolution._swap_animation) {
      if (anim_shm.evolution._evolution_pending_animation_index >= 0) {
        assert(anim_shm.evolution._evolution_pending_animation_index <= INT32_MAX);
        anim_shm.anim_index = static_cast<int32_t>(anim_shm.evolution._evolution_pending_animation_index);
        anim_shm._anim_index_changed = flag_add(anim_shm._anim_index_changed, anim_index_changed_t::Evolution);
        ret.evolution = true;
      }
    }
    anim_shm.evolution._evolution_pending = false;
    anim_shm.evolution._swap_animation = false;
    anim_shm.evolution._evolution_pending_animation_index = -1;
  }

  [[maybe_unused]] const auto t0 = platform::get_current_time_us();
  const bool is_bongocat_svg = features::EnableBongocatSvg && ctx.shm &&
                               ctx.shm->anim_type == config::config_animation_sprite_sheet_layout_t::Bongocat;
  if (features::EnableLazyLoadAssets || is_bongocat_svg || options.force_reload) {
    auto [result, error] = hot_load_animation(ctx);
    if (error == bongocat_error_t::BONGOCAT_SUCCESS) {
      ret.animation_name_change = old_anim_index != ctx.shm->anim_index;
    } else {
      rollback_animation();
    }
  } else {
    if constexpr (features::EnableCustomSpriteSheetsAssets) {
      if (ctx._local_copy_config->_custom && static_cast<size_t>(ctx.shm->anim_index) == CUSTOM_ANIM_INDEX) {
        auto [result, error] = details::anim_load_custom_animation(ctx, *ctx._local_copy_config);
        if (error == bongocat_error_t::BONGOCAT_SUCCESS) {
          ctx.shm->anim = bongocat::move(result);
          ret.animation_name_change = old_anim_index != ctx.shm->anim_index;
        } else {
          rollback_animation();
        }
      }
    }
  }

  // init evolution data
  if constexpr (features::EnableEvolution) {
    assert(ctx.shm);
    const details::assets_set_scope_t assets_scope{details::get_assets_set_region_evol_data(*ctx.shm)};
    details::update_evolution_data(*ctx.shm);
    details::unload_assets_readonly_sections();
  }

  // reset animation
  anim_init_state(ctx);

  const auto now = platform::get_current_time_ms();
  // initial animation state
  anim_shm.animation_player_result.sprite_sheet_col =
      ctx._local_copy_config->idle_frame >= 1 ? ctx._local_copy_config->idle_frame : 0;
  anim_shm.animation_player_result.sprite_sheet_row =
      features::EnableCustomSpriteSheetsAssets && ctx._local_copy_config->_custom &&
              ctx._local_copy_config->custom_sprite_sheet_settings.idle_row_index > 0
          ? ctx._local_copy_config->custom_sprite_sheet_settings.idle_row_index
          : 0;
  anim_shm.last_wakeup_timestamp = now;
  if constexpr (features::EnableEvolution) {
    if (ret.animation_name_change) {
      anim_shm.evolution.last_evolution_timestamp = now;
    } else {
      anim_shm.evolution.last_evolution_timestamp = old_last_evolution_timestamp;
    }
  }

  [[maybe_unused]] const auto t1 = platform::get_current_time_us();

  ret.new_anim_index = ctx.shm->anim_index;

  BONGOCAT_LOG_DEBUG("Update sprite sheet; load assets in %.3fms (%.6fsec)", static_cast<double>(t1 - t0) / 1000.0,
                     static_cast<double>(t1 - t0) / 1000000.0);

  return ret;
}
void update_config(animation_thread_context_t& ctx, const config::config_t& config, uint64_t new_gen) {
  assert(ctx._local_copy_config);
  assert(ctx.shm);

  const bool force_reload = [&]() {
    const config::config_t& old_config = *ctx._local_copy_config;
    const config::config_t& new_config = config;

    if (new_config.animation_sprite_sheet_layout == config::config_animation_sprite_sheet_layout_t::Bongocat) {
      return /*old_config.invert_color != new_config.invert_color ||*/ old_config.animation_index !=
                 new_config.animation_index ||
             old_config.enable_antialiasing != new_config.enable_antialiasing ||
             (features::EnableBongocatSvg && old_config.cat_height != new_config.cat_height) ||
             (old_config.padding_x != new_config.padding_x || old_config.padding_y != new_config.padding_y);
    }

    return (old_config.animation_index != new_config.animation_index ||
            old_config.animation_dm_set != new_config.animation_dm_set ||
            old_config.animation_custom_set != new_config.animation_custom_set ||
            old_config.animation_sprite_sheet_layout != new_config.animation_sprite_sheet_layout) ||
           (old_config.padding_x != new_config.padding_x || old_config.padding_y != new_config.padding_y);
  }();

  *ctx._local_copy_config = config;
  details::update_cat_height_physical(ctx);
  update_config_reload_sprite_sheet(ctx, {.force_reload = force_reload});

  atomic_store(&ctx.config_seen_generation, new_gen);
  // Signal main that reload is done
  ctx.config_updated.notify_all();
}

namespace details {
  int phys_dim(scale_120_params params) {
    return scale_size_120(params);
  }
  void update_cat_height_physical(animation_thread_context_t& ctx) {
    ctx.shm->cat_height_phys = details::phys_dim({
        .logical = ctx._local_copy_config->cat_height,
        .scale120 = ctx.shm->scale120,
    });
  }

  void update_evolution_data([[maybe_unused]] animation_shared_memory_t& shm) {
#ifdef FEATURE_EVOLUTION
    assert(shm.anim_index >= 0);
    if (shm.anim_index >= 0) {
      switch (shm.anim_type) {
      case config::config_animation_sprite_sheet_layout_t::None:
        break;
      case config::config_animation_sprite_sheet_layout_t::Bongocat:
        break;
      case config::config_animation_sprite_sheet_layout_t::Dm:
        switch (shm.anim_dm_set) {
        case config::config_animation_dm_set_t::None:
          break;
        case config::config_animation_dm_set_t::min_dm:
#  ifdef FEATURE_MIN_DM_EMBEDDED_ASSETS
          shm.evolution.data = assets::get_min_dm_evolution_data(static_cast<size_t>(shm.anim_index));
#  endif
          break;
        case config::config_animation_dm_set_t::dm:
#  ifdef FEATURE_DM_EMBEDDED_ASSETS
          shm.evolution.data = assets::get_dm_evolution_data(static_cast<size_t>(shm.anim_index));
#  endif
          break;
        case config::config_animation_dm_set_t::dm20:
#  ifdef FEATURE_DM20_EMBEDDED_ASSETS
          shm.evolution.data = assets::get_dm20_evolution_data(static_cast<size_t>(shm.anim_index));
#  endif
          break;
        case config::config_animation_dm_set_t::dmx:
#  ifdef FEATURE_DMX_EMBEDDED_ASSETS
          shm.evolution.data = assets::get_dmx_evolution_data(static_cast<size_t>(shm.anim_index));
#  endif
          break;
        case config::config_animation_dm_set_t::pen:
#  ifdef FEATURE_PEN_EMBEDDED_ASSETS
          shm.evolution.data = assets::get_pen_evolution_data(static_cast<size_t>(shm.anim_index));
#  endif
          break;
        case config::config_animation_dm_set_t::pen20:
#  ifdef FEATURE_PEN20_EMBEDDED_ASSETS
          shm.evolution.data = assets::get_pen20_evolution_data(static_cast<size_t>(shm.anim_index));
#  endif
          break;
        case config::config_animation_dm_set_t::dmc:
#  ifdef FEATURE_DMC_EMBEDDED_ASSETS
          shm.evolution.data = assets::get_dmc_evolution_data(static_cast<size_t>(shm.anim_index));
#  endif
          break;
        case config::config_animation_dm_set_t::dmall:
#  ifdef FEATURE_DMALL_EMBEDDED_ASSETS
          shm.evolution.data = assets::get_dmall_evolution_data(static_cast<size_t>(shm.anim_index));
#  endif
          break;
        }
        break;
      case config::config_animation_sprite_sheet_layout_t::MsAgent:
        break;
      case config::config_animation_sprite_sheet_layout_t::Pkmn:
#  ifdef FEATURE_PKMN_EMBEDDED_ASSETS
        shm.evolution.data = assets::get_pkmn_evolution_data(static_cast<size_t>(shm.anim_index));
#  endif
        break;
      case config::config_animation_sprite_sheet_layout_t::Custom:
        switch (shm.anim_custom_set) {
        case config::config_animation_custom_set_t::None:
          break;
        case config::config_animation_custom_set_t::misc:
          break;
        case config::config_animation_custom_set_t::pmd:
#  ifdef FEATURE_PMD_EMBEDDED_ASSETS
          shm.evolution.data = assets::get_pmd_evolution_data(static_cast<size_t>(shm.anim_index));
#  endif
          break;
        case config::config_animation_custom_set_t::custom:
          break;
        }
        break;
      }
    }

    constexpr bool TEST_EVOL_DATA = false;
    if constexpr (TEST_EVOL_DATA) {
      shm.evolution.data.conditions.min_lvl = -1;
      switch (shm.anim_type) {
      case config::config_animation_sprite_sheet_layout_t::None:
        break;
      case config::config_animation_sprite_sheet_layout_t::Bongocat:
        break;
      case config::config_animation_sprite_sheet_layout_t::Dm:
        switch (shm.anim_dm_set) {
        case config::config_animation_dm_set_t::None:
          break;
        case config::config_animation_dm_set_t::min_dm:
          shm.evolution.data.conditions.next_evolution_time_sec = 15;
          break;
        case config::config_animation_dm_set_t::dm:
          shm.evolution.data.conditions.next_evolution_time_sec = 20;
          break;
        case config::config_animation_dm_set_t::dm20:
          shm.evolution.data.conditions.next_evolution_time_sec = 30;
          break;
        case config::config_animation_dm_set_t::dmx:
          break;
        case config::config_animation_dm_set_t::pen:
          break;
        case config::config_animation_dm_set_t::pen20:
          break;
        case config::config_animation_dm_set_t::dmc:
          break;
        case config::config_animation_dm_set_t::dmall:
          shm.evolution.data.conditions.next_evolution_time_sec = 30;
          break;
        }
        break;
      case config::config_animation_sprite_sheet_layout_t::MsAgent:
        break;
      case config::config_animation_sprite_sheet_layout_t::Pkmn:
        shm.evolution.data.conditions.next_evolution_time_sec = 10;
        break;
      case config::config_animation_sprite_sheet_layout_t::Custom:
        break;
      }
    }
#endif
  }
}  // namespace details

}  // namespace bongocat::animation
