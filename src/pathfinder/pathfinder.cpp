#include "pathfinder.h"

#include <components/common.h>
#include <ecs/registry.h>

namespace tst::pathfinder {

pathfinder::pathfinder(ecs::registry& registry, uint32_t seed) : m_registry(registry), m_roller(seed) {
    register_components();
}

void pathfinder::register_components() {
    m_registry.register_component<stats>();
    m_registry.register_component<perception>();
    m_registry.register_component<hp>();
    m_registry.register_component<skills>();
    m_registry.register_component<language_flags>();
    m_registry.register_component<speed>();
}

session pathfinder::new_session() {
    return session::new_session(m_registry, m_roller);
}

} // namespace tst::pathfinder