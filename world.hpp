/**
 * @file world.hpp
 * @brief Define world space coordinates in two dimensions.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once
#ifndef WORLD_HPP
#define WORLD_HPP

/**
 * @brief The minimum possible value of a two-dimensional world coordinate.
 */
constexpr float min_world_coordinate = 0.0f;

/**
 * @brief The maximum possible value of a two-dimensional world coordinate.
 */
constexpr float max_world_coordinate = 100.0f;

/**
 * @brief A coordinate within two-dimensional world space.
 */
struct Coordinate2D {

	/**
	 * @brief The horizontal component of the coordinate.
	 */
	float x;

	/**
	 * @brief The vertical component of the coordinate.
	 */
	float y;

};

#endif // WORLD_HPP
