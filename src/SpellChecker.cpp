#include "SpellChecker.h"
#include <algorithm>
#include <vector>
#include <cctype>

namespace {
std::string toLower(const std::string& s) {
    std::string out = s;
    std::transform(out.begin(), out.end(), out.begin(),
                    [](unsigned char c) { return std::tolower(c); });
    return out;
}
}

SpellChecker::SpellChecker(const Trie& dictionary, const std::vector<std::string>& words)
    : trie(dictionary), allWords(words) {}

bool SpellChecker::isCorrect(const std::string& word) const {
    return trie.search(toLower(word));
}

int SpellChecker::levenshteinDistance(const std::string& a, const std::string& b) {
    const size_t n = a.size();
    const size_t m = b.size();
    if (n == 0) return static_cast<int>(m);
    if (m == 0) return static_cast<int>(n);

    // Two-row rolling DP to keep memory O(min(n, m)).
    std::vector<int> prev(m + 1), curr(m + 1);
    for (size_t j = 0; j <= m; ++j) prev[j] = static_cast<int>(j);

    for (size_t i = 1; i <= n; ++i) {
        curr[0] = static_cast<int>(i);
        for (size_t j = 1; j <= m; ++j) {
            int cost = (std::tolower(static_cast<unsigned char>(a[i - 1])) ==
                        std::tolower(static_cast<unsigned char>(b[j - 1]))) ? 0 : 1;
            curr[j] = std::min({
                prev[j] + 1,        // deletion
                curr[j - 1] + 1,    // insertion
                prev[j - 1] + cost  // substitution
            });
        }
        std::swap(prev, curr);
    }
    return prev[m];
}

std::vector<std::string> SpellChecker::suggest(const std::string& word, int maxDistance, int maxResults) const {
    std::string target = toLower(word);
    std::vector<std::pair<std::string, int>> candidates;

    for (const auto& dictWord : allWords) {
        // Cheap length-based pruning before paying for full DP.
        if (std::abs(static_cast<int>(dictWord.size()) - static_cast<int>(target.size())) > maxDistance) {
            continue;
        }
        int dist = levenshteinDistance(target, dictWord);
        if (dist <= maxDistance) {
            candidates.emplace_back(dictWord, dist);
        }
    }

    std::sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) return a.second < b.second;
        return a.first < b.first;
    });

    std::vector<std::string> results;
    for (size_t i = 0; i < candidates.size() && static_cast<int>(i) < maxResults; ++i) {
        results.push_back(candidates[i].first);
    }
    return results;
}
