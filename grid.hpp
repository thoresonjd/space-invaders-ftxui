/**
 * @file grid.hpp
 * @brief A two-dimensional screen space coordinate system.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include <cstdint>

/**
 * @brief The width of the game grid.
 */
constexpr std::uint8_t grid_width = 60u;

/**
 * @brief The height of the game grid.
 */
constexpr std::uint8_t grid_height = 20u;

/**
 * @brief A coordinate within the grid.
 */
struct Coordinate {

    /**
     * @brief The horizontal component of the coordinate.
     */
    std::uint8_t x;

    /**
     * @brief The vertical component of the coordinate.
     */
    std::uint8_t y;

};
