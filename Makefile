CXX ?= c++
CXXFLAGS += -std=c++20 -Wall -Wextra -Iincludes -Irayincludes $(shell pkg-config --cflags raylib 2>/dev/null)
LDLIBS += $(shell pkg-config --libs raylib 2>/dev/null)
SOURCES = game.cpp src/Player.cpp src/Enemy.cpp src/cs141random.cpp

.PHONY: all clean check-deps
all: game

check-deps:
	@command -v pkg-config >/dev/null 2>&1 || { echo "Error: pkg-config is required. On macOS: brew install pkgconf raylib"; exit 1; }
	@pkg-config --exists 'raylib >= 6.0' || { echo "Error: raylib 6.0 or newer is required. On macOS: brew install raylib"; exit 1; }

game: $(SOURCES) | check-deps
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@ $(LDLIBS)

clean:
	rm -f game
