#include "component_factory.h"

#include "game_state.h"

#include <ecs/registry.h>

namespace tst::pathfinder {

component_factory::component_factory(ecs::registry& registry, game_state& state)
    : m_registry(registry), m_game_state(state) {
}

ecs::entity component_factory::create_npc(const npc_data& data) {
    auto transaction = m_game_state.start_transaction();

    const auto entity = transaction.create_entity();

    m_registry.emplace<ability_data>(entity, data.ability_scores);
    m_registry.emplace<hp_data>(entity, data.hit_points);
    m_registry.emplace<perception_data>(entity, data.perception_score);
    m_registry.emplace<language_data>(entity, data.languages);
    m_registry.emplace<speed_data>(entity, data.speed);
    m_registry.emplace<skills_data>(entity, data.skills);

    const auto result = transaction.commit();
    if (!result) {
        // TODO: abort transaction handling
    }
    return entity;
}

ecs::entity component_factory::create_player_character(const player_data& data) {
    auto transaction = m_game_state.start_transaction();

    const auto entity = transaction.create_entity();

    m_registry.emplace<ability_data>(entity, data.ability_scores);
    m_registry.emplace<hp_data>(entity, data.hit_points);
    m_registry.emplace<perception_data>(entity, data.perception_score);
    m_registry.emplace<language_data>(entity, data.languages);
    m_registry.emplace<speed_data>(entity, data.speed);
    m_registry.emplace<skills_data>(entity, data.skills);

    const auto result = transaction.commit();
    if (!result) {
        // TODO: abort transaction handling
    }
    return entity;
}

} // namespace tst::pathfinder