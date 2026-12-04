#pragma once

#include "application/arg_parser.h"
#include "application/input_processor.h"
#include "application/main_window.h"

#include <ecs/registry.h>
#include <pathfinder/pathfinder.h>

namespace tst::device {
class monitor;
}

namespace tst::application {

class application final {
public:
    application(program_params params, const device::monitor& monitor) noexcept;

    void run() noexcept;

private:
    program_params m_program_params;
    event_processor<event> m_events_processor;
    main_window m_main_window;
    input_processor m_input_processor;
    ecs::registry m_registry;
    pathfinder::pathfinder m_pathfinder;
};

} // namespace tst::application
