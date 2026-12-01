#include "ecs/registry.h"
#include "pathfinder/component_factory.h"
#include "pathfinder/components/npc_data.h"
#include "pathfinder/components/player_data.h"
#include "pathfinder/game_state.h"

#include <gtest/gtest.h>

using namespace tst::pathfinder;
using namespace tst;

class component_factory_test : public ::testing::Test {
protected:
    ecs::registry registry;

    void SetUp() override {
        registry.register_component<ability_data>();
        registry.register_component<perception_data>();
        registry.register_component<hp_data>();
        registry.register_component<skills_data>();
        registry.register_component<language_data>();
        registry.register_component<speed_data>();
    }

    void TearDown() override {
    }
};

TEST_F(component_factory_test, create_npc) {
    game_state game_state(registry);
    component_factory factory(registry, game_state);

    ability_data abilities{
        .strength = 1,
        .dexterity = 2,
        .constitution = 3,
        .intelligence = 4,
        .wisdom = 5,
        .charisma = 6,
    };

    perception_data p{.perception = 5, .rank = proficency_rank::trained, .wisdom = 5, .item_bonus = -2};

    language_data languages = language_flag_bits::common;

    speed_data s{
        .value = 30,
    };

    hp_data hit_points{
        .current = 30,
        .max = 50,
        .temp = 10,
    };

    npc_data data{.ability_scores = abilities,
                  .perception_score = p,
                  .languages = languages,
                  .speed = s,
                  .hit_points = hit_points,
                  .skills = {}};

    const auto npc_entity = factory.create_npc(data);

    EXPECT_EQ(registry.get<ability_data>(npc_entity)->constitution, 3);
    EXPECT_EQ(registry.get<hp_data>(npc_entity)->temp, 10);
    EXPECT_EQ(registry.get<perception_data>(npc_entity)->rank, proficency_rank::trained);
    EXPECT_EQ(registry.get<speed_data>(npc_entity)->value, 30);

    auto hp = registry.get<hp_data>(npc_entity);
    hp->current = 10;

    EXPECT_EQ(registry.get<hp_data>(npc_entity)->current, 10);
}

TEST_F(component_factory_test, create_player) {
    game_state game_state(registry);
    component_factory factory(registry, game_state);

    ability_data abilities{
        .strength = 1,
        .dexterity = 2,
        .constitution = 3,
        .intelligence = 4,
        .wisdom = 5,
        .charisma = 6,
    };

    perception_data p{.perception = 5, .rank = proficency_rank::trained, .wisdom = 5, .item_bonus = -2};

    language_data languages = language_flag_bits::common;

    speed_data s{
        .value = 30,
    };

    hp_data hit_points{
        .current = 30,
        .max = 50,
        .temp = 10,
    };

    player_data data{.ability_scores = abilities,
                     .perception_score = p,
                     .languages = languages,
                     .speed = s,
                     .hit_points = hit_points,
                     .skills = {}};

    const auto npc_entity = factory.create_player_character(data);

    EXPECT_EQ(registry.get<ability_data>(npc_entity)->constitution, 3);
    EXPECT_EQ(registry.get<hp_data>(npc_entity)->temp, 10);
    EXPECT_EQ(registry.get<perception_data>(npc_entity)->rank, proficency_rank::trained);
    EXPECT_EQ(registry.get<speed_data>(npc_entity)->value, 30);

    auto hp = registry.get<hp_data>(npc_entity);
    hp->current = 10;

    EXPECT_EQ(registry.get<hp_data>(npc_entity)->current, 10);
}
