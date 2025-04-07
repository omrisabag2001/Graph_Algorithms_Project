## 🧑‍💻 Author

- **Omri Sabag**
- Main - gunrhxcd2001@gmail.com

---
# 📘 Graph Algorithms Project

This project implements a set of classic graph algorithms using C++ without relying on the STL. The graph is represented using an adjacency list implemented via custom `Node` structures. The goal is to perform operations such as BFS, DFS, Dijkstra, Prim, and Kruskal on undirected graphs.

---

## 📂 Project Structure

The project is modular and divided into multiple files and classes:

### Core Classes:
- **Graph** (`Graph.hpp`, `Graph.cpp`)  
  Represents the undirected graph using an adjacency list. Provides methods to add/remove edges, print the graph, and access neighbors.

- **Node** (`Node.hpp`, `Node.cpp`)  
  A basic unit in the adjacency list. Holds the destination vertex, edge weight, and a pointer to the next neighbor.

- **Edge** (`Edge.hpp`)  
  Represents a graph edge with source, destination, and weight. Mainly used in Kruskal's algorithm.

- **NodeData** (`NodeData.hpp`)  
  Struct used in algorithms like Dijkstra and Prim to store metadata per vertex (key, parent, visited).

- **Algorithms** (`Algorithms.hpp`, `Algorithms.cpp`)  
  Contains all algorithmic implementations: BFS, DFS, Dijkstra, Prim, Kruskal, and helper methods.

- **UnionFind** (`UnionFind.hpp`, `UnionFind.cpp`)  
  Implements the Disjoint Set Union (DSU) structure with path compression and union by rank. Used in Kruskal’s algorithm.

- **Queue / Stack** (`Queue.hpp/cpp`, `Stack.hpp/cpp`)  
  Custom implementations of queue and stack used in BFS and DFS respectively.

---

## 🧠 Algorithms Implemented

| Algorithm  | File(s)       | Description |
|------------|---------------|-------------|
| BFS        | `Algorithms.cpp` | Builds BFS tree using a queue |
| DFS        | `Algorithms.cpp` | Builds DFS tree using an explicit stack |
| Dijkstra   | `Algorithms.cpp` | Computes shortest path tree from source |
| Prim       | `Algorithms.cpp` | Computes MST by expanding tree vertex-by-vertex |
| Kruskal    | `Algorithms.cpp` | Computes MST using sorted edge list and DSU |
| Helpers    | `Algorithms.cpp` | `GetNumOfEdges`, `EdgeListFill`, `SortByWeight`, `NegativeWeight` |

---

## 🧪 Testing

- Testing is handled using `doctest` in the `test.cpp` file.
- Includes unit tests for Graph operations, Queue, Stack, Union-Find, and all algorithms.

---

# 📘 Graph Algorithms Documentation

This document contains detailed explanations and documentation for all the functions implemented
as part of the `Algorithms` class for graph operations. Each function includes purpose, parameters,
and descriptions of the internal data structures used.

---

##  Bfs

```cpp
/**
 * @brief Performs Breadth-First Search (BFS) traversal starting from a source vertex.
 *
 * Constructs a BFS tree/forest of the input graph starting from the specified source vertex.
 * The resulting graph contains the same number of vertices, but only edges that are traversed
 * during the BFS process. The resulting graph is directed and rooted at the source.
 *
 * Internally uses:
 * - A `visited` array of booleans to track which vertices were visited.
 * - A `Queue` to perform the BFS level-order traversal.
 * - A new `Graph` to store the resulting traversal tree.
 *
 * @param g Reference to the undirected input graph.
 * @param src The source vertex from which the BFS traversal begins.
 * @return Graph A new directed graph representing the BFS traversal tree.
 *
 * @throws std::string if the source vertex is out of range.
 */
```

---

##  Dfs

```cpp
/**
 * @brief Performs Depth-First Search (DFS) traversal starting from a source vertex.
 *
 * Constructs a DFS tree/forest of the input graph starting from the specified source vertex.
 * The resulting graph contains the same number of vertices, but only edges that are traversed
 * during the DFS process. The resulting graph is directed and represents the DFS traversal path.
 *
 * Internally uses:
 * - A `visited` array to track visited nodes.
 * - A `Stack` to simulate recursive DFS behavior explicitly.
 * - A new `Graph` to store the DFS traversal tree or forest.
 *
 * @param g Reference to the undirected input graph.
 * @param src The source vertex from which the DFS traversal begins.
 * @return Graph A new directed graph representing the DFS traversal tree or forest.
 *
 * @throws std::string if the source vertex is out of range.
 */
```

---

##  Dijkstra

```cpp
/**
 * @brief Computes the shortest path tree from a given source vertex using Dijkstra's algorithm.
 *
 * Constructs a shortest path tree for graphs with non-negative edge weights.
 * 
 * Internally uses:
 * - A `NodeData` array to store `key` (shortest distance), `parent` (predecessor), and `visited`.
 * - A new `Graph` to store the resulting shortest path tree.
 * - A check via `NegativeWeight()` to ensure input graph is valid.
 *
 * @param g The input undirected graph.
 * @param source The source vertex.
 * @return A new graph representing the shortest path tree.
 * @throws std::string if source is out of range or graph has negative weights.
 */
```

---

##  Prim

```cpp
/**
 * @brief Computes the Minimum Spanning Tree (MST) of a graph using Prim's algorithm.
 *
 * Builds the MST by growing it one vertex at a time, always choosing the lowest weight edge
 * that connects a new vertex to the growing tree.
 *
 * Internally uses:
 * - A `NodeData` array to track `key`, `parent`, and `visited` status.
 * - A new `Graph` to build and return the MST.
 *
 * @param g The input undirected graph.
 * @return Graph representing the MST.
 */
```

---

##  Kruskal

```cpp
/**
 * @brief Computes the Minimum Spanning Tree (MST) using Kruskal's algorithm.
 *
 * Sorts all edges and adds the lowest ones while avoiding cycles using Union-Find.
 *
 * Internally uses:
 * - An `Edge` array filled by `EdgeListFill()`.
 * - A `UnionFind` data structure to manage connected components.
 * - A new `Graph` to hold the MST result.
 *
 * @param g Input graph.
 * @return Graph representing the MST.
 */
```

---

##  GetNumOfEdges

```cpp
/**
 * @brief Calculates the total number of undirected edges in the graph.
 *
 * Traverses adjacency lists and counts every connection. Since each edge is stored
 * twice (once per direction), divides the count by 2.
 *
 * @param g Input graph.
 * @param num_of_edges Output: total number of unique edges.
 */
```

---

##  EdgeListFill

```cpp
/**
 * @brief Fills an array with all unique edges from the graph.
 *
 * Extracts each edge once (using condition src < dest) to prevent duplication.
 *
 * @param g Input graph.
 * @param edgeArray Pre-allocated array to hold the unique edges.
 */
```

---

##  SortByWeight

```cpp
/**
 * @brief Sorts an array of edges in ascending order of weight.
 *
 * Uses Bubble Sort to arrange the `Edge` array.
 *
 * @param edgeArray Array of Edge structs.
 * @param num_of_edges Number of edges in the array.
 */
```

---

##  NegativeWeight

```cpp
/**
 * @brief Checks if the graph contains any negative-weight edges.
 *
 * Iterates through adjacency lists to find any edge with a weight < 0.
 *
 * @param g Input graph.
 * @return true if a negative edge is found, false otherwise.
 */
```



