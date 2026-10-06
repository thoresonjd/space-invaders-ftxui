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
#include "world.hpp"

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
	 * A swarm is comprised of sections, and the number of sections is equal to
	 * the number of alien types in the swarm. Each section contains one or more
	 * rows and is comprised of a single alien type.
	 *
	 * Aliens within the swarm are separated by an offset, which is determined
	 * dyncamically based on the size of the swarm relative to world space.
	 *
	 * @param[in] num_swarm_rows The number of rows comprising the swarm.
	 * @param[in] num_swarm_columns The number of columns comprising the swarm.
	 * @return A collection of Alien objects: a Swarm.
	 */
	void initialize(const std::uint8_t num_rows, const std::uint8_t num_columns) noexcept;

public:

	/**
	 * @brief Construct a Swarm object.
	 * @param[in] num_swarm_rows The number of rows comprising the swarm
	 * @param[in] num_swarm_columns The number of columns comprising the swarm
	 */
	Swarm(const std::uint8_t num_swarm_rows, const std::uint8_t num_swarm_columns) noexcept;

	/**
	 * @brief Collectively move the aliens within the swarm forward.
	 * @param[in] delta_time_seconds The seconds that it takes to advance.
	 */
	void advance(const float delta_time_seconds) noexcept;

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
	Coordinate2D get_alien_position(const std::uint8_t row, const std::uint8_t column) const noexcept;
};

#endif // SWARM_HPP

