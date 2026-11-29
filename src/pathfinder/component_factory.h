#pragma once

#include <ecs/entity.h>
#include <ecs/sparse_set.h>
#include <components/player_data.h>
#include <components/npc_data.h>

namespace tst::ecs {
class registry;
}

namespace tst::pathfinder {

class game_state;

class component_factory {
public:
    component_factory(ecs::registry& registry);

    ecs::entity create_npc(game_state& game_state, const npc_data& data);
    ecs::entity create_player_character(game_state& game_state, const player_data& data);

private:
    ecs::registry& m_registry;
};

}