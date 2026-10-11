/**
 * @file direction.hpp
 * @brief Restrict the directions in which entities can travel.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once
#ifndef DIRECTION_HPP
#define DIRECTION_HPP

#include <cstdint>

/**
 * @brief Enumeration of all directions in which an alien can travel.
 */
enum class Direction : std::uint8_t {
    Left  = 0u,
    Right = 1u,
};

#endif // DIRECTION_HPP
