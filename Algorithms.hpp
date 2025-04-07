// Omri Sabag
// Mail - gunrhxcd2001@gmail.com
#ifndef ALGORITHMS_HPP
#define ALGORITHMS_HPP

#include "Graph.hpp"
#include "Queue.hpp"
#include "Stack.hpp"
#include "UnionFind.hpp"
#include "Edge.hpp"
#include "NodeData.hpp"

namespace graph {
    class Algorithms {
    private:
        bool *visited = nullptr;
        Queue *queue = nullptr;
        Stack *stack = nullptr;

    public:
        Algorithms();

        /**
         * @brief Destructor for the Algorithms class.
         *
         * Frees dynamically allocated memory used during algorithm execution,
         * including visited flags, queue, and stack.
         */
        ~Algorithms();


        /**
     * @brief Performs Breadth-First Search (BFS) traversal starting from a source vertex.
     *
     * Constructs a BFS tree/forest of the input graph starting from the specified source vertex.
     * The resulting graph contains the same number of vertices, but only edges that are traversed
     * during the BFS process. The resulting graph is directed and rooted at the source.
     *
     * @param g Reference to the undirected input graph.
     * @param src The source vertex from which the BFS traversal begins.
     * @return Graph A new directed graph representing the BFS traversal tree.
     *
     * @throws std::string if the source vertex is out of range.
     */
        Graph Bfs(Graph &g, int src);


        /**
         * @brief Performs Depth-First Search (DFS) traversal starting from a source vertex.
         *
         * Constructs a DFS tree/forest of the input graph starting from the specified source vertex.
         * The resulting graph contains the same number of vertices, but only edges that are traversed
         * during the DFS process. The resulting graph is directed and represents the DFS traversal path.
         *
         * @param g Reference to the undirected input graph.
         * @param src The source vertex from which the DFS traversal begins.
         * @return Graph A new directed graph representing the DFS traversal tree or forest.
         *
         * @throws std::string if the source vertex is out of range.
         */
        Graph Dfs(Graph &g, int src);


        /**
         * @brief Computes the shortest path tree from a given source vertex using Dijkstra's algorithm.
         *
         * Given a connected, undirected graph with non-negative edge weights, this function returns a
         * new graph representing the shortest path tree rooted at the specified source vertex.
         *
         * Internally, it uses an array of NodeData structs to keep track of:
         *  - `key`: current shortest distance estimate from the source.
         *  - `parent`: the vertex that leads to the current node in the shortest path.
         *  - `visited`: whether a node has already been finalized.
         *
         * These structures help build the shortest path tree incrementally by repeatedly choosing
         * the closest unvisited vertex.
         *
         * @param g Reference to the undirected input graph.
         * @param source The source vertex from which to compute shortest paths.
         * @return Graph A new undirected graph representing the shortest path tree.
         *
         * @throws std::string if the source vertex is out of bounds or the graph contains negative weights.
         */
        Graph Dijkstra(Graph &g, int source);

        /**
  * @brief Computes the Minimum Spanning Tree (MST) of a graph using Prim's algorithm.
  *
  * Constructs and returns a new undirected graph representing the MST of the given input graph.
  *
  * Internally uses an array of NodeData structs for each vertex, which helps in:
  *  - `key`: tracking the minimum edge weight connecting this vertex to the growing MST.
  *  - `parent`: the vertex that connected this node to the MST.
  *  - `visited`: whether the node has already been added to the MST.
  *
  * The algorithm grows the MST one vertex at a time, always choosing the lightest edge
  * that connects a new vertex to the existing tree.
  *
  * @param g Reference to the undirected, connected input graph.
  * @return Graph A new graph representing the MST of the input graph.
  */
        Graph Prim(Graph &g);

        /**
     * @brief Computes the Minimum Spanning Tree (MST) of a graph using Kruskal's algorithm.
     *
     * Returns a new undirected graph representing the MST of the given graph.
     * Kruskal's algorithm works by sorting all edges by weight and adding them one by one
     * to the MST, as long as they do not form a cycle.
     *
     * Internally uses:
     * - An array of Edge structs representing all edges in the graph.
     * - A Union-Find (Disjoint Set) data structure to detect and prevent cycles.
     *
     * @param g Reference to the undirected input graph.
     * @return Graph A new graph representing the MST of the input graph.
     */
        Graph Kruskal(Graph &g);

    private:
        /**
   * @brief Checks if the graph contains any negative-weight edges.
   *
   * Traverses the adjacency list of the graph and returns true if any edge
   * with a weight less than zero is found. This function is especially useful
   * for verifying if Dijkstra's algorithm is applicable, as it does not support
   * graphs with negative weights.
   *
   * @param g Reference to the input graph.
   * @return true if a negative-weight edge exists, false otherwise.
   */
        bool NegativeWeight(Graph &g);


        /**
     * @brief Sorts an array of edges in non-decreasing order of weight.
     *
     * Uses the Bubble Sort algorithm to arrange the edges by their weights.
     * This step is essential for Kruskal's algorithm, which processes edges
     * in increasing order of weight.
     *
     * @param edgeArray Pointer to the array of Edge objects to sort.
     * @param num_of_edges The number of edges in the array.
     */
        void SortByWeight(Edge *edgeArray, int num_of_edges);


        /**
     * @brief Fills an array with all unique edges from the graph.
     *
     * Scans the adjacency list of the graph and adds each undirected edge once
     * to the provided array of Edge structures. Only edges where src < dest are added
     * to avoid duplication in undirected graphs.
     *
     * @param g Reference to the input undirected graph.
     * @param edgeArray Pointer to an array of Edge objects to be filled.
     */
        void EdgeListFill(Graph &g, Edge *edgeArray);


        /**
  * @brief Calculates the total number of undirected edges in the graph.
  *
  * Iterates through the adjacency list of each vertex and counts the number of connections (edges).
  * Since the graph is undirected, each edge appears twice (once from each vertex),
  * so the total count is divided by 2 to return the actual number of unique edges.
  *
  * @param g Reference to the input undirected graph.
  * @param num_of_edges Output parameter to store the number of unique edges in the graph.
  */
        void GetNumOfEdges(Graph &g, int &num_of_edges);

    };
} // namespace graph

#endif
