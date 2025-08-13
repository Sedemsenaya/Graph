cmake_minimum_required(VERSION 3.27)
project(CS415_PROJECT_1_MODIFIED)

set(CMAKE_CXX_STANDARD 17)

add_executable(CS415_PROJECT_1_MODIFIED main.cpp
        NeighborGraph.cpp
        Vertex.hpp
        Vertex.cpp
        Graph.hpp
        Graph.cpp)
