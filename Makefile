CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -Iinclude

SRC := src/main.cpp src/Trie.cpp src/SpellChecker.cpp
OBJ := $(SRC:.cpp=.o)
TARGET := autocomplete

.PHONY: all clean run run-live

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(TARGET) --enter

run-live: all
	./$(TARGET) --live

clean:
	rm -f $(OBJ) $(TARGET)
