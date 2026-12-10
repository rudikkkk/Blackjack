cmake_minimum_required(VERSION 3.20)
project(blackjack LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_FRONTEND "Build GUI executable" ON)
option(BUILD_TESTS "Build unit tests" ON)

add_library(blackjack_backend
    src/backend/deck.cpp
    src/backend/hand.cpp
    src/backend/game.cpp
)
target_include_directories(blackjack_backend PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include/backend
)
target_compile_options(blackjack_backend PRIVATE
    -Wall -Wextra -Wpedantic -Wconversion -Wshadow
)

if(BUILD_FRONTEND)
    add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/FrontUI)

    add_executable(blackjack_exe
        src/main.cpp
        src/frontend/app.cpp
        src/frontend/screen.cpp
        src/frontend/screen_manager.cpp
        src/frontend/player_panel.cpp
        src/frontend/card_renderer.cpp
        src/frontend/screens/menu_screen.cpp
        src/frontend/screens/rules_screen.cpp
        src/frontend/screens/player_count_screen.cpp
        src/frontend/screens/game_screen.cpp
        src/frontend/screens/result_screen.cpp
    )
    target_include_directories(blackjack_exe PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    )
    target_link_libraries(blackjack_exe PRIVATE blackjack_backend FrontUI::frontui)
    if(MSVC)
        target_compile_options(blackjack_exe PRIVATE /utf-8)
    endif()
    target_compile_definitions(blackjack_exe PRIVATE
        ASSETS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/include/assets"
    )
endif()

if(BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()

    add_executable(blackjack_tests
        tests/hand_deck_test.cpp
        tests/game_test.cpp
    )
    target_link_libraries(blackjack_tests PRIVATE
        blackjack_backend
        GTest::gtest_main
    )

    include(GoogleTest)
    gtest_discover_tests(blackjack_tests)
endif()
