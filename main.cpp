#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <memory>
#include <optional>

#include "NetworkConstants.h"
#include "TransitGraph.h"
#include "RouteCache.h"
#include "StationDirectory.h"

// ─────────────────────────────────────────────────────────────────────────────
//  main.cpp
//  Entry point — wires all modules together and demonstrates the system.
// ─────────────────────────────────────────────────────────────────────────────

// ── Pretty-print helpers ──────────────────────────────────────────────────────
static const std::string LINE_THIN(60, '-');
static const std::string LINE_BOLD(60, '=');

static void printHeader(const std::string& title) {
    std::cout << "\n" << LINE_BOLD << "\n";
    std::cout << "  " << title << "\n";
    std::cout << LINE_BOLD << "\n";
}

static void printRoute(int src, int dst,
                       const RouteResult& r,
                       const std::vector<std::string>& names,
                       bool fromCache) {
    std::cout << "  " << names[src] << " -> " << names[dst] << "\n";
    std::cout << "  Travel time : " << r.totalTime << " min";
    if (fromCache) std::cout << "  [CACHE HIT]";
    std::cout << "\n  Path        : ";
    for (int i = 0; i < static_cast<int>(r.path.size()); ++i) {
        if (i) std::cout << " -> ";
        std::cout << names[r.path[i]];
    }
    std::cout << "\n" << LINE_THIN << "\n";
}

// ── Route query helper — checks cache first, then runs Dijkstra ───────────────
static void queryRoute(int src, int dst,
                       const TransitGraph& graph,
                       RouteCache& cache,
                       const std::vector<std::string>& names) {
    const auto key = RouteCache::makeKey(src, dst);

    if (auto cached = cache.get(key)) {
        printRoute(src, dst, *cached, names, true);
        return;
    }

    auto result = graph.shortestPath(src, dst);
    if (!result) {
        std::cout << "  No path found: " << names[src]
                  << " -> " << names[dst] << "\n" << LINE_THIN << "\n";
        return;
    }

    cache.put(key, *result);
    printRoute(src, dst, *result, names, false);
}

// ─────────────────────────────────────────────────────────────────────────────
int main() {
    using namespace Network;

    std::cout << LINE_BOLD << "\n";
    std::cout << "    DYNAMIC TRANSIT ROUTING SIMULATOR\n";
    std::cout << "    C++17 | Dijkstra . Kruskal . LRU Cache . Trie\n";
    std::cout << LINE_BOLD << "\n";

    // ── 1. Build graph ────────────────────────────────────────────────────────
    auto graph = std::make_unique<TransitGraph>(NUM_HUBS);
    for (const auto& e : EDGES)
        graph->addEdge(e.u, e.v, e.weight);

    // ── 2. Build Trie ─────────────────────────────────────────────────────────
    auto directory = std::make_unique<StationDirectory>();
    for (int i = 0; i < NUM_HUBS; ++i)
        directory->insert(HUB_NAMES[i], i);

    // ── 3. Create LRU Cache ───────────────────────────────────────────────────
    auto cache = std::make_unique<RouteCache>(LRU_CACHE_CAPACITY);

    // ════════════════════════════════════════════════════════════════════════
    //  SECTION A — Route Queries (Dijkstra + LRU Cache demo)
    // ════════════════════════════════════════════════════════════════════════
    printHeader("SECTION A : SHORTEST PATH QUERIES");

    // Pass 1: all misses — Dijkstra runs, results inserted into cache.
    std::cout << "\n  [Pass 1 - Cold cache: Dijkstra executes for each query]\n"
              << LINE_THIN << "\n";
    queryRoute( 0, 18, *graph, *cache, HUB_NAMES); // Central Station    -> Bayside Ferry
    queryRoute( 1,  9, *graph, *cache, HUB_NAMES); // Airport Terminal   -> Medical Centre
    queryRoute( 3, 15, *graph, *cache, HUB_NAMES); // Northgate Hub      -> Lakeside Retreat
    queryRoute( 6, 12, *graph, *cache, HUB_NAMES); // Westend Terminal   -> Market District
    queryRoute(11, 13, *graph, *cache, HUB_NAMES); // Old Town Square    -> Industrial Zone

    // Pass 2: cache is warm — O(1) hits, no graph traversal.
    std::cout << "\n  [Pass 2 - Warm cache: O(1) hits, no Dijkstra]\n"
              << LINE_THIN << "\n";
    queryRoute( 0, 18, *graph, *cache, HUB_NAMES); // CACHE HIT
    queryRoute( 1,  9, *graph, *cache, HUB_NAMES); // CACHE HIT

    // 6th unique query triggers LRU eviction of the least-recently used entry.
    std::cout << "\n  [New query - triggers LRU eviction of oldest entry]\n"
              << LINE_THIN << "\n";
    queryRoute( 5, 16, *graph, *cache, HUB_NAMES); // Southfield Stop -> Hilltop Village

    // ════════════════════════════════════════════════════════════════════════
    //  SECTION B — LRU Cache State
    // ════════════════════════════════════════════════════════════════════════
    printHeader("SECTION B : LRU CACHE DIAGNOSTICS");
    std::cout << "\n  Capacity     : " << cache->capacity() << " slots\n";
    std::cout << "  Occupancy    : " << cache->size()     << " slots\n";
    std::cout << "  Total hits   : " << cache->hits()     << "\n";
    std::cout << "  Total inserts: " << cache->inserts()  << "\n";
    std::cout << "\n  Cache contents (MRU -> LRU):\n";
    int rank = 1;
    for (const auto& k : cache->snapshot())
        std::cout << "    [" << rank++ << "] key=" << k << "\n";

    // ════════════════════════════════════════════════════════════════════════
    //  SECTION C — MST via Kruskal's Algorithm
    // ════════════════════════════════════════════════════════════════════════
    printHeader("SECTION C : MINIMUM SPANNING TREE (Kruskal's)");
    auto mst = graph->computeMST();
    std::cout << "\n  Minimum infrastructure cost: " << mst.totalWeight << " min-units\n";
    std::cout << "  MST edges (" << mst.edges.size() << " connections):\n\n";
    std::cout << "  " << std::left
              << std::setw(24) << "From"
              << std::setw(24) << "To"
              << "Weight\n";
    std::cout << "  " << LINE_THIN << "\n";
    for (const RawEdge& e : mst.edges) {
        std::cout << "  " << std::setw(24) << HUB_NAMES[e.u]
                  << std::setw(24) << HUB_NAMES[e.v]
                  << e.weight << " min\n";
    }

    // ════════════════════════════════════════════════════════════════════════
    //  SECTION D — Trie Autocomplete
    // ════════════════════════════════════════════════════════════════════════
    printHeader("SECTION D : STATION AUTOCOMPLETE (Trie)");

    auto runSearch = [&](const std::string& prefix) {
        std::cout << "\n  Query prefix: \"" << prefix << "\"\n";
        auto matches = directory->autocomplete(prefix);
        if (matches.empty()) {
            std::cout << "  No stations found.\n";
        } else {
            for (const auto& [name, id] : matches)
                std::cout << "    -> [ID " << std::setw(2) << id << "]  " << name << "\n";
        }
    };

    runSearch("N");       // Northgate Hub
    runSearch("S");       // Southfield Stop, Stadium Complex, Suburbia Loop
    runSearch("Gr");      // Greenway Crossing
    runSearch("Tech");    // Tech Park
    runSearch("X");       // no match

    // ════════════════════════════════════════════════════════════════════════
    //  SECTION E — Network Summary
    // ════════════════════════════════════════════════════════════════════════
    printHeader("SECTION E : NETWORK SUMMARY");
    std::cout << "\n  Transit hubs       : " << NUM_HUBS              << "\n";
    std::cout << "  Direct connections : " << EDGES.size()           << "\n";
    std::cout << "  LRU Cache capacity : " << LRU_CACHE_CAPACITY     << " routes\n";
    std::cout << "  MST total cost     : " << mst.totalWeight        << " min-units\n";
    std::cout << "\n" << LINE_BOLD << "\n\n";

    return 0;
}
