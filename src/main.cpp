#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <termios.h>
#include <unistd.h>

#include "Trie.h"
#include "SpellChecker.h"

namespace {

// Reads the whole dictionary file into a flat vector too, since
// SpellChecker::suggest needs a plain list to scan for near matches.
std::vector<std::string> loadWordList(const std::string& path) {
    std::vector<std::string> words;
    std::ifstream file(path);
    std::string word;
    while (std::getline(file, word)) {
        if (!word.empty() && word.back() == '\r') word.pop_back();
        if (!word.empty()) words.push_back(word);
    }
    return words;
}

void printSuggestions(const std::vector<std::string>& results) {
    if (results.empty()) {
        std::cout << "  (no matches)\n";
        return;
    }
    for (size_t i = 0; i < results.size(); ++i) {
        std::cout << "  " << (i + 1) << ". " << results[i] << "\n";
    }
}

// ---- Enter-to-search mode ----
// Simple loop: user types a word/prefix and presses Enter to see results.
void runEnterMode(const Trie& trie, const SpellChecker& checker) {
    std::cout << "Enter-to-search mode. Type a prefix (autocomplete) and press Enter.\n";
    std::cout << "Type 'quit' to exit.\n\n";

    std::string input;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, input)) break;
        if (input == "quit") break;
        if (input.empty()) continue;

        auto completions = trie.autocomplete(input, 10);
        if (!completions.empty()) {
            std::cout << "Autocomplete suggestions:\n";
            printSuggestions(completions);
        } else if (checker.isCorrect(input)) {
            std::cout << "'" << input << "' is spelled correctly.\n";
        } else {
            std::cout << "No autocomplete matches. Did you mean:\n";
            printSuggestions(checker.suggest(input, 2, 5));
        }
        std::cout << "\n";
    }
}

// ---- Live-keystroke mode ----
// Puts the terminal into raw mode so suggestions refresh on every keystroke,
// the way a search box or IDE would behave.
struct RawModeGuard {
    termios original{};
    RawModeGuard() {
        tcgetattr(STDIN_FILENO, &original);
        termios raw = original;
        raw.c_lflag &= ~(ICANON | ECHO); // no line buffering, no echo
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }
    ~RawModeGuard() {
        tcsetattr(STDIN_FILENO, TCSANOW, &original);
    }
};

void redrawLine(const std::string& buffer, const std::vector<std::string>& suggestions) {
    // \033[2K clears the current line, \r returns cursor to column 0.
    std::cout << "\033[2K\r> " << buffer;
    std::cout << "   [";
    for (size_t i = 0; i < suggestions.size(); ++i) {
        if (i) std::cout << ", ";
        std::cout << suggestions[i];
    }
    std::cout << "]" << std::flush;
}

void runLiveMode(const Trie& trie) {
    std::cout << "Live-keystroke mode. Suggestions update as you type.\n";
    std::cout << "Press Enter to accept/finish a word, Backspace to edit, Ctrl+D to quit.\n\n";

    RawModeGuard guard;
    std::string buffer;
    char ch;

    std::cout << "> " << std::flush;
    while (read(STDIN_FILENO, &ch, 1) == 1) {
        if (ch == '\n' || ch == '\r') {
            std::cout << "\n";
            buffer.clear();
            std::cout << "> " << std::flush;
            continue;
        }
        if (ch == 127 || ch == '\b') { // backspace
            if (!buffer.empty()) buffer.pop_back();
        } else if (std::isalpha(static_cast<unsigned char>(ch))) {
            buffer.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
        } else if (ch == 4) { // Ctrl+D
            break;
        } else {
            continue; // ignore other control characters
        }

        auto suggestions = trie.autocomplete(buffer, 5);
        redrawLine(buffer, suggestions);
    }
    std::cout << "\n";
}

} // namespace

int main(int argc, char* argv[]) {
    const std::string dictPath = "dictionary.txt";
    Trie trie;
    int loaded = trie.loadFromFile(dictPath);
    if (loaded == 0) {
        std::cerr << "Could not load " << dictPath
                  << " — run this binary from the project root.\n";
        return 1;
    }
    std::vector<std::string> wordList = loadWordList(dictPath);
    SpellChecker checker(trie, wordList);

    std::cout << "Loaded " << loaded << " words into the dictionary.\n\n";

    std::string mode = (argc > 1) ? argv[1] : "--enter";
    if (mode == "--live") {
        runLiveMode(trie);
    } else {
        runEnterMode(trie, checker);
    }
    return 0;
}
