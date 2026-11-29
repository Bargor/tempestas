#include "component_factory.h"

#include "game_state.h"

#include <ecs/registry.h>

namespace tst::pathfinder {

component_factory::component_factory(ecs::registry& registry)
    : m_registry(registry) {
}

ecs::entity component_factory::create_npc(game_state& game_state, const npc_data& data) {
    auto transaction = game_state.start_transaction();

    const auto entity = transaction.create_entity();

    m_registry.emplace<stats>(entity, data.ability_scores);
    m_registry.emplace<hp>(entity, data.hit_points);
    m_registry.emplace<perception>(entity, data.perception_score);
    m_registry.emplace<language_flags>(entity, data.languages);
    m_registry.emplace<skills>(entity, data.skills);

    const auto result = transaction.commit();
    if (!result) {
    }
    return entity;
}

ecs::entity component_factory::create_player_character(game_state& game_state, const player_data& data) {
    auto transaction = game_state.start_transaction();

    const auto entity = transaction.create_entity();

    m_registry.emplace<stats>(entity, data.ability_scores);
    m_registry.emplace<hp>(entity, data.hit_points);
    m_registry.emplace<perception>(entity, data.perception_score);
    m_registry.emplace<language_flags>(entity, data.languages);
    m_registry.emplace<skills>(entity, data.skills);

    const auto result = transaction.commit();
    if (!result) {
    }
    return entity;
}

} // namespace tst::pathfinder