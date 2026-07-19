#include "Trie.h"
#include <algorithm>
#include <fstream>

Trie::Trie() : root(std::make_unique<TrieNode>()) {}

void Trie::insert(const std::string& word, int frequency) {
    if (word.empty()) return;
    TrieNode* node = root.get();
    for (char ch : word) {
        char c = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        auto it = node->children.find(c);
        if (it == node->children.end()) {
            node->children[c] = std::make_unique<TrieNode>();
        }
        node = node->children[c].get();
    }
    if (!node->isEndOfWord) {
        node->isEndOfWord = true;
        totalWords++;
    }
    node->frequency += frequency;
}

const TrieNode* Trie::findNode(const std::string& prefix) const {
    const TrieNode* node = root.get();
    for (char ch : prefix) {
        char c = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
        auto it = node->children.find(c);
        if (it == node->children.end()) return nullptr;
        node = it->second.get();
    }
    return node;
}

bool Trie::search(const std::string& word) const {
    const TrieNode* node = findNode(word);
    return node != nullptr && node->isEndOfWord;
}

bool Trie::startsWith(const std::string& prefix) const {
    return findNode(prefix) != nullptr;
}

void Trie::collectWords(const TrieNode* node, std::string current,
                         std::vector<std::pair<std::string, int>>& out) const {
    if (node->isEndOfWord) {
        out.emplace_back(current, node->frequency);
    }
    for (const auto& [ch, child] : node->children) {
        current.push_back(ch);
        collectWords(child.get(), current, out);
        current.pop_back();
    }
}

std::vector<std::string> Trie::autocomplete(const std::string& prefix, int maxResults) const {
    std::vector<std::string> results;
    const TrieNode* node = findNode(prefix);
    if (!node) return results;

    std::vector<std::pair<std::string, int>> matches;
    collectWords(node, prefix, matches);

    std::sort(matches.begin(), matches.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) return a.second > b.second; // higher frequency first
        return a.first < b.first;                              // then alphabetical
    });

    for (size_t i = 0; i < matches.size() && static_cast<int>(i) < maxResults; ++i) {
        results.push_back(matches[i].first);
    }
    return results;
}

int Trie::loadFromFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) return 0;

    std::string word;
    int count = 0;
    while (std::getline(file, word)) {
        if (!word.empty() && word.back() == '\r') word.pop_back(); // strip CRLF
        if (word.empty()) continue;
        insert(word, 1);
        count++;
    }
    return count;
}
