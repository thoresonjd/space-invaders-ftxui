# Makefile
# Author: Justin Thoreson
# Date: Fall 2026

CXX = g++
CXX_FLAGS = -std=c++23 -Wall -Werror -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wnull-dereference -ggdb -O0
CXX_EXT = cpp
PROGRAM = main

$(PROGRAM) : $(PROGRAM).$(CXX_EXT)
	$(CXX) $(CXX_FLAGS) $< -o $@

.PHONY: clean

clean:
	rm -rf $(PROGRAM)
