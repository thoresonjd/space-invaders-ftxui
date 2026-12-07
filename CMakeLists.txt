# CMakeLists.txt
# Project: Space Invaders
# Author: Justin Thoreson
# Date: Fall 2026

cmake_minimum_required(VERSION 4.2.3)

# Space Invaders
project(SpaceInvaders)
set(INCLUDE_DIR include)
set(SRC_DIR src)
add_executable(SpaceInvaders
	${SRC_DIR}/main.cpp
	${SRC_DIR}/alien.cpp
	${SRC_DIR}/bullet.cpp
	${SRC_DIR}/bunker.cpp
	${SRC_DIR}/cannon.cpp
	${SRC_DIR}/config.cpp
	${SRC_DIR}/game.cpp
	${SRC_DIR}/player.cpp
	${SRC_DIR}/result.cpp
	${SRC_DIR}/saucer.cpp
	${SRC_DIR}/swarm.cpp
)
target_include_directories(SpaceInvaders PRIVATE ${INCLUDE_DIR})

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

