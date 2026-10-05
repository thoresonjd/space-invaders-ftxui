/**
 * @file main.cpp
 * @brief Space Invaders
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include <print>
#include <cstdint>
#include <thread>
#include <chrono>
#include "alien.hpp"
#include "swarm.hpp"
#include "cannon.hpp"
#include "coordinate.hpp"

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
 * @brief Run the Space Invaders game.
 */
void space_invaders();

} // anonymous namespace

int main() {
	space_invaders();
	return 0;
}

namespace {

void space_invaders() {
	// Initialize from file
	const std::uint8_t num_alien_rows = 5u;
	const std::uint8_t num_alien_columns = 10u;
	Swarm swarm(num_alien_rows, num_alien_columns);
	Cannon cannon({.x = grid_width / 2u, .y = grid_height - 2u});
	Cannon::Direction cannon_direction = Cannon::Direction::Left;

	// Game loop
	while (true) {
		// Check for input in a non-blocking manner

		// Process data
		swarm.advance();
		cannon.move(cannon_direction);
		Coordinate cannon_position = cannon.get_position();
		if (cannon_position.x <= 0u) {
			cannon_direction = Cannon::Direction::Right;
		} else if (cannon_position.x >= grid_width - 1u) {
			cannon_direction = Cannon::Direction::Left;
		}

		// Render visuals
		std::print("\x1b[2J\x1b[H");
		for (std::uint8_t i = 0u; i < grid_width; i++) {
			std::print("\x1b[{};{}H#", grid_height + 1u, i + 1u);
		}
		for (std::uint8_t i = 0u; i < num_alien_rows; i++) {
			for (std::uint8_t j = 0u; j < num_alien_columns; j++) {
				Coordinate alien_position = swarm.get_alien_position(i, j);
				std::print("\x1b[{};{}H", alien_position.y + 1u, alien_position.x + 1u);
				Alien::Species alien_species = swarm.get_alien_species(i, j);
				char alien_character;
				switch (alien_species) {
					case Alien::Species::Octopus: alien_character = 'O'; break;
					case Alien::Species::Crab:    alien_character = 'C'; break;
					case Alien::Species::Squid:   alien_character = 'S'; break;
				}
				std::print("{}", alien_character);
			}
		}
		std::println("\x1b[{};{}HP", cannon_position.y + 1u, cannon_position.x + 1u);
		std::this_thread::sleep_for(std::chrono::milliseconds(10));
	}
	// Output results to file

	// Cleanup
}

} // anonymous namespace

