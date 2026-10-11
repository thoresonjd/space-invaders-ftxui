# Makefile
# Author: Justin Thoreson
# Date: Fall 2026

CXX = g++
CXX_FLAGS = -std=c++23 -Wall -Werror -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wnull-dereference -ggdb -O0
CXX_EXT = cpp
OBJ_EXT = o
PROGRAM = main
OBJECTS = \
	alien.$(OBJ_EXT) \
	bullet.$(OBJ_EXT) \
	cannon.$(OBJ_EXT) \
	config.$(OBJ_EXT) \
	coordinate.$(OBJ_EXT) \
	player.$(OBJ_EXT) \
	result.$(OBJ_EXT) \
	swarm.$(OBJ_EXT) \
	terminal.$(OBJ_EXT)

$(PROGRAM): $(PROGRAM).$(CXX_EXT) $(OBJECTS)
	$(CXX) $(CXX_FLAGS) $^ -o $@

%.$(OBJ_EXT): %.$(CXX_EXT)
	$(CXX) $(CXX_FLAGS) $< -c -o $@

.PHONY: clean

clean:
	rm -rf *.$(OBJ_EXT) $(PROGRAM)
