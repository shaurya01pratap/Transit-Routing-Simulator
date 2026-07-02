#include "TransitGraph.h"
#include <queue>
#include <algorithm>
#include <limits>

// ─────────────────────────────────────────────────────────────────────────────
//  TransitGraph.cpp
//  Implements adjacency-list graph, Dijkstra's algorithm, and Kruskal's MST.
// ─────────────────────────────────────────────────────────────────────────────

// ════════════════════════════════════════════════════════════════════════════
//  DSU — Disjoint Set Union
// ════════════════════════════════════════════════════════════════════════════

DSU::DSU(int n) : parent_(n), rank_(n, 0) {
    for (int i = 0; i < n; ++i) parent_[i] = i;
}

int DSU::find(int x) {
    // Path compression — flattens the tree on every lookup.
    if (parent_[x] != x) parent_[x] = find(parent_[x]);
    return parent_[x];
}

bool DSU::unite(int x, int y) {
    int rx = find(x), ry = find(y);
    if (rx == ry) return false; // already connected — adding would form a cycle

    // Union by rank — attach smaller tree under taller tree.
    if (rank_[rx] < rank_[ry]) std::swap(rx, ry);
    parent_[ry] = rx;
    if (rank_[rx] == rank_[ry]) ++rank_[rx];
    return true;
}

// ════════════════════════════════════════════════════════════════════════════
//  TransitGraph
// ════════════════════════════════════════════════════════════════════════════

TransitGraph::TransitGraph(int numHubs)
    : adj_(numHubs) {}

void TransitGraph::addEdge(int u, int v, int weight) {
    adj_[u].push_back({v, weight});
    adj_[v].push_back({u, weight});
    rawEdges_.push_back({u, v, weight});
}

// ── Dijkstra's Algorithm ──────────────────────────────────────────────────────
// Uses a min-heap (priority_queue with greater<>) to always expand the
// currently known cheapest frontier node.
std::optional<RouteResult> TransitGraph::shortestPath(int src, int dst) const {
    const int V   = numHubs();
    const int INF = std::numeric_limits<int>::max();

    // dist[i] = best known travel time to hub i
    // prev[i] = predecessor hub on the shortest path (for reconstruction)
    std::vector<int> dist(V, INF);
    std::vector<int> prev(V, -1);

    // Min-heap: {distance, hubId}
    using PII = std::pair<int, int>;
    std::priority_queue<PII, std::vector<PII>, std::greater<PII>> pq;

    dist[src] = 0;
    pq.emplace(0, src);

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();

        // Stale entry — a shorter path was already processed.
        if (d > dist[u]) continue;
        if (u == dst)    break; // destination reached

        for (const AdjEdge& e : adj_[u]) {
            int nd = dist[u] + e.weight;
            if (nd < dist[e.to]) {
                dist[e.to] = nd;
                prev[e.to] = u;
                pq.emplace(nd, e.to);
            }
        }
    }

    if (dist[dst] == INF) return std::nullopt; // unreachable

    // Reconstruct the path by walking back through `prev`.
    std::vector<int> path;
    for (int at = dst; at != -1; at = prev[at])
        path.push_back(at);
    std::reverse(path.begin(), path.end());

    return RouteResult{dist[dst], std::move(path)};
}

// ── Kruskal's MST ─────────────────────────────────────────────────────────────
// Sort all edges by weight, then greedily add the cheapest edge that
// connects two previously disconnected components (via DSU).
TransitGraph::MSTResult TransitGraph::computeMST() const {
    MSTResult result;
    std::vector<RawEdge> sorted = rawEdges_;
    std::sort(sorted.begin(), sorted.end());

    DSU dsu(numHubs());
    for (const RawEdge& e : sorted) {
        if (dsu.unite(e.u, e.v)) {
            result.edges.push_back(e);
            result.totalWeight += e.weight;
            // MST of V nodes has exactly V-1 edges.
            if (static_cast<int>(result.edges.size()) == numHubs() - 1) break;
        }
    }
    return result;
}
