cmake_minimum_required(VERSION 3.15)
project(mau_mau
    VERSION 1.0.0
    DESCRIPTION "Mau-mau card game simulation with custom data structures"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wnon-virtual-dtor)
endif()

# Opt-in sanitizers:  cmake -DENABLE_SANITIZERS=ON ..
option(ENABLE_SANITIZERS "Enable Address/UB sanitizers (GCC/Clang only)" OFF)
if(ENABLE_SANITIZERS AND NOT MSVC)
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -g)
    add_link_options(-fsanitize=address,undefined)
endif()

# Core library (engine) — keeps main.cpp and tests decoupled.
add_library(mau_mau_core
    src/Card.cpp
    src/Player.cpp
    src/PlayerList.cpp
    src/Game.cpp
)
target_include_directories(mau_mau_core PUBLIC include)

# Executable
add_executable(mau_mau src/main.cpp)
target_link_libraries(mau_mau PRIVATE mau_mau_core)

# Tests
enable_testing()
add_executable(mau_mau_tests
    tests/test_main.cpp
    tests/test_card.cpp
    tests/test_stack.cpp
    tests/test_player_list.cpp
    tests/test_game.cpp
)
target_link_libraries(mau_mau_tests PRIVATE mau_mau_core)
add_test(NAME unit_tests COMMAND mau_mau_tests)
