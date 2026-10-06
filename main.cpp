/**
 * @file main.cpp
 * @brief Space Invaders
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include <algorithm> //std::clamp
#include <print>
#include <cstdint>
#include <chrono>
#include "alien.hpp"
#include "swarm.hpp"
#include "cannon.hpp"
#include "world.hpp"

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
	Cannon cannon({.x = max_world_coordinate / 2.0f, .y = max_world_coordinate * 0.8f});
	Cannon::Direction cannon_direction = Cannon::Direction::Left;

	// Game loop
	using time_point = std::chrono::time_point<std::chrono::steady_clock>;
	time_point last_frame = std::chrono::steady_clock::now();
	while (true) {
		// Time calculation
		time_point current_frame = std::chrono::steady_clock::now();
		float delta_time_seconds = (std::chrono::duration<float>(current_frame - last_frame)).count();
		last_frame = current_frame;

		// Check for input in a non-blocking manner

		// Process data
		swarm.advance(delta_time_seconds);
		cannon.move(cannon_direction, delta_time_seconds);
		Coordinate2D cannon_position = cannon.get_position();
		if (cannon_position.x <= min_world_coordinate) {
			cannon_direction = Cannon::Direction::Right;
		} else if (cannon_position.x >= max_world_coordinate) {
			cannon_direction = Cannon::Direction::Left;
		}

		// Render visuals
		std::print("\x1b[2J\x1b[H");
		for (std::uint8_t i = 0u; i < grid_width; i++) {
			std::print("\x1b[{};{}H#", grid_height + 2u, i + 1u);
		}
		for (std::uint8_t i = 0u; i < num_alien_rows; i++) {
			for (std::uint8_t j = 0u; j < num_alien_columns; j++) {
				Coordinate2D alien_position = swarm.get_alien_position(i, j);

				// Convert world space to screen space for the alien
				float norm_x = (alien_position.x - min_world_coordinate) / (max_world_coordinate - min_world_coordinate);
				float norm_y = (alien_position.y - min_world_coordinate) / (max_world_coordinate - min_world_coordinate);
				norm_x = std::clamp(norm_x, 0.0f, 1.0f);
				norm_y = std::clamp(norm_y, 0.0f, 1.0f);
				std::uint8_t pos_x = static_cast<std::uint8_t>(norm_x * static_cast<float>(grid_width));
				std::uint8_t pos_y = static_cast<std::uint8_t>(norm_y * static_cast<float>(grid_height));

				std::print("\x1b[{};{}H", pos_y + 1u, pos_x + 1u);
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

		// Convert world space to screen space for the cannon
		float norm_x = (cannon_position.x - min_world_coordinate) / (max_world_coordinate - min_world_coordinate);
		float norm_y = (cannon_position.y - min_world_coordinate) / (max_world_coordinate - min_world_coordinate);
		norm_x = std::clamp(norm_x, 0.0f, 1.0f);
		norm_y = std::clamp(norm_y, 0.0f, 1.0f);
		std::uint8_t pos_x = static_cast<std::uint8_t>(norm_x * static_cast<float>(grid_width));
		std::uint8_t pos_y = static_cast<std::uint8_t>(norm_y * static_cast<float>(grid_height));

		std::println("\x1b[{};{}HP", pos_y + 1u, pos_x + 1u);
	}
	// Output results to file

	// Cleanup
}

} // anonymous namespace

