// Omri Sabag
// Mail - gunrhxcd2001@gmail.com
#include "UnionFind.hpp"

UnionFind::UnionFind(int n) {
    size = n;
    parent = new int[n];
    rank = new int[n];
    for (int i = 0; i < n; i++) {
        parent[i] = i;
        rank[i] = 0;
    }
}

int UnionFind::find(int x) {
    if (x != parent[x]) {
        parent[x] = find(parent[x]); // Path compression
    }
    return parent[x];
}

void UnionFind::unite(int x, int y) {
    int rootX = find(x);
    int rootY = find(y);

    if (rootX == rootY) return; // circle

    if (rank[rootX] < rank[rootY]) {
        parent[rootX] = rootY;
    } else if (rank[rootX] > rank[rootY]) {
        parent[rootY] = rootX;
    } else {
        parent[rootY] = rootX;
        rank[rootX]++;
    }
}

UnionFind::~UnionFind() {
    delete[] parent;
    delete[] rank;
}
