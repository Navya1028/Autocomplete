#ifndef SPELLCHECKER_H
#define SPELLCHECKER_H

#include <string>
#include <vector>
#include "Trie.h"

class SpellChecker {
public:
    // dictionary is used both for exact-match lookup and as the
    // candidate pool for edit-distance suggestions.
    explicit SpellChecker(const Trie& dictionary, const std::vector<std::string>& words);

    // True if word exists in the dictionary exactly (case-insensitive).
    bool isCorrect(const std::string& word) const;

    // Return up to maxResults dictionary words within maxDistance edits
    // of `word`, sorted by distance then alphabetically. Uses Levenshtein
    // distance (insertions, deletions, substitutions).
    std::vector<std::string> suggest(const std::string& word, int maxDistance = 2, int maxResults = 5) const;

    // Standalone Levenshtein edit distance between two strings.
    static int levenshteinDistance(const std::string& a, const std::string& b);

private:
    const Trie& trie;
    const std::vector<std::string>& allWords; // flat word list for suggestion scanning
};

#endif // SPELLCHECKER_H
