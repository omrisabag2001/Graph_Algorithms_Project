// Omri Sabag
// Mail - gunrhxcd2001@gmail.com
#ifndef UNIONFIND_HPP
#define UNIONFIND_HPP
#pragma once


/**
 * @brief Disjoint Set Union (Union-Find) data structure with path compression and union by rank.
 *
 * Used for detecting cycles and building Minimum Spanning Trees (like Kruskal's algorithm).
 */
class UnionFind {
private:
  int* parent;   //< Parent array for disjoint sets.
  int* rank;     //< Rank array used for union by rank optimization.
  int size;      //< Total number of elements.

public:
  /**
   * @brief Constructs a Union-Find structure with n elements.
   *
   * Initially, each element is its own parent (i.e., in its own set),
   * and all ranks are initialized to 0.
   *
   * @param n Number of elements in the structure.
   */
  UnionFind(int n);

  /**
   * @brief Destructor. Frees dynamically allocated memory.
   */
  ~UnionFind();

  /**
   * @brief Finds the root of the set that element x belongs to.
   *
   * Uses path compression to flatten the tree structure for faster future queries.
   *
   * @param x The element to find.
   * @return The root of the set containing x.
   */
  int find(int x);

  /**
   * @brief Unites the sets containing elements x and y.
   *
   * Uses union by rank to minimize tree height.
   *
   * @param x First element.
   * @param y Second element.
   */
  void unite(int x, int y);
};

#endif // UNIONFIND_HPP

