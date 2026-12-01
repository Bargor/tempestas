#pragma once

#include <ecs/entity.h>

#include <cstdint>
#include <variant>

namespace tst::pathfinder {
struct game_event {
    // Define the properties of a game event
    struct apply_damage {
        int32_t damage;
    };

    struct attack {
        ecs::entity attacker;
        ecs::entity target;
        bool hit;
    };

    using payload = std::variant<attack, apply_damage>;

    payload data{};
    // Assigned by event_processor when the event is queued. Zero means not queued.
    uint64_t event_id{};
};

static_assert(std::is_default_constructible_v<game_event>, "event must be default-constructible");
static_assert(std::is_trivially_copy_constructible_v<game_event>, "event must be trivially copy-constructible");
static_assert(std::is_trivially_copy_assignable_v<game_event>, "event must be trivially copy-assignable");

} // namespace tst::pathfinder