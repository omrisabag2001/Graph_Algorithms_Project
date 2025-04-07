// Omri Sabag
// Mail - gunrhxcd2001@gmail.com
#ifndef NODE_H
#define NODE_H
#pragma once


/**
 * @brief A node representing an edge in the adjacency list of a graph.
 *
 * Each Node instance stores the destination vertex, the edge weight,
 * and a pointer to the next node in the list.
 */
class Node {
private:
    int vertex; ///< Index of the adjacent vertex.
    int weight; ///< Weight of the edge.
    Node * next; ///< Pointer to the next node in the list.

public:
    /**
     * @brief Constructs a new Node object.
     *
     * @param vertex The destination vertex.
     * @param weight The weight of the edge (default is 1).
     * @param next Pointer to the next node (default is nullptr).
     */
    Node(int vertex, int weight = 1, Node * next = nullptr);

    /**
     * @brief Returns the vertex index stored in the node.
     * @return Vertex index.
     */
    int getVertex();

    /**
     * @brief Returns the weight of the edge.
     * @return Edge weight.
     */
    int getWeight();

    /**
     * @brief Returns a pointer to the next node.
     * @return Pointer to the next Node.
     */
    Node * getNext();

    /**
     * @brief Sets the pointer to the next node.
     * @param next Pointer to the next Node.
     */
    void setNext(Node *next);

    /**
     * @brief Sets the vertex index of the node.
     * @param vertex The new vertex index.
     */
    void setVertex(int vertex);

    /**
     * @brief Sets the weight of the edge.
     * @param weight The new weight value.
     */
    void setWeight(int weight);
};


#endif //NODE_H
