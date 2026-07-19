#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <vector>
#include <unordered_map>
#include <memory>

// A single node in the Trie. Each node holds up to 26 children (a-z)
// plus a flag marking whether a complete word ends at this node and
// a frequency counter (higher frequency -> ranked first in suggestions).
struct TrieNode {
    std::unordered_map<char, std::unique_ptr<TrieNode>> children;
    bool isEndOfWord = false;
    int frequency = 0;
};

class Trie {
public:
    Trie();

    // Insert a word into the trie. If it already exists, bump its frequency.
    void insert(const std::string& word, int frequency = 1);

    // Return true if the exact word exists in the trie.
    bool search(const std::string& word) const;

    // Return true if any word in the trie starts with the given prefix.
    bool startsWith(const std::string& prefix) const;

    // Return up to maxResults words that start with prefix, ranked by
    // frequency (descending) then alphabetically.
    std::vector<std::string> autocomplete(const std::string& prefix, int maxResults = 10) const;

    // Load a newline-separated dictionary file into the trie.
    // Returns the number of words loaded.
    int loadFromFile(const std::string& path);

    size_t wordCount() const { return totalWords; }

private:
    std::unique_ptr<TrieNode> root;
    size_t totalWords = 0;

    const TrieNode* findNode(const std::string& prefix) const;
    void collectWords(const TrieNode* node, std::string current,
                       std::vector<std::pair<std::string, int>>& out) const;
};

#endif // TRIE_H
