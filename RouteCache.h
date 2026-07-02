#pragma once
#include <optional>
#include <vector>
#include <string>

// ─────────────────────────────────────────────────────────────────────────────
//  RouteCache.h  (header-only)
//  LRU Cache for origin→destination route queries.
//
//  Structure
//  ─────────
//  • std::list<CacheEntry>        — doubly-linked list; O(1) splice/erase.
//    Front = most-recently used, Back = least-recently used (eviction end).
//  • std::unordered_map<Key,Iter> — O(1) look-up of list iterators by key.
//
//  All get/put operations are O(1).
// ─────────────────────────────────────────────────────────────────────────────
#include <list>
#include <unordered_map>

struct RouteResult {
    int              totalTime;   // minutes
    std::vector<int> path;        // sequence of hub IDs
};

class RouteCache {
public:
    using Key = std::string; // "srcId->dstId"

    explicit RouteCache(int capacity) : capacity_(capacity) {}

    // Returns the cached result for this query, or std::nullopt on miss.
    std::optional<RouteResult> get(const Key& key) {
        auto it = map_.find(key);
        if (it == map_.end()) return std::nullopt;

        // Move the accessed entry to the front (most-recently used).
        list_.splice(list_.begin(), list_, it->second);
        ++hits_;
        return it->second->result;
    }

    // Insert or update a query result.
    void put(const Key& key, const RouteResult& result) {
        auto it = map_.find(key);
        if (it != map_.end()) {
            it->second->result = result;
            list_.splice(list_.begin(), list_, it->second);
            return;
        }
        if (static_cast<int>(list_.size()) == capacity_) {
            // Evict the least-recently used entry.
            map_.erase(list_.back().key);
            list_.pop_back();
        }
        list_.emplace_front(CacheEntry{key, result});
        map_[key] = list_.begin();
        ++inserts_;
    }

    // Convenience key builder.
    static Key makeKey(int src, int dst) {
        return std::to_string(src) + "->" + std::to_string(dst);
    }

    // ── Diagnostics ──────────────────────────────────────────────────────────
    int  hits()    const { return hits_;    }
    int  inserts() const { return inserts_; }
    int  size()    const { return static_cast<int>(list_.size()); }
    int  capacity()const { return capacity_; }

    // Ordered from MRU → LRU.
    std::vector<Key> snapshot() const {
        std::vector<Key> order;
        order.reserve(list_.size());
        for (const auto& e : list_) order.push_back(e.key);
        return order;
    }

private:
    struct CacheEntry {
        Key         key;
        RouteResult result;
    };

    using ListIter = std::list<CacheEntry>::iterator;

    int                              capacity_;
    std::list<CacheEntry>            list_;
    std::unordered_map<Key,ListIter> map_;
    int                              hits_    = 0;
    int                              inserts_ = 0;
};
