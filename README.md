# Dynamic Transit Routing Simulator

A self-contained C++17 system that models a regional public-transport network.
It calculates optimal transit routes, caches frequent queries, minimises infrastructure cost, and provides instant station search — all from a single binary with no external dependencies.

---

## What It Does

The simulator brings four classic computer-science constructs together into one coherent pipeline:

| Module | Data Structure / Algorithm | Real-world analogy |
|---|---|---|
| **Graph Routing** | Adjacency List + Dijkstra's (min-heap) | "What is the fastest route from A to B?" |
| **Infrastructure Optimisation** | Kruskal's + DSU (Union-Find) | "What is the minimum set of roads needed to keep all hubs connected?" |
| **Query Caching** | LRU Cache (doubly-linked list + hash map) | "Popular peak-hour routes are served in O(1) — no redundant computation" |
| **Station Search** | Trie (prefix tree) | "Instant autocomplete while a user types a station name" |

The network itself is **20 transit hubs** and **30 weighted connections**, fully hard-coded in `NetworkConstants.h` — no CSVs, no file I/O, no external datasets.

---

## Complexity at a Glance

| Operation | Time Complexity |
|---|---|
| Shortest path (Dijkstra) | O((V + E) log V) |
| MST construction (Kruskal) | O(E log E) |
| Cache get / put | O(1) amortised |
| Trie insert / autocomplete | O(L) — L = prefix length |
| DSU find / union | O(α(V)) ≈ O(1) practical |

---

## Project Structure

```
Transit Routing Simulator/
│
├── main.cpp              # Entry point — wires all modules, prints results
├── TransitGraph.h        # Graph, Dijkstra, Kruskal, DSU declarations
├── TransitGraph.cpp      # Full algorithm implementations
├── RouteCache.h          # Header-only LRU Cache (list + unordered_map)
├── StationDirectory.h    # Header-only Trie for station autocomplete
├── NetworkConstants.h    # Hard-coded hub names and edge weights (inline C++17)
└── Makefile              # Optional convenience build target
```

---

## How It Works — Step by Step

### 1. Network Initialisation
`main.cpp` reads the 20 hub names and 30 edges from `NetworkConstants.h` and builds:
- a `TransitGraph` (adjacency list)
- a `StationDirectory` (Trie — every hub name is inserted)
- a `RouteCache` (LRU cache with configurable capacity)

### 2. Route Queries — Dijkstra + LRU Cache
A `queryRoute()` call first checks the LRU cache by key (`"srcId->dstId"`).
- **Cache hit** → returns the stored `RouteResult` in O(1); no graph traversal.
- **Cache miss** → runs Dijkstra's algorithm, stores the result, then returns it.

**Pass 1 (cold cache):** five unique routes are queried — Dijkstra runs for each.  
**Pass 2 (warm cache):** two of those routes are queried again — both are O(1) cache hits.  
**6th unique query:** triggers LRU eviction of the least-recently-used entry before inserting.

### 3. MST — Kruskal's Algorithm
`computeMST()` sorts all 30 edges by weight and greedily adds the cheapest edge whose endpoints are in different DSU components. The result is the minimum set of 19 connections required to keep the entire 20-hub network linked — representing minimum infrastructure maintenance cost.

### 4. Autocomplete — Trie
`directory->autocomplete(prefix)` walks the Trie to the end of the prefix, then DFS-collects every station name rooted there. Results are returned in O(L + K) time, where K is the number of matches.

---

## Sample Output

```
============================================================
    DYNAMIC TRANSIT ROUTING SIMULATOR
    C++17 | Dijkstra . Kruskal . LRU Cache . Trie
============================================================

============================================================
  SECTION A : SHORTEST PATH QUERIES
============================================================

  [Pass 1 - Cold cache: Dijkstra executes for each query]
  ------------------------------------------------------------
  Central Station -> Bayside Ferry
  Travel time : 32 min
  Path        : Central Station -> Riverside Junction -> Harbour Front -> Bayside Ferry
  ------------------------------------------------------------
  Airport Terminal -> Medical Centre
  Travel time : 25 min
  Path        : Airport Terminal -> University Campus -> Medical Centre
  ------------------------------------------------------------
  ...

  [Pass 2 - Warm cache: O(1) hits, no Dijkstra]
  ------------------------------------------------------------
  Central Station -> Bayside Ferry
  Travel time : 32 min  [CACHE HIT]
  ...

============================================================
  SECTION B : LRU CACHE DIAGNOSTICS
============================================================

  Capacity     : 5 slots
  Occupancy    : 5 slots
  Total hits   : 2
  Total inserts: 6

  Cache contents (MRU -> LRU):
    [1] key=5->16
    [2] key=1->9
    [3] key=0->18
    [4] key=6->12
    [5] key=3->15

============================================================
  SECTION C : MINIMUM SPANNING TREE (Kruskal's)
============================================================

  Minimum infrastructure cost: 161 min-units
  MST edges (19 connections):

  From                    To                      Weight
  ------------------------------------------------------------
  Old Town Square         Market District         4 min
  University Campus       Medical Centre          5 min
  Central Station         Old Town Square         6 min
  Southfield Stop         Medical Centre          7 min
  Central Station         Riverside Junction      8 min
  ...

============================================================
  SECTION D : STATION AUTOCOMPLETE (Trie)
============================================================

  Query prefix: "S"
    -> [ID  5]  Southfield Stop
    -> [ID 14]  Stadium Complex
    -> [ID 19]  Suburbia Loop

  Query prefix: "Tech"
    -> [ID 10]  Tech Park

  Query prefix: "X"
  No stations found.
```

---

## Prerequisites

| Tool | Minimum Version | Notes |
|---|---|---|
| C++ Compiler | **C++17** required | GCC 9+, Clang 10+, or MSVC 2019+ |

> **Windows users**: The system MinGW may be outdated. Install a modern toolchain via **MSYS2** (see below) or use **Visual Studio 2019+**.

---

## How to Build & Run

### Option A — Linux / macOS / WSL

```bash
git clone https://github.com/<your-username>/transit-routing-simulator.git
cd transit-routing-simulator

# Using Makefile
make && ./transit_sim

# Or directly
g++ -std=c++17 -O2 -Wall main.cpp TransitGraph.cpp -o transit_sim
./transit_sim
```

### Option B — Windows (MSYS2 / MinGW-w64)

Install a modern GCC via MSYS2 (one-time setup):

```powershell
# 1. Install MSYS2 from https://www.msys2.org/
# 2. In the MSYS2 terminal, run:
pacman -S mingw-w64-x86_64-gcc

# 3. Add C:\msys64\mingw64\bin to your system PATH, then in PowerShell:
git clone https://github.com/<your-username>/transit-routing-simulator.git
cd "transit-routing-simulator"
g++ -std=c++17 -O2 -Wall main.cpp TransitGraph.cpp -o transit_sim.exe
./transit_sim.exe
```

### Option C — Windows (MSVC — Visual Studio Developer Prompt)

```cmd
git clone https://github.com/shaurya01pratap/Transit-Routing-Simulator.git
cd transit-routing-simulator
cl /std:c++17 /O2 /W3 main.cpp TransitGraph.cpp /Fe:transit_sim.exe
transit_sim.exe
```

### Option D — Makefile (any platform)

```bash
make        # builds transit_sim (or transit_sim.exe on Windows)
make clean  # removes the binary
```

> **No CMake. No package manager. No third-party libraries.**  
> Two source files. One command. Done.

---

## Configuration

All network data lives in `NetworkConstants.h`. You can:

- **Add hubs** — append to `HUB_NAMES`.
- **Add connections** — append an `EdgeDef{u, v, weight}` to `EDGES`.
- **Change cache size** — adjust `LRU_CACHE_CAPACITY`.

No other file needs to change.

---

## Design Decisions

**Why Dijkstra and not A\*?**  
A\* needs a spatial heuristic (e.g. straight-line GPS distance). Dijkstra guarantees the optimal path on any non-negative weighted graph without external geodata, keeping the project fully self-contained.

**Why an LRU Cache?**  
Real transit queries follow a Pareto distribution — peak-hour commuter routes between major hubs dominate traffic. Caching those specific origin-destination pairs eliminates repeated O((V+E) log V) traversals, reducing average query cost to O(1).

**Why a Trie over `std::unordered_map`?**  
`unordered_map` is O(1) only for exact-match lookups. Users rarely type full station names. A Trie gives O(L) prefix search and naturally enumerates all completions, which a hash map cannot do efficiently.

**Why Kruskal's over Prim's?**  
Kruskal's is edge-centric and pairs naturally with the DSU, making the code concise and the MST semantics explicit — each accepted edge visibly connects two previously isolated subgraphs.

**Memory safety**  
The project uses `std::unique_ptr` throughout (`TrieNode` children, graph/cache/directory in `main`). No raw `new` or `delete` appears anywhere in the codebase.

---

## CV / Interview Talking Points

- Engineered a Dynamic Transit Routing Simulator in C++17, computing shortest paths across 20 synthetic transport nodes via Dijkstra's algorithm at O((V+E) log V) routing latency.
- Architected a custom LRU Cache (doubly-linked list + hash map) to serve high-frequency origin-destination queries in O(1), eliminating redundant Dijkstra traversals on warm paths.
- Implemented an in-memory Prefix Trie for station autocomplete, reducing string matching from O(N) linear scan to O(L) prefix lookup.
- Modelled minimum infrastructure expansion cost by computing a Minimum Spanning Tree via Kruskal's algorithm and Disjoint Set Union with path compression and union-by-rank.
- Enforced strict memory safety by exclusively using `std::unique_ptr`, with zero raw heap allocations across the entire codebase.

---

## License

MIT — free to use, fork, and extend.
