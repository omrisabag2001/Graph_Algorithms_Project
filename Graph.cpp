// Omri Sabag
// Mail - gunrhxcd2001@gmail.com
#include "Graph.hpp"
#include  <iostream>


using namespace std;
using namespace graph;

/**
 * @brief Constructs a graph with a specified number of vertices.
 *
 * This constructor allocates memory for an adjacency list array,
 * where each index corresponds to a vertex. All adjacency lists are
 * initialized to nullptr.
 *
 * @param numOfVertices Number of vertices in the graph.
 * @throws std::string if numOfVertices <= 0.
 */

Graph::Graph(int numOfVertices) {
    if (numOfVertices <= 0) { throw string("Number of vertices must be positive"); }
    this->vertexs = numOfVertices;
    adjacencyList = new Node *[vertexs];
    for (int i = 0; i < vertexs; i++) {
        adjacencyList[i] = nullptr;
    }
}

/**
 * @brief Destroys the Graph object and frees all associated memory.
 *
 * Iterates through each vertex's adjacency list and deletes all nodes.
 * Then deletes the array that holds the adjacency list pointers.
 * Prevents memory leaks upon object destruction.
 */
Graph::~Graph() {
    for (int i = 0; i < vertexs; ++i) {
        Node *curr = adjacencyList[i];
        while (curr != nullptr) {
            Node *temp = curr;
            curr = curr->getNext();
            delete temp;
        }
    }
    delete[] adjacencyList;
}

/**
 * @brief Adds an undirected edge between two vertices with a given weight.
 *
 * This method validates the vertex indices and ensures the edge doesn't already exist.
 * It then adds a new Node to both vertices’ adjacency lists to maintain symmetry for the undirected graph.
 *
 * @param src Source vertex index.
 * @param dest Destination vertex index.
 * @param weight Weight of the edge.
 * @throws std::string if the vertices are out of range or if the edge already exists.
 */
void Graph::addEdge(int src, int dest, int weight) {
    if ((src < 0 || src >= vertexs) || (dest < 0 || dest >= vertexs)) {
        throw string("src or dest vertex out of range!");
    }
    if (ValidEdge(src, dest)) {
        throw string("There is an edge already");
    }
    Node *newNode = new Node(dest, weight, adjacencyList[src]);
    adjacencyList[src] = newNode;

    newNode = new Node(src, weight, adjacencyList[dest]);
    adjacencyList[dest] = newNode;
}

/**
 * @brief Removes an undirected edge between two vertices.
 *
 * Traverses the adjacency lists of both `src` and `dest` to find and delete
 * the corresponding nodes. Since the graph is undirected, the edge must be
 * removed from both adjacency lists.
 *
 * If the edge is not found in `src`'s list, an exception is thrown.
 *
 * @param src Source vertex index.
 * @param dest Destination vertex index.
 * @throws std::string if the edge does not exist.
 */
void Graph::removeEdge(int src, int dest) {
    Node *current = adjacencyList[src];
    bool flag = true;
    Node *prev = nullptr;

    while (current != nullptr) {
        if (current->getVertex() == dest) {
            if (prev == nullptr) {
                adjacencyList[src] = current->getNext();
            } else {
                prev->setNext(current->getNext());
            }
            flag = false;
            delete current;
            break;
        }
        prev = current;
        current = current->getNext();
    }
    if (flag == true) {
        throw string("There is an edge not found");
    }


    // removes the other direction
    current = adjacencyList[dest];
    prev = nullptr;

    while (current != nullptr) {
        if (current->getVertex() == src) {
            if (prev == nullptr) {
                adjacencyList[dest] = current->getNext();
            } else {
                prev->setNext(current->getNext());
            }
            delete current;
            break;
        }
        prev = current;
        current = current->getNext();
    }
}

/**
 * @brief Adds a directed edge from one vertex to another.
 *
 * Creates a new node representing an edge from `src` to `dest` with the given weight,
 * and inserts it at the head of `src`'s adjacency list.
 * This function does not check for duplicates and does not add the reverse edge.
 *
 * @param src Source vertex index.
 * @param dest Destination vertex index.
 * @param weight Weight of the edge.
 */
void Graph::addDirectedEdge(int src, int dest, int weight) {
    if ((src < 0 || src >= vertexs) || (dest < 0 || dest >= vertexs)) {
        throw string("src or dest vertex out of range!");
    }
    if (ValidEdge(src, dest)) {
        throw string("There is an edge already");
    }

    Node *newNode = new Node(dest, weight, adjacencyList[src]);
    adjacencyList[src] = newNode;
}

/**
 * @brief Prints the adjacency list representation of the graph.
 *
 * Iterates through all vertices in the graph and prints their neighbors and edge weights.
 * This is useful for debugging and visualizing the structure of the graph.
 * Output format per line:
 * Vertex i --> (neighbor, weight: w) -> ... -> nullptr
 */
void Graph::printGraph() {
    for (int i = 0; i < vertexs; ++i) {
        std::cout << "Vertex " << i << " --> ";

        Node *temp = adjacencyList[i];

        while (temp != nullptr) {
            std::cout << "(" << temp->getVertex() << ", weight: " << temp->getWeight() << ") -> ";
            temp = temp->getNext();
        }

        std::cout << "nullptr" << std::endl;
    }
}


int Graph::getNumOfVertex() {
    return vertexs;
}

Node *Graph::getVertexList(int vertex) {
    return adjacencyList[vertex];
}

bool Graph::ValidEdge(int src, int dest) {
    Node *temp = adjacencyList[src];
    while (temp != nullptr) {
        if (temp->getVertex() == dest) {
            return true;
        }
        temp = temp->getNext();
    }
    return false;
}


