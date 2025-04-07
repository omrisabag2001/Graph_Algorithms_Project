// Omri Sabag
// Mail - gunrhxcd2001@gmail.com
#ifndef EDGE_HPP
#define EDGE_HPP

/**
 * @brief A simple structure to represent an edge in a graph.
 *
 * Used in algorithms like Kruskal to store edge information including
 * the source vertex, destination vertex, and the edge weight.
 */
struct Edge {
    int src;     ///< The source vertex of the edge.
    int dest;    ///< The destination vertex of the edge.
    int weight;  ///< The weight of the edge.
};

#endif // EDGE_HPP
