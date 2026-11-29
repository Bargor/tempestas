#pragma once

#include "game_event.h"

#include <ecs/registry.h>

namespace tst::pathfinder {



class transaction {
public:
    transaction(ecs::registry& registry);

    ecs::entity create_entity();
    void destroy_entity(ecs::entity entity);
    void add_event(game_event&& event);

    [[nodiscard]] bool commit();
    void abort();

private:
    ecs::registry& m_registry;

    std::vector<game_event> m_events;
};

class game_state {
public:
    game_state(ecs::registry& registry);

    // Add methods to manage the game state here (transactions)
    transaction start_transaction();

private:
    ecs::registry& m_registry;
};

} // namespace tst::pathfinder
