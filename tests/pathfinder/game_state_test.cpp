#include "ecs/registry.h"
#include "pathfinder/game_state.h"

#include <gtest/gtest.h>

using namespace tst::pathfinder;
using namespace tst;

TEST(game_state_test, start_transaction) {
    ecs::registry registry;
    game_state state(registry);
    transaction txn = state.start_transaction();
    EXPECT_TRUE(txn.commit());
}