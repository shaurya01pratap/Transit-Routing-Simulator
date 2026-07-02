#pragma once
#include <optional>
#include <vector>
#include <string>
#include "RouteCache.h"

// ─────────────────────────────────────────────────────────────────────────────
//  TransitGraph.h
//  Declares the graph (adjacency list), Dijkstra's algorithm, and
//  Kruskal's MST with a Disjoint Set Union (DSU).
//  Requires C++17.
// ─────────────────────────────────────────────────────────────────────────────

// ── Edge stored in adjacency list ─────────────────────────────────────────────
struct AdjEdge {
    int to;
    int weight; // travel time in minutes
};

// ── Raw edge used for Kruskal's sort ─────────────────────────────────────────
struct RawEdge {
    int u, v, weight;
    bool operator<(const RawEdge& o) const { return weight < o.weight; }
};

// ── Disjoint Set Union (Union-Find with path compression + rank) ───────────────
class DSU {
public:
    explicit DSU(int n);
    int  find(int x);
    bool unite(int x, int y); // returns false if already in same set

private:
    std::vector<int> parent_, rank_;
};

// ── Main graph class ──────────────────────────────────────────────────────────
class TransitGraph {
public:
    explicit TransitGraph(int numHubs);

    // Add an undirected, weighted connection.
    void addEdge(int u, int v, int weight);

    // Dijkstra's algorithm — returns RouteResult or nullopt if unreachable.
    // Complexity: O((V + E) log V) via min-heap.
    std::optional<RouteResult> shortestPath(int src, int dst) const;

    // Kruskal's MST — returns list of MST edges and total weight.
    // Complexity: O(E log E) for sorting.
    struct MSTResult {
        std::vector<RawEdge> edges;
        int totalWeight = 0;
    };
    MSTResult computeMST() const;

    int numHubs() const { return static_cast<int>(adj_.size()); }

private:
    std::vector<std::vector<AdjEdge>> adj_;
    std::vector<RawEdge>              rawEdges_; // kept for Kruskal's
};
