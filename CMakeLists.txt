cmake_minimum_required(VERSION 3.10)
project(GraphAlgorithms)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -g")

# Source files
set(SOURCES
        main.cpp
        Graph.cpp
        Node.cpp
        Algorithms.cpp
        Queue.cpp
        Stack.cpp
        UnionFind.cpp
)

# Header files (optional, for IDE purposes)
set(HEADERS
        Graph.hpp
        Node.hpp
        Algorithms.hpp
        Queue.hpp
        Stack.hpp
        UnionFind.hpp
        Edge.hpp
        NodeData.hpp
)

add_executable(GraphAlgorithms ${SOURCES} ${HEADERS})

# Optional: Add target for tests
add_executable(Tests
        test.cpp
        Graph.cpp
        Node.cpp
        Algorithms.cpp
        Queue.cpp
        Stack.cpp
        UnionFind.cpp
)
