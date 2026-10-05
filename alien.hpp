/**
 * @file alien.hpp
 * @brief An alien invader.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once
#ifndef ALIEN_HPP
#define ALIEN_HPP

#include <cstdint>
#include "coordinate.hpp"

/**
 * @brief An alien invader.
 */
class Alien {
public:

	/**
	 * @brief Enumeration of all alien species, each with a corresponding score.
	 *
	 * A squid is worth 10 points, a crab is worth 20 points, and an octopus is
	 * worth 30 points.
	 */
	enum class Species : std::uint8_t {
		Squid   = 10u,
		Crab	= 20u,
		Octopus = 30u
	};

	/**
	 * @brief Enumeration of all directions in which an alien can travel.
	 */
	enum class Direction : std::uint8_t {
		Left  = 0u,
		Right = 1u,
		Down  = 2u
	};

private:

	/**
	 * @brief The species of the alien.
	 */
	Species species;

	/**
	 * @brief The position of the alien.
	 */
	Coordinate position;

	/**
	 * @brief The direction of travel for the alien.
	 */
	Direction direction;

public:

	/**
	 * @brief Construct an Alien object.
	 * @param[in] alien_species The type/species of the alien.
	 * @param[in] alien_position The alien's starting position.
	 * @param[in] alien_direction The alient's starting direction of movement.
	 */
	Alien(const Species alien_species, const Coordinate alien_position, const Direction alien_direction) noexcept;

	/**
	 * @brief Move the alien forward.
	 */
	void advance() noexcept;

	/**
	 * @brief Update the alien's direction of travel.
	 * @param[in] alien_direction The new direction of travel.
	 */
	void set_direction(Direction alien_direction) noexcept;

	/**
	 * @brief Retrieve the species of the alien.
	 */
	Species get_species() const noexcept;

	/**
	 * @brief Retrieve the current position of the alien.
	 */
	Coordinate get_position() const noexcept;
};

#endif // ALIEN_HPP

