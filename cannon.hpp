/**
 * @file cannon.hpp
 * @brief A cannon.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once
#ifndef CANNON_HPP
#define CANNON_HPP

#include <cstdint>
#include "world.hpp"

/**
 * @brief The cannon controlled by the player.
 */
class Cannon {
public:

	/**
	 * @brief Enumeration of all directions in which the cannon can move.
	 */
	enum class Direction : std::uint8_t {
		Left  = 0u,
		Right = 1u
	};

private:

	/**
	 * @brief The cannon's position within the game grid.
	 */
	Coordinate2D position;

public:

	/**
	 * @brief Construct a Cannon object.
	 * @param[in] cannon_position The starting position of the cannon.
	 */
	explicit Cannon(const Coordinate2D cannon_position) noexcept;

	/**
	 * @brief Move the cannon in the provided direction.
	 * @param[in] direction The direction in which to move the cannon.
	 * @param[in] delta_time_seconds The seconds that it takes to move.
	 */
	void move(const Direction direction, const float delta_time_seconds) noexcept;

	/**
	 * @brief Retrieve the cannon's current position.
	 * @return The cannon's position.
	 */
	Coordinate2D get_position() const noexcept;
};

#endif // CANNON_HPP
