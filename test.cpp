// Omri Sabag
// Mail - gunrhxcd2001@gmail.com
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Graph.hpp"
#include "Algorithms.hpp"
#include "Queue.hpp"
#include "Stack.hpp"
#include "UnionFind.hpp"

using namespace graph;

// calc the total weights of a given graph using for MST test
int SumWeights(Graph &g) {
    int totalWeight = 0;
    int V = g.getNumOfVertex();

    for (int i = 0; i < V; i++) {
        Node *current = g.getVertexList(i);
        while (current != nullptr) {
            totalWeight += current->getWeight();
            current = current->getNext();
        }
    }

    return totalWeight / 2; // for NOT directed!
}


TEST_CASE("Graph: Add and Remove Edges") {
    Graph g(5);
    g.addEdge(0, 1, 3);
    g.addEdge(0, 2, 5);

    CHECK_THROWS(g.removeEdge(0, 4)); // edge doesn't exist
    CHECK_NOTHROW(g.removeEdge(0, 1)); // should remove successfully

    Node *list = g.getVertexList(0);
    bool hasTwo = false;
    while (list) {
        if (list->getVertex() == 2) hasTwo = true;
        list = list->getNext();
    }
    CHECK(hasTwo);
}

TEST_CASE("Graph: Directed edge is one-way") {
    Graph g(3);
    g.addDirectedEdge(0, 1, 2);

    Node *srcList = g.getVertexList(0);
    CHECK(srcList != nullptr);
    CHECK(srcList->getVertex() == 1);

    Node *destList = g.getVertexList(1);
    CHECK(destList == nullptr);
}


TEST_CASE("Queue: Enqueue and Dequeue") {
    Queue q(3);
    CHECK(q.isEmpty());

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    CHECK_THROWS(q.enqueue(40)); // should show "Queue is full"

    CHECK(q.dequeue() == 10);
    CHECK(q.dequeue() == 20);
    CHECK(q.dequeue() == 30);
    CHECK_THROWS(q.dequeue()); // should show "Queue is empty"
    CHECK(q.isEmpty());
}


TEST_CASE("Stack: Push and Pop") {
    Stack s(2);
    CHECK(s.isEmpty());

    s.push(5);
    s.push(10);

    CHECK_THROWS(s.push(15)); // should show "Stack is full"

    CHECK(s.pop() == 10);
    CHECK(s.pop() == 5);
    CHECK_THROWS(s.pop()); // should show "Stack is empty"
}


TEST_CASE("UnionFind: Union and Find") {
    UnionFind uf(5);
    uf.unite(0, 1);
    uf.unite(1, 2);

    CHECK(uf.find(0) == uf.find(2));
    CHECK(uf.find(3) != uf.find(0));

    uf.unite(2, 3);
    CHECK(uf.find(3) == uf.find(1));
}


TEST_CASE("Algorithms: BFS returns correct tree") {
    Graph g(5);
    g.addEdge(0, 1, 1);
    g.addEdge(0, 2, 1);
    g.addEdge(1, 3, 1);
    g.addEdge(2, 4, 1);

    Algorithms algo;
    Graph bfsTree = algo.Bfs(g, 0);

    CHECK(bfsTree.getVertexList(0) != nullptr);
    CHECK(bfsTree.getVertexList(1) != nullptr);
    CHECK(bfsTree.getVertexList(2) != nullptr);
}

TEST_CASE("Algorithms: Dijkstra on small graph") {
    Graph g(3);
    g.addEdge(0, 1, 1);
    g.addEdge(1, 2, 2);
    g.addEdge(0, 2, 4);

    Algorithms algo;
    Graph dijkstraTree = algo.Dijkstra(g, 0);

    Node *n = dijkstraTree.getVertexList(0);
    bool found1 = false;
    while (n) {
        if (n->getVertex() == 1) found1 = true;
        n = n->getNext();
    }
    CHECK(found1);
}

TEST_CASE("Algorithms: DFS builds correct tree structure") {
    Graph g(5);
    g.addEdge(0, 1, 1);
    g.addEdge(0, 2, 1);
    g.addEdge(2, 3, 1); //
    g.addEdge(4, 3, 1); // back edge check
    g.addEdge(2, 4, 1); // first neighbor with first visit!
    g.addEdge(0, 4, 1); // first neighbor visit


    Algorithms algo;
    Graph dfsTree = algo.Dfs(g, 0);
    bool cross_edge_flag = true;
    Node *cross_edge_check = dfsTree.getVertexList(4);
    while (cross_edge_check) {
        if (cross_edge_check->getVertex() == 3) cross_edge_flag = false;
        cross_edge_check = cross_edge_check->getNext();
    }
    CHECK(cross_edge_flag == true);
}

// checks there is no edge between 0,1,2 to 3 or 4
TEST_CASE("Algorithms: DFS build forest") {
    Graph g(5); // vertexs 0,1,2,3,4
    g.addEdge(0, 1);
    g.addEdge(1, 2);
    g.addEdge(0, 2);
    g.addEdge(3, 4);

    Algorithms algo;
    Graph forst = algo.Dfs(g, 0);
    bool flag = true;
    for (int i = 0; i <= 2; ++i) {
        Node *curr = forst.getVertexList(i);
        while (curr != nullptr) {
            if (curr->getVertex() == 3 || curr->getVertex() == 4) flag = false;
            curr = curr->getNext();
        }
    }
    CHECK(flag);
}


// checks the MST total weight is the minimum we can get
TEST_CASE("Algorithms: Prim MST weight using SumWeights") {
    Graph g(4);
    g.addEdge(0, 1, 10);
    g.addEdge(0, 2, 6);
    g.addEdge(0, 3, 5);
    g.addEdge(1, 3, 15);
    g.addEdge(2, 3, 4);

    Algorithms algo;
    Graph mst = algo.Prim(g);

    CHECK(SumWeights(mst) == 19);
}

// checks if the edges is |v|-1 (v is all the vertexes the graph has)
TEST_CASE("Algorithms: Kruskal returns MST") {
    Graph g(4);
    g.addEdge(0, 1, 10);
    g.addEdge(0, 2, 6);
    g.addEdge(0, 3, 5);
    g.addEdge(1, 3, 15);
    g.addEdge(2, 3, 4);

    Algorithms algo;
    Graph mst = algo.Kruskal(g);

    int edgeCount = 0;
    for (int i = 0; i < 4; ++i) {
        Node *curr = mst.getVertexList(i);
        while (curr != nullptr) {
            edgeCount++;
            curr = curr->getNext();
        }
    }

    CHECK(edgeCount / 2 == 3);
}
