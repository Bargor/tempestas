#include "game_state.h"

namespace tst::pathfinder {

transaction::transaction(ecs::registry& registry) : m_registry(registry) {
}

ecs::entity transaction::create_entity() {
    return m_registry.create_entity();
}

void transaction::destroy_entity(ecs::entity entity) {
    m_registry.destroy_entity(entity);
}

void transaction::add_event(game_event&& event) {
    m_events.push_back(std::move(event));
}

bool transaction::commit() {
    // Here you would implement the logic to apply the changes made in the transaction
    // For now, we just clear the events and return true to indicate success
    m_events.clear();
    return true;
}

game_state::game_state(ecs::registry& registry) : m_registry(registry) {
}

transaction game_state::start_transaction() {
    return transaction(m_registry);
}

} // namespace tst::pathfinder