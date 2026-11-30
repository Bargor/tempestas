#pragma once

#include <core/util/flags.h>
#include <cstdint>
#include <vector>

namespace tst::pathfinder {

enum class proficency_rank : uint8_t {
    untrained,
    trained,
    expert,
    master,
    legendary
};

enum class language_flag_bits : uint32_t {
    common = 0x0001,
    dwarven = 0x0002,
    elven = 0x0004,
    gnomish = 0x0008,
    goblin = 0x0010,
    halfling = 0x0020,
    orcish = 0x0040,
    abyssal = 0x0080,
    draconic = 0x0100,
    infernal = 0x0200,
};

using language_data = core::flags<language_flag_bits>;

struct ability_data {
    int32_t strength;
    int32_t dexterity;
    int32_t constitution;
    int32_t intelligence;
    int32_t wisdom;
    int32_t charisma;
};

struct perception_data {
    int32_t perception;
    proficency_rank rank;
    int32_t wisdom;
    int32_t item_bonus;
};

struct hp_data {
    uint32_t current;
    uint32_t max;
    uint32_t temp;
};

struct skill_data {
    proficency_rank proficiency;
    int32_t ability_modifier;
    int32_t bonus;
};

struct skills_data {
    skill_data acrobatics;
    skill_data arcana;
    skill_data athletics;
    skill_data crafting;
    skill_data deception;
    skill_data diplomacy;
    skill_data intimidation;
    skill_data investigation;
    skill_data medicine;
    skill_data nature;
    skill_data occultism;
    skill_data performance;
    skill_data religion;
    skill_data society;
    skill_data stealth;
    skill_data survival;
    skill_data thievery;
};

struct speed_data {
    uint32_t value;
};

} // namespace tst::pathfinder