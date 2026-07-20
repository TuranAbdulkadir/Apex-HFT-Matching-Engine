cmake_minimum_required(VERSION 3.20)
project(ApexHFT VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Extreme optimizations for High-Frequency Trading
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -march=native -ffast-math -pthread")

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(apex_hft ${SOURCES})
