// Omri Sabag
// Mail - gunrhxcd2001@gmail.com
#include "Node.hpp"
#pragma once


#ifndef GRAPH_HPP
#define GRAPH_HPP


namespace graph {
    class Graph {
        int vertexs;
        Node **adjacencyList;

    public:
        /**
         * @brief Constructs a graph with a specified number of vertices.
         *
         * Initializes an adjacency list for an undirected graph with the given
         * number of vertices. Each vertex's adjacency list is initially empty.
         *
         * @param numOfVertices Number of vertices in the graph (must be positive).
         * @throws std::string if numOfVertices is less than or equal to zero.
         */
        Graph(int numOfVertices);


        /**
        * @brief Destructor for the Graph class.
        *
        * Deallocates all dynamically allocated memory used for the adjacency list.
        * Ensures no memory leaks by deleting each node in each vertex's list,
        * and then deleting the adjacency list array itself.
        */
        ~Graph();

        /**
        * @brief Adds an undirected edge between two vertices with an optional weight.
        *
        * Adds an edge from `src` to `dest` and from `dest` to `src`, since the graph is undirected.
        * If the edge already exists, or if the given vertex indices are invalid, an exception is thrown.
        * The weight parameter is optional and defaults to 1 if not provided.
        *
        * @param src Source vertex index.
        * @param dest Destination vertex index.
        * @param weight Weight of the edge (default is 1).
        * @throws std::string if vertices are out of range or the edge already exists.
        */
        void addEdge(int src, int dest, int weight = 1);

        /**
         * @brief Removes an undirected edge between two vertices.
         *
         * Removes the edge from `src` to `dest` and from `dest` to `src`.
         * If the edge does not exist, throws an exception.
         *
         * @param src Source vertex index.
         * @param dest Destination vertex index.
         * @throws std::string if the edge does not exist.
         */
        void removeEdge(int src, int dest);

        /**
         * @brief Prints the adjacency list of the graph to the standard output.
         *
         * For each vertex, prints all connected vertices and the corresponding edge weights.
         * The format is: Vertex i --> (neighbor, weight) -> ... -> nullptr
         */
        void printGraph();


        /**
         * @brief Returns the head of the adjacency list for a given vertex.
         *
         * @param vertex The index of the vertex whose neighbors are requested.
         * @return Pointer to the first Node in the adjacency list.
         */
        Node *getVertexList(int vertex);

        /**
         * @brief Adds a directed edge from one vertex to another.
         *
         * Adds an edge from `src` to `dest` with the specified weight.
         * Unlike `addEdge`, this function adds the edge in only one direction.
         * The weight parameter is optional and defaults to 1.
         *
         * @param src Source vertex index.
         * @param dest Destination vertex index.
         * @param weight Weight of the edge (default is 1).
         */
        void addDirectedEdge(int src, int dest, int weight = 1);

        /**
         * @brief Checks if an edge exists between two vertices.
         * Traverses the adjacency list of the source vertex and looks for a connection to the destination vertex.
         *
         * @param src Source vertex index.
         * @param dest Destination vertex index.
         * @return true if an edge exists between src and dest, false otherwise.
         */
        bool ValidEdge(int src, int dest);

        // get the number of Vertex the graph has
        int getNumOfVertex();
    };
}


#endif //GRAPH_HPP
