#pragma once

#include "components/npc_data.h"
#include "components/player_data.h"

#include <ecs/entity.h>
#include <ecs/sparse_set.h>

namespace tst::ecs {
class registry;
}

namespace tst::pathfinder {

class game_state;

class component_factory {
public:
    component_factory(ecs::registry& registry, game_state& state);

    ecs::entity create_npc(const npc_data& data);
    ecs::entity create_player_character(const player_data& data);

private:
    ecs::registry& m_registry; // TODO: Use game_state instead of registry
    game_state& m_game_state;
};

} // namespace tst::pathfinder