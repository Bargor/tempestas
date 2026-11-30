#pragma once

#include "components/common.h"

#include <cstdint>
#include <vector>

namespace tst::pathfinder {

struct player_data {
    ability_data ability_scores;
    perception_data perception_score;

    language_data languages;

    speed_data speed;
    hp_data hit_points;

    skills_data skills;
};

} // namespace tst::pathfinder