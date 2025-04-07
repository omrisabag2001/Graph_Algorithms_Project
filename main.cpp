// Omri Sabag
// Mail - gunrhxcd2001@gmail.com
#include "Graph.hpp"
#include "Algorithms.hpp"
#include <iostream>
using namespace std;
using namespace graph;

/**
 * @file main.cpp
 * @brief Demonstrates usage of the Graph and Algorithms classes with exception handling.
 *
 * This file creates example graphs, performs operations (add/remove edges), and runs
 * all implemented algorithms (BFS, DFS, Dijkstra, Prim, Kruskal). It also tests edge cases
 * like invalid inputs and negative weights.
 *
 */

int main() {
    // try to create graph with 0 vertexes
    try {
        Graph g_try(0);
    } catch (const std::string &e) {
        cout << e << endl;
    }

    Graph g_try(3);

    g_try.addEdge(0, 1, 2);
    // TRY to add similar edge into g_try
    try {
        g_try.addEdge(0, 1, 2);
    } catch (const std::string &e) {
        cout << e << endl;
    }

    g_try.removeEdge(0, 1);
    // TRY to remove edge that doesn't exist
    try {
        g_try.removeEdge(0, 1);
    } catch (const std::string &e) {
        cout << e << endl;
    }

    // TRY to add edge to vertex that doesn't exist (dest = 6, when graph has vertex 0,1,2)
    try {
        g_try.addEdge(0, 6);
    } catch (const std::string &e) {
        cout << e << endl;
    }

    // dijkstra algorithm does not support negative weights!
    try {
        Graph negative_Weight_Graph(3);
        negative_Weight_Graph.addEdge(0, 1, -1);
        negative_Weight_Graph.addEdge(0, 2, 2);
        Algorithms algo;
        Graph dijkstra1 = algo.Dijkstra(negative_Weight_Graph, 0);
    } catch (const std::string &e) {
        std::cout << e << std::endl;
    }


    /**
     * at the section below we have graph named 'original'
     * and make all the algorithem's we asked to do on this graph.
     **/

    Graph original(7);
    original.addEdge(0, 1, 2);
    original.addEdge(0, 2, 2);
    original.addEdge(1, 3, 1);
    original.addEdge(2, 3, 3);
    original.addEdge(3, 4, 0);
    original.addEdge(4, 5, 7);
    original.addEdge(3, 5, 7);

    cout << "Graph \"original\" print" << endl;
    original.printGraph();


    cout << endl;
    cout << endl;
    cout << "Prim on \"original\" graph:" << endl;
    Algorithms algo;
    Graph primMst = algo.Prim(original);
    primMst.printGraph();

    cout << endl;
    cout << endl;
    cout << "BFS on \"original\" graph" << endl;
    Graph bfs_tree = algo.Bfs(original, 0);
    bfs_tree.printGraph();

    cout << endl;
    cout << endl;
    cout << "DFS on \"original\" graph:" << endl;
    Graph dfs = algo.Dfs(original, 0);
    dfs.printGraph();

    cout << endl;
    cout << endl;


    cout << "Dijkstra on \"original\" graph:" << endl;
    Graph dijkstra = algo.Dijkstra(original, 0);
    dijkstra.printGraph();

    cout << endl;
    cout << endl;
    cout << "Kruskal on \"original\" graph:" << endl;
    Graph kruskal = algo.Kruskal(original);
    kruskal.printGraph();
    cout << endl;


    return 0;
}
