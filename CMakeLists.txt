cmake_minimum_required(VERSION 3.15)
project(ProductionLineBalancing)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включить все предупреждения
if(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -pedantic")
endif()

# Настройка путей
set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/include)
set(SOURCE_DIR ${CMAKE_SOURCE_DIR}/src)

# Включить директории с заголовками
include_directories(${INCLUDE_DIR})

# Основное приложение
add_executable(production_line_balancing
    ${SOURCE_DIR}/main.cpp
    ${SOURCE_DIR}/Operation.cpp
    ${SOURCE_DIR}/Workstation.cpp
    ${SOURCE_DIR}/ProductionLine.cpp
    ${SOURCE_DIR}/BalanceProblem.cpp
    ${SOURCE_DIR}/HillClimbingSolver.cpp
    ${SOURCE_DIR}/BeamSearchSolver.cpp
    ${SOURCE_DIR}/SimulatedAnnealingSolver.cpp
    ${SOURCE_DIR}/Evaluator.cpp
    ${SOURCE_DIR}/NeighborGenerator.cpp
)
