/**
 * @file swarm.cpp
 * @brief A swarm of alien invaders.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <vector>
#include "swarm.hpp"
#include "alien.hpp"
#include "coordinate.hpp"

namespace {
// TODO: remove unnecessary data from this file
/**
 * @brief The width of the game grid.
 */
constexpr std::uint8_t grid_width = 60u;

/**
 * @brief The height of the game grid.
 */
constexpr std::uint8_t grid_height = 20u;

/**
 * @brief The minimum number of rows in the alien swarm.
 */
constexpr std::uint8_t min_swarm_rows = 3u;

/**
 * @brief The maximum number of rows in the alien swarm.
 */
constexpr std::uint8_t max_swarm_rows = grid_height / 4u;

/**
 * @brief The minimum number of columns in the alien swarm.
 */
constexpr std::uint8_t min_swarm_columns = 1u;

/**
 * @brief The maximum number of columns in the alien swarm.
 */
constexpr std::uint8_t max_swarm_columns = grid_width / 4u;

/**
 * @brief The starting positional offset of the alien swarm.
 */
constexpr std::uint8_t swarm_position_offset = 1u;

/**
 * @brief The positional offset of aliens within the swarm.
 */
constexpr std::uint8_t alien_position_offset = 1u;
} // anonymous namespace

Swarm::Swarm(const std::uint8_t num_swarm_rows, const std::uint8_t num_swarm_columns) noexcept: num_rows(num_swarm_rows), num_columns(num_swarm_columns), direction(Alien::Direction::Right) {
	initialize(num_rows, num_columns);
}

void Swarm::initialize(const std::uint8_t num_swarm_rows, const std::uint8_t num_swarm_columns) noexcept {
	assert(num_swarm_rows >= min_swarm_rows && num_swarm_rows <= max_swarm_rows);
	assert(num_swarm_columns >= min_swarm_columns && num_swarm_columns <= max_swarm_columns);
	aliens.reserve(num_swarm_rows * num_swarm_columns);
	const std::uint8_t section_base = num_swarm_rows / min_swarm_rows;
	const std::uint8_t section_remainder = num_swarm_rows % min_swarm_rows;
	std::uint8_t section = 0;
	std::uint8_t section_rows_remaining = static_cast<std::uint8_t>(section_base + (section < section_remainder));
	for (std::uint8_t row = 0u; row < num_swarm_rows; row++) {
		if (!section_rows_remaining) {
			section++;
			section_rows_remaining = static_cast<std::uint8_t>(section_base + (section < section_remainder));
		}
		section_rows_remaining--;
		Alien::Species species;
		if (section == 0u) {
			species = Alien::Species::Squid;
		} else if (section == 1u) {
			species = Alien::Species::Crab;
		} else {
			species = Alien::Species::Octopus;
		}
		for (std::uint8_t col = 0u; col < num_swarm_columns; col++) {
			Coordinate position = {
				.x = static_cast<std::uint8_t>(col + swarm_position_offset + alien_position_offset * col),
				.y = static_cast<std::uint8_t>(row + swarm_position_offset + alien_position_offset * row)
			};
			aliens.emplace_back(species, position, direction);
		}
	}
}

void Swarm::set_direction(Alien::Direction new_direction) noexcept {
	direction = new_direction;
	for (Alien& alien : aliens) {
		alien.set_direction(new_direction);
	}
}

void Swarm::advance() noexcept {
	Coordinate topleft_position = aliens[0].get_position();
	Coordinate bottomright_position = aliens[aliens.size() - 1].get_position();
	if (bottomright_position.y == grid_height - 1) {
		exit(1);
	} else if (bottomright_position.x == grid_width - 1) {
		if (direction == Alien::Direction::Right) {
			set_direction(Alien::Direction::Down);
		} else if (direction == Alien::Direction::Down) {
			set_direction(Alien::Direction::Left);
		}
	} else if (topleft_position.x == 0) {
		if (direction == Alien::Direction::Left) {
			set_direction(Alien::Direction::Down);
		} else if (direction == Alien::Direction::Down) {
			set_direction(Alien::Direction::Right);
		}
	}
	for (Alien& alien : aliens) {
		alien.advance();
	}
}

Alien::Species Swarm::get_alien_species(const std::uint8_t row, const std::uint8_t column) const noexcept {
	assert(row < num_rows && column < num_columns);
	return aliens[static_cast<std::size_t>(row + column * num_rows)].get_species();
}

Coordinate Swarm::get_alien_position(const std::uint8_t row, const std::uint8_t column) const noexcept {
	assert(row < num_rows && column < num_columns);
	return aliens[static_cast<std::size_t>(row + column * num_rows)].get_position();
}
