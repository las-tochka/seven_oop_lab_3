cmake_minimum_required(VERSION 3.10)
project(npc_fight)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SIMULATION_SOURCES
    src/npc.cpp
    src/dragon.cpp
    src/knight.cpp
    src/princess.cpp
    src/visitor.cpp
    src/simulation.cpp
    simulation_main.cpp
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
)

add_executable(simulation ${SIMULATION_SOURCES} ${HEADERS})
target_include_directories(simulation PRIVATE include)
target_link_libraries(simulation pthread)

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
