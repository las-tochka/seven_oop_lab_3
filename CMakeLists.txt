cmake_minimum_required(VERSION 3.10)
project(npc_fight)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SIMULATION_COMMON_SOURCES
    src/npc.cpp
    src/dragon.cpp
    src/knight.cpp
    src/princess.cpp
    src/visitor.cpp
    src/simulation.cpp
    src/simulation_threads.cpp
    src/simulation_coroutine.cpp
)

set(HEADERS
    include/npc.h
    include/dragon.h
    include/knight.h
    include/princess.h
    include/visitor.h
    include/factory.h
    include/simulation.h
    include/fight_manager.h
    include/coroutine.h
    include/simulation_made.h
)

add_executable(simulation_threads
    simulation_main.cpp
    ${SIMULATION_COMMON_SOURCES}
    ${HEADERS}
)

target_include_directories(simulation_threads PRIVATE include)
target_link_libraries(simulation_threads pthread)

add_executable(simulation_coroutine
    coroutine_main.cpp
    ${SIMULATION_COMMON_SOURCES}
    ${HEADERS}
)

target_include_directories(simulation_coroutine PRIVATE include)
target_link_libraries(simulation_coroutine pthread)

enable_testing()
find_package(GTest REQUIRED)
include_directories(${GTEST_INCLUDE_DIRS} include)

add_executable(tests
    tests/tests.cpp
    src/npc.cpp
    src/dragon.cpp
    src/knight.cpp
    src/princess.cpp
    src/visitor.cpp
)

target_link_libraries(tests
    ${GTEST_LIBRARIES}
    pthread
)

add_test(NAME npc_tests COMMAND tests)
