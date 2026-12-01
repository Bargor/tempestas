#include "components/common.h"
#include "pathfinder/game_state.h"
#include "pathfinder/session.h"
#include "pathfinder/util/dice_roller.h"

#include <gtest/gtest.h>

using namespace tst::pathfinder;
using namespace tst;

TEST(session_test, create_session) {
    ecs::registry m_registry;
    dice_roller m_roller{42};
    m_registry.register_component<perception_data>();

    session s = session::new_session(m_registry, m_roller);
}