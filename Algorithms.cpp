// Omri Sabag
// Mail - gunrhxcd2001@gmail.com
#include "Algorithms.hpp"
#include <cstdint>
#include "Graph.hpp"
#include "Queue.hpp"
#include "Stack.hpp"
#include "Edge.hpp"
#include <iostream>
using namespace graph;

Algorithms::Algorithms() {
    visited = nullptr;
    queue = nullptr;
    stack = nullptr;
}

/**
 * @brief Destructor that cleans up internal memory used by the Algorithms object.
 *
 * Safely deletes any allocated arrays or helper structures used during BFS/DFS (like `visited`, `queue`, and `stack`).
 * Sets pointers to nullptr after deletion to avoid dangling references.
 */
Algorithms::~Algorithms() {
    if (visited != nullptr) {
        delete[] visited;
        visited = nullptr;
    }
    if (queue != nullptr) {
        delete queue;
        queue = nullptr;
    }
    if (stack != nullptr) {
        delete stack;
        stack = nullptr;
    }
}


/**
 * @brief Performs Breadth-First Search (BFS) on an undirected graph from a source vertex.
 *
 * This method constructs a BFS tree (as a directed graph) rooted at the given source vertex.
 * It explores the graph layer by layer, using a queue, and marks visited vertices to avoid
 * processing the same vertex more than once. Each visited vertex is added to the new graph
 * with a directed edge from the parent (source of discovery) to the child (discovered node).
 *
 * @param g The input undirected graph to traverse.
 * @param src The starting vertex for the BFS traversal.
 * @return A directed graph representing the BFS traversal tree.
 * @throws std::string if the source vertex index is invalid.
 */

Graph Algorithms::Bfs(Graph &g, int src) {

    if (src < 0 || src >= g.getNumOfVertex()) {
        throw std::string("src vertex out of range!: ");
    }

    Graph g1(g.getNumOfVertex());

    visited = new bool[g.getNumOfVertex()]();
    visited[src] = true;

    queue = new Queue(g.getNumOfVertex());

    queue->enqueue(src);

    while (!queue->isEmpty()) {
        int vertex = queue->dequeue();
        Node *current_Node = g.getVertexList(vertex);

        while (current_Node != nullptr) {
            int neighbor = current_Node->getVertex();
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                queue->enqueue(neighbor);
                g1.addDirectedEdge(vertex, neighbor, current_Node->getWeight());
            }
            current_Node = current_Node->getNext();
        }
    }
    delete[] visited;
    visited = nullptr;
    delete queue;
    queue = nullptr;

    return g1;
}

/**
 * @brief Performs Depth-First Search (DFS) on an undirected graph from a source vertex.
 *
 * This method builds a DFS tree or forest rooted at the given source. It uses an explicit
 * stack to simulate recursive behavior. Each visited vertex is marked and the corresponding
 * discovery edge is added as a directed edge in the result graph. In case the graph is not
 * connected, it continues scanning unvisited vertices to cover all connected components.
 *
 * @param g The input undirected graph to traverse.
 * @param src The starting vertex for the DFS traversal.
 * @return A directed graph representing the DFS traversal tree or forest.
 * @throws std::string if the source vertex index is invalid.
 */

Graph Algorithms::Dfs(Graph &g, int src) {

    if (src < 0 || src >= g.getNumOfVertex()) {
        throw std::string("src vertex out of range!: ");
    }

    Graph g1(g.getNumOfVertex());

    visited = new bool[g.getNumOfVertex()]();
    stack = new Stack(g.getNumOfVertex());

    for (int i = 0; i < g.getNumOfVertex(); i++) {
        int ind = (src + i) % g.getNumOfVertex();
        if (!visited[ind]) {
            stack->push(ind);
            visited[ind] = true;

            while (!stack->isEmpty()) {
                int current = stack->pop();

                Node *neighbor = g.getVertexList(current);
                while (neighbor != nullptr) {
                    int v = neighbor->getVertex();

                    if (!visited[v]) {
                        visited[v] = true;
                        g1.addDirectedEdge(current, v, neighbor->getWeight());

                        stack->push(current);
                        stack->push(v);
                        break;
                    }

                    neighbor = neighbor->getNext();
                }
            }
        }
    }

    delete[] visited;
    visited = nullptr;

    delete stack;
    stack = nullptr;

    return g1;
}


/**
 * @brief Implements Dijkstra's algorithm to compute shortest paths from a source vertex.
 *
 * The algorithm computes the shortest path from a single source to all other vertices in a
 * weighted undirected graph that does not contain negative weights. It uses a greedy strategy
 * by selecting the unvisited vertex with the smallest tentative distance at each step.
 *
 * A shortest path tree is constructed from the parent information and returned as a new graph.
 * The result graph contains only the edges that are part of the shortest paths from the source.
 *
 * @param g The input undirected graph (must not contain negative weights).
 * @param source The starting vertex for the shortest path computation.
 * @return An undirected graph representing the shortest path tree rooted at the source vertex.
 * @throws std::string if the source vertex is invalid or the graph contains negative weights.
 */

/**
 * @brief Implements Dijkstra's algorithm to compute shortest paths from a source vertex.
 *
 * The function constructs a shortest path tree using Dijkstra’s algorithm, which assumes
 * all edge weights are non-negative. It uses the following internal structures:
 *
 * 1. @b NodeData array:
 *    - Each element represents a vertex and stores:
 *        - `key`: current shortest known distance from the source.
 *        - `parent`: the vertex from which it was discovered.
 *        - `visited`: whether the shortest path to this vertex has been finalized.
 *    - This helps manage state for each vertex and allows efficient edge relaxation.
 *
 * 2. @b Graph shortestTree:
 *    - This is the output graph which will contain only the edges that are part of the
 *      shortest paths from the source vertex. It's constructed at the end using the parent info.
 *
 * 3. @b NegativeWeight check:
 *    - Ensures the graph doesn't have negative weights, since Dijkstra's algorithm
 *      does not support such graphs and can give incorrect results otherwise.
 *
 * The main loop iteratively selects the unvisited vertex with the smallest key value
 * (i.e., the closest tentative distance), marks it as visited, and updates its neighbors.
 * After building the parent relations, it reconstructs the shortest path tree using
 * original edge weights from the input graph.
 *
 * @param g The input undirected graph (must not contain negative weights).
 * @param source The starting vertex for the shortest path computation.
 * @return An undirected graph representing the shortest path tree rooted at the source vertex.
 * @throws std::string if the source vertex is invalid or the graph contains negative weights.
 */

Graph Algorithms::Dijkstra(Graph &g, int source) {
    if (source < 0 || source >= g.getNumOfVertex()) {
        throw std::string("src vertex out of range!: ");
    }
    if (NegativeWeight(g)) {
        throw std::string("graph have negative weights");
    }

    int V = g.getNumOfVertex();
    Graph shortestTree(V);

    NodeData *nodes = new NodeData[V];
    for (int i = 0; i < V; i++) {
        nodes[i].key = INT32_MAX;
        nodes[i].parent = -1;
        nodes[i].visited = false;
    }
    nodes[source].key = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = -1;
        int minDist = INT32_MAX;
        for (int i = 0; i < V; i++) {
            if (!nodes[i].visited && nodes[i].key < minDist) {
                minDist = nodes[i].key;
                u = i;
            }
        }

        if (u == -1) break;

        nodes[u].visited = true;

        Node *curr = g.getVertexList(u);
        while (curr != nullptr) {
            int v = curr->getVertex();
            int weight = curr->getWeight();

            if (!nodes[v].visited && nodes[u].key + weight < nodes[v].key) {
                nodes[v].key = nodes[u].key + weight;
                nodes[v].parent = u;
            }

            curr = curr->getNext();
        }
    }

    for (int i = 0; i < V; i++) {
        if (nodes[i].parent != -1) {
            int from = nodes[i].parent;
            int to = i;
            Node *curr = g.getVertexList(from);
            while (curr != nullptr) {
                if (curr->getVertex() == to) {
                    shortestTree.addEdge(from, to, curr->getWeight());
                    break;
                }
                curr = curr->getNext();
            }
        }
    }

    delete[] nodes;
    return shortestTree;
}

/**
 * @brief Implements Prim's algorithm to compute a Minimum Spanning Tree (MST).
 *
 * This function builds the MST of a connected undirected graph using a greedy strategy.
 * It uses the following structures internally:
 *
 * 1. @b NodeData array:
 *    - Each vertex has a `key` field representing the minimum weight edge connecting it
 *      to the MST found so far (initialized to ∞).
 *    - `parent` tracks which node added it to the MST.
 *    - `visited` marks whether the vertex is already included in the MST.
 *
 * 2. @b mst (Graph):
 *    - This is the resulting graph which will include exactly V-1 edges connecting all
 *      the vertices with minimal total weight and no cycles.
 *
 * The algorithm starts from vertex 0 and at each step adds the minimum weight edge
 * that connects an unvisited vertex to the growing MST. The process continues until
 * all vertices are included.
 *
 * @param g The input undirected graph (must be connected).
 * @return An undirected graph representing the MST of the input graph.
 */


Graph Algorithms::Prim(Graph &g) {
    int V = g.getNumOfVertex();
    Graph mst(V);

    NodeData *nodes = new NodeData[V];
    for (int i = 0; i < V; i++) {
        nodes[i].key = INT32_MAX;
        nodes[i].parent = -1;
        nodes[i].visited = false;
    }
    nodes[0].key = 0; // vertex 0 is the start point of this algorithm

    // mst must have V-1 edges!
    for (int count = 0; count < V - 1; count++) {
        int u = -1;
        int minKey = INT32_MAX;
        for (int i = 0; i < V; i++) {
            if (!nodes[i].visited && nodes[i].key < minKey) {
                minKey = nodes[i].key;
                u = i;
            }
        }
        if (u == -1) break;
        nodes[u].visited = true;
        Node *curr = g.getVertexList(u);
        while (curr != nullptr) {
            int v = curr->getVertex();
            int weight = curr->getWeight();

            if (!nodes[v].visited && weight < nodes[v].key) {
                nodes[v].key = weight;
                nodes[v].parent = u;
            }

            curr = curr->getNext();
        }
    }

    for (int i = 1; i < V; i++) {
        if (nodes[i].parent != -1) {
            mst.addEdge(i, nodes[i].parent, nodes[i].key);
        }
    }

    delete[] nodes;
    return mst;
}

/**
 * @brief Implements Kruskal's algorithm to compute the Minimum Spanning Tree (MST).
 *
 * This function constructs an MST by processing all the edges of the graph in order of increasing weight.
 * It uses the following structures:
 *
 * 1. @b edge_list (Edge[]):
 *    - An array containing all unique edges of the graph, each with source, destination, and weight.
 *    - It is filled using EdgeListFill() and then sorted by weight using SortByWeight().
 *
 * 2. @b UnionFind (Disjoint Set):
 *    - Used to track connected components and avoid cycles.
 *    - For each edge, if the source and destination vertices belong to different sets,
 *      the edge is added to the MST and the sets are merged.
 *
 * 3. @b g1 (Graph):
 *    - This is the resulting MST graph. It begins empty and grows as edges are added.
 *    - Only V-1 edges will be included for a graph with V vertices.
 *
 * The algorithm guarantees a valid MST as long as the input graph is connected and undirected.
 *
 * @param g The input undirected graph.
 * @return An undirected graph representing the MST of the input graph.
 */


Graph Algorithms::Kruskal(Graph &g) {
    Graph g1(g.getNumOfVertex());
    UnionFind uf(g.getNumOfVertex());
    int num_of_edges;
    GetNumOfEdges(g, num_of_edges);
    Edge edge_list[num_of_edges];
    EdgeListFill(g, edge_list);
    SortByWeight(edge_list, num_of_edges);

    int current_edge = 0;
    while (current_edge < num_of_edges) {
        Edge edge = edge_list[current_edge++];

        int src = uf.find(edge.src);
        int dest = uf.find(edge.dest);
        if (src != dest) {
            uf.unite(src, dest);
            g1.addEdge(src, dest, edge.weight);
        }
    }
    return g1;
}

/**
 * @brief Counts the number of unique edges in an undirected graph.
 *
 * This function scans the entire adjacency list of the graph and counts each connection (edge).
 * Since each undirected edge is stored twice in the adjacency list (once for each vertex),
 * the total count is divided by 2 to avoid double-counting.
 *
 * Internal structure used:
 * - @b adjacency list: retrieved via g.getVertexList(vertex), allows traversal of neighbors.
 *
 * This function is primarily used in Kruskal's algorithm to allocate the correct size
 * for the edge array.
 *
 * @param g The input undirected graph.
 * @param num_of_edges Reference to an integer that will be updated with the edge count.
 */

void Algorithms::GetNumOfEdges(Graph &g, int &num_of_edges) {
    num_of_edges = 0;
    for (int src_edge = 0; src_edge < g.getNumOfVertex(); src_edge++) {
        Node *current_node_list = g.getVertexList(src_edge);
        while (current_node_list != nullptr) {
            num_of_edges++;
            current_node_list = current_node_list->getNext();
        }
    }
    num_of_edges = num_of_edges / 2;
}

/**
 * @brief Populates an array with the unique edges of an undirected graph.
 *
 * This function iterates through the adjacency list of each vertex and extracts
 * each edge exactly once into a flat array (of type Edge) to be used in algorithms
 * like Kruskal's MST algorithm.
 *
 * Key internal logic:
 * - The condition `if (src < dest)` ensures that each undirected edge is stored only once,
 *   even though it appears twice in the adjacency list (once per direction).
 * - Each edge includes its source, destination, and weight.
 *
 * @param g The input undirected graph.
 * @param edgeArray A pointer to a preallocated array of Edge objects. The array must be
 *                  large enough to hold all unique edges (typically num_of_edges).
 */


void Algorithms::EdgeListFill(Graph &g, Edge *edgeArray) {
    int index = 0;
    int V = g.getNumOfVertex();

    for (int src = 0; src < V; src++) {
        Node *curr = g.getVertexList(src);
        while (curr != nullptr) {
            int dest = curr->getVertex();
            int weight = curr->getWeight();

            if (src < dest) {
                edgeArray[index++] = {src, dest, weight};
            }

            curr = curr->getNext();
        }
    }
}
/**
 * @brief Sorts edges by weight using the Bubble Sort algorithm.
 *
 * This function rearranges the given array of Edge objects in ascending
 * order of their weight field. It is used as part of Kruskal’s algorithm
 * to ensure that edges are processed from lightest to heaviest.
 *
 * Internal logic:
 * - Bubble Sort compares adjacent elements and swaps them if they are out of order.
 * - Though inefficient for large datasets (O(n^2)), it's simple and works for small graphs.
 *
 * @param edgeArray The array of Edge objects to sort.
 * @param num_of_edges The total number of edges in the array.
 */

void Algorithms::SortByWeight(Edge *edgeArray, int num_of_edges) {
    for (int i = 0; i < num_of_edges - 1; i++) {
        for (int j = 0; j < num_of_edges - i - 1; j++) {
            if (edgeArray[j].weight > edgeArray[j + 1].weight) {
                Edge temp = edgeArray[j];
                edgeArray[j] = edgeArray[j + 1];
                edgeArray[j + 1] = temp;
            }
        }
    }
}
/**
 * @brief Scans the graph for negative-weight edges.
 *
 * Iterates through all vertices and their adjacency lists to check if any
 * edge has a negative weight. This check is critical before running algorithms
 * like Dijkstra, which assume all weights are non-negative.
 *
 * Internal usage:
 * - Retrieves each vertex's neighbor list using g.getVertexList(i).
 * - For each neighbor (Node), checks the result of getWeight().
 *
 * @param g The input graph (undirected).
 * @return true if a negative edge weight is found, otherwise false.
 */


bool Algorithms::NegativeWeight(Graph &g) {
    int V = g.getNumOfVertex();
    for (int i = 0; i < V; i++) {
        Node *current = g.getVertexList(i);
        while (current != nullptr) {
            if (current->getWeight() < 0) {
                return true;
            }
            current = current->getNext();
        }
    }
    return false;
}
