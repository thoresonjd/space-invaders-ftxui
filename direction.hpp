/**
 * @file direction.hpp
 * @brief Restrict the directions in which entities can travel.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include <cstdint>

/**
 * @brief Enumeration of all directions in which an alien can travel.
 */
enum class Direction {
    None,
    Up,
    Down,
    Left,
    Right
};

