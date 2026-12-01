#include "pathfinder.h"

#include <components/common.h>
#include <ecs/registry.h>

namespace tst::pathfinder {

pathfinder::pathfinder(ecs::registry& registry, uint32_t seed) : m_registry(registry), m_roller(seed) {
    register_components();
}

void pathfinder::register_components() {
    m_registry.register_component<ability_data>();
    m_registry.register_component<perception_data>();
    m_registry.register_component<hp_data>();
    m_registry.register_component<skills_data>();
    m_registry.register_component<language_data>();
    m_registry.register_component<speed_data>();
}

session pathfinder::new_session() {
    return session::new_session(m_registry, m_roller);
}

} // namespace tst::pathfinder