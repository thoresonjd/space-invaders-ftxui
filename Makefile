# Makefile
# Author: Justin Thoreson
# Date: Fall 2026

CXX = g++
CXX_FLAGS = -std=c++23 -Wall -Werror -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wnull-dereference -ggdb -O0
CXX_EXT = cpp
OBJ_EXT = o
PROGRAM = main
ALIEN = alien
SWARM = swarm
CANNON = cannon

$(PROGRAM) : $(PROGRAM).$(CXX_EXT) $(ALIEN).$(OBJ_EXT) $(SWARM).$(OBJ_EXT) $(CANNON).$(OBJ_EXT)
	$(CXX) $(CXX_FLAGS) $^ -o $@

%.$(OBJ_EXT): %.$(CXX_EXT)
	$(CXX) $(CXX_FLAGS) $< -c -o $@

.PHONY: clean

clean:
	rm -rf *.$(OBJ_EXT) $(PROGRAM)
