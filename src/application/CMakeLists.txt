set(APPLICATION_SOURCES
    arg_parser.cpp
    data_loader.cpp
    glfw_context.cpp
    glfw_window.cpp
    input_processor.cpp
    main_window.cpp
    window.cpp
)

set(APPLICATION_HEADERS
    arg_parser.h
    data_loader.h
    event.h
    event_processor.h
    glfw_context.h
    glfw_window.h
    main_window.h
    input_processor.h
    window.h
)

tst_add_library(application
    "${APPLICATION_HEADERS}"
    "${APPLICATION_SOURCES}"
)

target_link_libraries(application
    PUBLIC
        tst::core
        tst::device
        glfw
        fmt::fmt
)
