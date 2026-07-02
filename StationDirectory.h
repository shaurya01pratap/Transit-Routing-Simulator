#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>

// ─────────────────────────────────────────────────────────────────────────────
//  StationDirectory.h  (header-only)
//  Trie data structure for O(L) prefix-based station autocomplete.
//  L = length of the query prefix.
// ─────────────────────────────────────────────────────────────────────────────

class StationDirectory {
private:
    struct TrieNode {
        std::unordered_map<char, std::unique_ptr<TrieNode>> children;
        bool isTerminal = false;
        int  hubId      = -1;   // valid only when isTerminal == true
    };

    std::unique_ptr<TrieNode> root;

    // DFS collector: gathers all (name, id) completions below a given node.
    void collect(const TrieNode* node,
                 const std::string& prefix,
                 std::vector<std::pair<std::string, int>>& results) const {
        if (node->isTerminal)
            results.emplace_back(prefix, node->hubId);
        for (const auto& [ch, child] : node->children)
            collect(child.get(), prefix + ch, results);
    }

public:
    StationDirectory() : root(std::make_unique<TrieNode>()) {}

    // Insert a hub name with its integer ID.
    void insert(const std::string& name, int id) {
        TrieNode* cur = root.get();
        for (char ch : name) {
            auto& slot = cur->children[ch];
            if (!slot) slot = std::make_unique<TrieNode>();
            cur = slot.get();
        }
        cur->isTerminal = true;
        cur->hubId      = id;
    }

    // Return all stations whose names begin with `prefix`.
    // Complexity: O(L + K) where K = number of matching results.
    std::vector<std::pair<std::string, int>> autocomplete(const std::string& prefix) const {
        std::vector<std::pair<std::string, int>> results;
        const TrieNode* cur = root.get();
        for (char ch : prefix) {
            auto it = cur->children.find(ch);
            if (it == cur->children.end()) return results; // no match
            cur = it->second.get();
        }
        collect(cur, prefix, results);
        return results;
    }
};
