cmake_minimum_required(VERSION 3.16)

project(jm240220 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(jm240220

        asp2dz2p1.cpp
        Tree.cpp
        Simulation.cpp
        Insert.cpp
        Find.cpp
)

target_include_directories(jm240220 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})