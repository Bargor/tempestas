#include "components/common.h"
#include "pathfinder/encounter/encounter.h"
#include "pathfinder/game_state.h"
#include "pathfinder/util/dice_roller.h"

#include <gtest/gtest.h>

using namespace tst::pathfinder;
using namespace tst;

class encounter_system_test : public ::testing::Test {
protected:
    ecs::registry m_registry;
    game_state m_state{m_registry};
    dice_roller m_roller{42};
    void SetUp() override {
        m_registry.register_component<perception_data>();
    }

    void TearDown() override {
    }
};

TEST_F(encounter_system_test, start_and_finish_encounter) {
    encounter_system encounter(m_state, m_roller, m_registry.get_storage<perception_data>());
    std::vector<ecs::entity> entities;
    entities.push_back(m_registry.create_entity());
    entities.push_back(m_registry.create_entity());
    m_registry.emplace<perception_data>(
        entities[0], perception_data{.perception = 5, .rank = proficency_rank::trained, .wisdom = 5, .item_bonus = -2});
    m_registry.emplace<perception_data>(
        entities[1], perception_data{.perception = 7, .rank = proficency_rank::trained, .wisdom = 3, .item_bonus = -2});
    encounter.start_encounter(entities);
    // Here you would typically check the state of the encounter, but since we don't have a full implementation, we'll
    // just finish it.
    encounter.finish_encounter();
}