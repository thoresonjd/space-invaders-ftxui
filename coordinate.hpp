/**
 * @file coordinate.hpp
 * @brief A coordinate within a two-dimensional grid space.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once
#ifndef COORDINATE_HPP
#define COORDINATE_HPP

#include <cstdint>

/**
 * @brief A coordinate within the game grid.
 */
struct Coordinate {
	std::uint8_t x;
	std::uint8_t y;
};

#endif // COORDINATE_HPP
