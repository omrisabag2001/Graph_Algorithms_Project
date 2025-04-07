// Omri Sabag
// Mail - gunrhxcd2001@gmail.com

#ifndef NODEDATA_HPP
#define NODEDATA_HPP

/**
 * @brief Stores metadata for graph algorithms (e.g., Dijkstra, Prim).
 */
struct NodeData {
    int key;      //< Minimum cost to reach this node.
    int parent;   //< Previous node in the path/tree.
    bool visited; //< Whether the node has been visited.
};

#endif // NODEDATA_HPP
