#ifndef BONGOCAT_ANIMATION_EVOLUTION_STAGE_H
#define BONGOCAT_ANIMATION_EVOLUTION_STAGE_H

#include "utils/error.h"

#include <cstdint>

// #include <type_traits>

/// @NOTE: own header (no dependencies), so config/config.h can use the stage (random_stage)
namespace bongocat::animation {
enum class animation_dm_evolution_stage_t : int8_t {
  Unknown = -1,
  Egg = 0,
  BabyI,
  BabyII,
  Child,
  Adult,
  Perfect,
  Ultimate,
  SuperUltimate,
};
enum class animation_pkmn_evolution_stage_t : int8_t {
  Unknown = -1,
  Baby = 0,
  StageI,
  StageII,
  StageIII,
  Mega,
  Gmax,
};
struct animation_evolution_stage_t {
  union {
    animation_dm_evolution_stage_t level;
    animation_pkmn_evolution_stage_t stage;
  };
  enum class type_t : uint8_t {
    None,
    Dm,
    Pkmn,
  } type{type_t::None};

  constexpr animation_evolution_stage_t() noexcept : level(animation_dm_evolution_stage_t::Unknown) {}
  constexpr animation_evolution_stage_t(animation_dm_evolution_stage_t l) noexcept : level(l), type(type_t::Dm) {}
  constexpr animation_evolution_stage_t(animation_pkmn_evolution_stage_t s) noexcept : stage(s), type(type_t::Pkmn) {}

  constexpr animation_evolution_stage_t(const animation_evolution_stage_t&) noexcept = default;
  constexpr animation_evolution_stage_t(animation_evolution_stage_t&&) noexcept = default;
  constexpr animation_evolution_stage_t& operator=(const animation_evolution_stage_t&) noexcept = default;
  constexpr animation_evolution_stage_t& operator=(animation_evolution_stage_t&&) noexcept = default;
  ~animation_evolution_stage_t() noexcept = default;

  constexpr animation_evolution_stage_t& operator=(animation_dm_evolution_stage_t l) noexcept {
    type = type_t::Dm;
    level = l;
    return *this;
  }
  constexpr animation_evolution_stage_t& operator=(animation_pkmn_evolution_stage_t s) noexcept {
    type = type_t::Pkmn;
    stage = s;
    return *this;
  }

  // BONGOCAT_NODISCARD constexpr animation_evolution_stage_type_t type() const noexcept { return m_type; }
  // BONGOCAT_NODISCARD constexpr bool is_dm() const noexcept { return m_type == animation_evolution_stage_type_t::Dm; }
  // BONGOCAT_NODISCARD constexpr bool is_pkmn() const noexcept { return m_type ==
  // animation_evolution_stage_type_t::Pkmn; }

  BONGOCAT_NODISCARD constexpr bool operator==(const animation_evolution_stage_t& other) const noexcept {
    if (type != other.type) {
      return false;
    }
    switch (type) {
    case type_t::Dm:
      return level == other.level;
    case type_t::Pkmn:
      return stage == other.stage;
    case type_t::None:
      return type == other.type;
    }
    return false;
  }
};
// static_assert(sizeof(animation_evolution_stage_t) == sizeof(uint8_t) + sizeof(int8_t));
// static_assert(std::is_trivially_copyable_v<animation_evolution_stage_t>);
}  // namespace bongocat::animation

#endif
