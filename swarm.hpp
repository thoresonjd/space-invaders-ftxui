/**
 * @file swarm.hpp
 * @brief A swarm of alien invaders.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once
#ifndef SWARM_HPP
#define SWARM_HPP

#include <cstdint>
#include <vector>
#include "alien.hpp"
#include "coordinate.hpp"

/**
 * @brief A collective swarm of invading aliens.
 */
class Swarm {
private:

	/**
	 * @brief The underlying collection of aliens within the swarm.
	 */
	std::vector<Alien> aliens;

	/**
	 * @brief The number of rows comprising the swarm.
	 */
	std::uint8_t num_rows;

	/**
	 * @brief The number of columns comprising the swarm.
	 */
	std::uint8_t num_columns;

	/**
	 * @brief The direction the swarm is travelling in.
	 */
	Alien::Direction direction;

	/**
	 * @brief Create a swarm of alien invaders.
	 *
	 * Each alien in the swarm occupies a cell in a grid of rows and columns.
	 *
	 * @param[in] num_swarm_rows The number of rows comprising the swarm.
	 * @param[in] num_swarm_columns The number of columns comprising the swarm.
	 * @return A collection of Alien objects: a Swarm.
	 */
	void initialize(const std::uint8_t num_rows, const std::uint8_t num_columns) noexcept;

	/**
	 * @brief Update the swarm's direction of travel.
	 * @param[in] new_direction The new direction of travel.
	 */
	void set_direction(Alien::Direction new_direction) noexcept;

public:

	/**
	 * @brief Construct a Swarm object.
	 * @param[in] num_swarm_rows The number of rows comprising the swarm
	 * @param[in] num_swarm_columns The number of columns comprising the swarm
	 */
	Swarm(const std::uint8_t num_swarm_rows, const std::uint8_t num_swarm_columns) noexcept;

	/**
	 * @brief Collectively move the aliens within the swarm forward.
	 */
	void advance() noexcept;

	/**
	 * @brief Retrieve the species of an alien within the swarm.
	 * @param[in] row The row of the alien.
	 * @param[in] column The column of the alien.
	 * @return The alien's species.
	 */
	Alien::Species get_alien_species(const std::uint8_t row, const std::uint8_t column) const noexcept;

	/**
	 * @brief Retrieve the position of an alien within the swarm.
	 * @param[in] row The row of the alien.
	 * @param[in] column The column of the alien.
	 * @return The alien's position.
	 */
	Coordinate get_alien_position(const std::uint8_t row, const std::uint8_t column) const noexcept;
};

#endif // SWARM_HPP

