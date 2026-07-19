# Autocomplete & Spell-Checker (C++)

A Trie-based autocomplete engine paired with a Levenshtein-distance
spell-checker, backed by a 20,000-word dictionary.

## How it works

- **Trie (`Trie.h` / `Trie.cpp`)** — each dictionary word is inserted
  character by character. `autocomplete(prefix)` walks to the node for
  the prefix, then DFS-collects every completed word beneath it,
  ranked by frequency then alphabetically.
- **SpellChecker (`SpellChecker.h` / `SpellChecker.cpp`)** — for a word
  with no autocomplete matches, computes Levenshtein edit distance
  (insertions, deletions, substitutions) against the dictionary and
  returns the closest words within a distance threshold.
- **main.cpp** — wires the two together in two interaction modes.

## Build

```
make
```

Requires a C++17 compiler (g++ or clang++) and a POSIX terminal
(`termios.h`) for live mode.

## Run

Enter-to-search mode (type a prefix, press Enter to see suggestions):

```
make run
# or: ./autocomplete --enter
```

Live-keystroke mode (suggestions refresh on every keypress):

```
make run-live
# or: ./autocomplete --live
```

Run the binary from the project root so it can find `dictionary.txt`.

## Files

```
include/Trie.h            Trie interface
include/SpellChecker.h    Spell-checker interface
src/Trie.cpp              Trie implementation
src/SpellChecker.cpp      Levenshtein distance + suggestion ranking
src/main.cpp              CLI entry point, both interaction modes
dictionary.txt            20,000-word dictionary, one word per line
Makefile                  Build rules
```

## Extending

- Swap `dictionary.txt` for a domain-specific word list to specialize
  suggestions.
- `Trie::insert(word, frequency)` accepts a frequency weight — feed it
  word-frequency data (e.g. from a corpus) to rank common words above
  rare ones.
- `SpellChecker::suggest` takes `maxDistance` and `maxResults` — tune
  these for stricter/looser matching.
