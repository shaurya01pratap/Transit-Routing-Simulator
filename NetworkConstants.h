#pragma once
#include <string>
#include <vector>

// ─────────────────────────────────────────────────────────────────────────────
//  NetworkConstants.h
//  Self-contained transit network data — no external files required.
//  Requires C++17 (inline variables).
// ─────────────────────────────────────────────────────────────────────────────

namespace Network {

// ── Hub Catalogue ─────────────────────────────────────────────────────────────
// 20 transit hubs, indexed 0–19.
inline const std::vector<std::string> HUB_NAMES = {
    "Central Station",      // 0
    "Airport Terminal",     // 1
    "Riverside Junction",   // 2
    "Northgate Hub",        // 3
    "Eastbrook Depot",      // 4
    "Southfield Stop",      // 5
    "Westend Terminal",     // 6
    "Harbour Front",        // 7
    "University Campus",    // 8
    "Medical Centre",       // 9
    "Tech Park",            // 10
    "Old Town Square",      // 11
    "Market District",      // 12
    "Industrial Zone",      // 13
    "Stadium Complex",      // 14
    "Lakeside Retreat",     // 15
    "Hilltop Village",      // 16
    "Greenway Crossing",    // 17
    "Bayside Ferry",        // 18
    "Suburbia Loop"         // 19
};

// ── Edge Catalogue ────────────────────────────────────────────────────────────
// { fromId, toId, weight (travel time in minutes) }
struct EdgeDef { int u, v, weight; };

inline const std::vector<EdgeDef> EDGES = {
    // Core spine — Central Station connections
    { 0,  1,  18 },   // Central Station   ↔ Airport Terminal
    { 0,  2,   8 },   // Central Station   ↔ Riverside Junction
    { 0,  3,  12 },   // Central Station   ↔ Northgate Hub
    { 0, 11,   6 },   // Central Station   ↔ Old Town Square
    { 0, 12,   9 },   // Central Station   ↔ Market District

    // Northern arc
    { 3,  4,  14 },   // Northgate Hub     ↔ Eastbrook Depot
    { 3, 16,  20 },   // Northgate Hub     ↔ Hilltop Village
    { 4, 10,  10 },   // Eastbrook Depot   ↔ Tech Park
    { 4, 13,  16 },   // Eastbrook Depot   ↔ Industrial Zone

    // Eastern arc
    { 2,  7,  11 },   // Riverside Junction↔ Harbour Front
    { 7, 18,  13 },   // Harbour Front     ↔ Bayside Ferry
    { 7, 15,  22 },   // Harbour Front     ↔ Lakeside Retreat

    // Southern arc
    { 5,  6,  15 },   // Southfield Stop   ↔ Westend Terminal
    { 5,  9,   7 },   // Southfield Stop   ↔ Medical Centre
    { 5, 19,  18 },   // Southfield Stop   ↔ Suburbia Loop
    { 6, 17,  12 },   // Westend Terminal  ↔ Greenway Crossing

    // Western connections
    { 1,  6,  25 },   // Airport Terminal  ↔ Westend Terminal
    { 1,  8,  20 },   // Airport Terminal  ↔ University Campus
    { 8,  9,   5 },   // University Campus ↔ Medical Centre
    { 8, 10,   8 },   // University Campus ↔ Tech Park

    // Cross-network links
    { 11, 12,   4 },  // Old Town Square   ↔ Market District
    { 11,  2,  10 },  // Old Town Square   ↔ Riverside Junction
    { 12, 14,   9 },  // Market District   ↔ Stadium Complex
    { 13, 14,  11 },  // Industrial Zone   ↔ Stadium Complex
    { 14, 15,  17 },  // Stadium Complex   ↔ Lakeside Retreat
    { 15, 16,  14 },  // Lakeside Retreat  ↔ Hilltop Village
    { 16, 17,  19 },  // Hilltop Village   ↔ Greenway Crossing
    { 17, 19,  10 },  // Greenway Crossing ↔ Suburbia Loop
    { 18, 19,  15 },  // Bayside Ferry     ↔ Suburbia Loop
    { 10, 13,  12 },  // Tech Park         ↔ Industrial Zone
};

inline const int NUM_HUBS           = static_cast<int>(HUB_NAMES.size()); // 20
inline const int LRU_CACHE_CAPACITY = 5;

} // namespace Network
