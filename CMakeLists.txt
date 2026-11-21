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
	bunker.cpp
	cannon.cpp
	config.cpp
	game.cpp
	player.cpp
	result.cpp
	saucer.cpp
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
		$<$<CONFIG:Debug>:-ggdb>
		$<$<CONFIG:Release>:-O3>
	)
elseif(MSVC)
	target_compile_options(SpaceInvaders PRIVATE
		/std:c++latest
		/Wall /WX /EHsc # /O2
		/wd4710 # Function marked inline was not inlined (/O2 only)
		/wd4711 # Function was marked inline automatically (/O2 only)
		/wd4820 # Padding added to struct automatically
		/wd5045 # Compiler may insert a Spectre mitigation
	)
endif()

