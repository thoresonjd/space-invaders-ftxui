# CMakeLists.txt
# Project: Space Invaders
# Author: Justin Thoreson
# Date: Fall 2026

cmake_minimum_required(VERSION 4.2.3)

# Space Invaders
project(SpaceInvaders)
add_executable(SpaceInvaders
	main.cpp
	alien.cpp
	bullet.cpp
	cannon.cpp
	config.cpp
	coordinate.cpp
	player.cpp
	result.cpp
	swarm.cpp
)

# FTXUI
add_subdirectory(external/ftxui)
target_link_libraries(SpaceInvaders PRIVATE
	ftxui::screen
	ftxui::dom
	ftxui::component
)

# C++
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler
if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
	target_compile_options(SpaceInvaders PRIVATE
		-std=c++23
		-Wall -Werror -Wextra -Wpedantic
		-Wshadow -Wconversion -Wsign-conversion -Wnull-dereference
	)
elseif(MSVC)
	target_compile_options(SpaceInvaders PRIVATE
		/std:c++latest
		/Wall /WX /EHsc
		/wd4820 /wd5045 /wd4668 /wd4865 /wd5039
	)
endif()

