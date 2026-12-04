set(GAME_TEST_SOURCES
    application_test.cpp
)

tst_add_executable(game_test
    ""
    "${GAME_TEST_SOURCES}"
)

target_link_libraries(game_test
    PRIVATE
        GTest::gtest_main
        tst::application
        tst::ecs
        tst::game
)

add_test(NAME game.tests COMMAND game_test)
