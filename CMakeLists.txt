cmake_minimum_required(VERSION 3.10)

project(TrafficOptimizer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

#  Tell CMake where to find your Blueprints (.h files)
include_directories(include)

#Tell CMake to compile these specific files into an executable named "sim"
add_executable(sim 
    src/main.cpp 
    src/Intersection.cpp
    # src/QLearningAgent.cpp (We will uncomment this when we build it!)
)