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
#include "world.hpp"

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
	Coordinate2D position;

public:

	/**
	 * @brief Construct an Alien object.
	 * @param[in] alien_species The type/species of the alien.
	 * @param[in] alien_position The alien's starting position.
	 */
	Alien(const Species alien_species, const Coordinate2D alien_position) noexcept;

	/**
	 * @brief Move the alien in the provided direction.
	 * @param[in] direction The direction in which to move the alien.
	 * @param[in] delta_time_seconds The seconds that it takes to advance.
	 */
	void move(const Direction direction, const float delta_time_seconds) noexcept;

	/**
	 * @brief Retrieve the species of the alien.
	 */
	Species get_species() const noexcept;

	/**
	 * @brief Retrieve the current position of the alien.
	 */
	Coordinate2D get_position() const noexcept;
};

#endif // ALIEN_HPP

