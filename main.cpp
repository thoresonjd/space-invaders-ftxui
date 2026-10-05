/**
 * @file main.cpp
 * @brief Space Invaders
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include <print>
#include <cassert>
#include <cstdint>
#include <vector>

namespace {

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

/**
 * @brief A coordinate within the game grid.
 */
struct Coordinate {
	std::uint8_t x;
	std::uint8_t y;
};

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

private:

	/**
	 * @brief The species of the alien.
	 */
	Species species;

	/**
	 * @brief The position of the alien.
	 */
	Coordinate position;

public:

	/**
	 * @brief Construct an Alien object.
	 * @param[in] alien_species The type/species of the alien.
	 * @param[in] alien_position The alien's starting position.
	 */
	Alien(const Species alien_species, const Coordinate alien_position) noexcept;

	/**
	 * @brief Retrieve the species of the alien.
	 */
	Species get_species() const noexcept;

	/**
	 * @brief Retrieve the current position of the alien.
	 */
	Coordinate get_position() const noexcept;
};

/**
 * @brief A collective swarm of invading aliens.
 */
using Swarm = std::vector<Alien>;

/**
 * @brief Create a swarm of alien invaders.
 *
 * Each alien in the swarm occupies a cell in a grid of rows and columns.
 *
 * @param[in] num_rows The number of rows in the swarm.
 * @param[in] num_columns The number of columns in the swarm.
 * @return A collection of Alien objects: a Swarm.
 */
[[nodiscard]] Swarm initialize_swarm(const std::uint8_t num_rows, const std::uint8_t num_columns);

/**
 * @brief Run the Space Invaders game.
 */
void space_invaders();

} // anonymous namespace

int main() {
	space_invaders();
	return 0;
}

namespace {

Alien::Alien(const Species alien_species, const Coordinate alien_position) noexcept: species(alien_species), position(alien_position) {}

Alien::Species Alien::get_species() const noexcept {
	return species;
}

Coordinate Alien::get_position() const noexcept {
	return position;
}

[[nodiscard]] Swarm initialize_swarm(const std::uint8_t num_rows, const std::uint8_t num_columns) {
	assert(num_rows >= min_swarm_rows && num_rows <= max_swarm_rows);
	assert(num_columns >= min_swarm_columns && num_columns <= max_swarm_columns);
	Swarm swarm;
	swarm.reserve(num_rows * num_columns);
	const std::uint8_t section_base = num_rows / min_swarm_rows;
	const std::uint8_t section_remainder = num_rows % min_swarm_rows;
	std::uint8_t section = 0;
	std::uint8_t section_rows_remaining = static_cast<std::uint8_t>(section_base + (section < section_remainder));
	for (std::uint8_t row = 0u; row < num_rows; row++) {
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
		for (std::uint8_t col = 0u; col < num_columns; col++) {
			Coordinate position = {
				.x = static_cast<std::uint8_t>(col + swarm_position_offset + alien_position_offset * col),
				.y = static_cast<std::uint8_t>(row + swarm_position_offset + alien_position_offset * row)
			};
			swarm.emplace_back(species, position);
		}
	}
	return swarm;
}

void space_invaders() {
	// Initialize from file
	const std::uint8_t num_alien_rows = 5u;
	const std::uint8_t num_alien_columns = 10u;
	Swarm swarm = initialize_swarm(num_alien_rows, num_alien_columns);

	// Game loop
		// Check for input in a non-blocking manner

		// Process data

		// Render visuals
		std::print("\x1b[H\x1b[2J");
		for (std::uint8_t i = 0u; i < grid_height; i++) {
			for (std::uint8_t j = 0u; j < grid_width; j++) {
				std::print("#");
			}
			std::println();
		}
		for (const Alien& alien : swarm) {
			Coordinate position = alien.get_position();
			std::print("\x1b[{};{}H", position.y + 1u, position.x + 1u);
			Alien::Species species = alien.get_species();
			char alien_character;
			switch (species) {
				case Alien::Species::Octopus: alien_character = 'O'; break;
				case Alien::Species::Crab:    alien_character = 'C'; break;
				case Alien::Species::Squid:   alien_character = 'S'; break;
			}
			std::print("{}", alien_character);
		}
	// Output results to file

	// Cleanup
}

} // anonymous namespace

