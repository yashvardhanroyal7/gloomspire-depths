CXX ?= c++
CXXFLAGS += -std=c++20 -Wall -Wextra -Iincludes -Irayincludes $(shell pkg-config --cflags raylib)
LDLIBS += $(shell pkg-config --libs raylib)
SOURCES = game.cpp src/Player.cpp src/Enemy.cpp src/cs141random.cpp

.PHONY: all clean
all: game

game: $(SOURCES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@ $(LDLIBS)

clean:
	rm -f game
