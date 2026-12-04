set(GAME_SOURCES
    application.cpp
    main.cpp
)

set(GAME_HEADERS
    application.h
)

tst_add_executable(tempestas 
    "${GAME_HEADERS}"
    "${GAME_SOURCES}"
)

target_link_libraries(tempestas
    PRIVATE
        glfw
        fmt::fmt
        tst::ecs
        tst::pathfinder
        tst::rendering)
