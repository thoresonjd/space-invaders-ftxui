/**
 * @file main.cpp
 * @brief Space Invaders
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include <print>
#include <cassert>
#include <cstdint>
#include <chrono>
#include "alien.hpp"
#include "swarm.hpp"
#include "cannon.hpp"
#include "direction.hpp"
#include "coordinate.hpp"

namespace {

/**
 * @brief The width of the game grid.
 */
constexpr std::uint8_t screen_width = 60u;

/**
 * @brief The height of the game grid.
 */
constexpr std::uint8_t screen_height = 20u;

/**
 * @brief The starting position of the cannon.
 */
constexpr WorldCoordinate cannon_starting_position = {
	.x = max_world_coordinate * 0.5f, // horizontally at the middle
	.y = max_world_coordinate * 0.95f // vertically 5% up from the bottom
};

/**
 * @brief Adjust the position of the alien swarm.
 * @param[in,out] swarm The swarm to move.
 * @param[in,out] direction The direction to move the swarm.
 * @param[in] delta_time_seconds The seconds that it takes to move the swarm.
 */
void move_swarm(Swarm& swarm, const Direction& direction, const float& delta_time_seconds) noexcept;

/**
 * @brief Adjust the position of the cannon
 * @param[in,out] cannon The cannon to move.
 * @param[in,out] direction The direction to move the cannon.
 * @param[in] delta_time_seconds The seconds that it takes to move the cannon.
 */
void move_cannon(Cannon& cannon, const Direction& direction, const float& delta_time_seconds) noexcept;

/**
 * @brief Change the alien swarm's direction of travel.
 * @param[in] swarm The alien swarm.
 * @param[in,out] direction The swarm's direction of travel.
 */
void update_swarm_direction(const Swarm& swarm, Direction& direction) noexcept;

/**
 * @brief Change the cannon's direction of travel.
 * @param[in] cannon The cannon.
 * @param[in,out] direction The cannon's direction of travel.
 */
void update_cannon_direction(const Cannon& cannon, Direction& direction) noexcept;

/**
 * @brief Clear the terminal window.
 */
void clear_screen();

/**
 * @brief Render the alien swarm.
 * @param[in] swarm The swarm to render.
 */
void render_swarm(const Swarm& swarm);

/**
 * @brief Render the cannon.
 * @param[in] cannon The cannon to render.
 */
void render_cannon(const Cannon& cannon);

/**
 * @brief Render a border around the screen.
 */
void render_border();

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

void move_swarm(Swarm& swarm, const Direction& direction, const float& delta_time_seconds) noexcept {
	WorldCoordinate topleft_position = swarm.get_topleft_position();
	WorldCoordinate bottomright_position = swarm.get_bottomright_position();
	if (bottomright_position.x >= max_world_coordinate || topleft_position.x <= min_world_coordinate) {
		swarm.descend();
	}
	swarm.move(direction, delta_time_seconds);
}

void move_cannon(Cannon& cannon, const Direction& direction, const float& delta_time_seconds) noexcept {
	WorldCoordinate cannon_position = cannon.get_position();
	if (direction == Direction::Left && cannon_position.x > min_world_coordinate) {
		cannon.move(Direction::Left, delta_time_seconds);
	} else if (direction == Direction::Right && cannon_position.x < max_world_coordinate) {
		cannon.move(Direction::Right, delta_time_seconds);
	}
}

void update_swarm_direction(const Swarm& swarm, Direction& direction) noexcept {
	WorldCoordinate topleft_position = swarm.get_topleft_position();
	WorldCoordinate bottomright_position = swarm.get_bottomright_position();
	if (bottomright_position.x >= max_world_coordinate) {
		direction = Direction::Left;
	} else if (topleft_position.x <= min_world_coordinate) {
		direction = Direction::Right;
	}
}

void update_cannon_direction(const Cannon& cannon, Direction& direction) noexcept {
	WorldCoordinate cannon_position = cannon.get_position();
	if (cannon_position.x <= min_world_coordinate) {
		direction = Direction::Right;
	} else if (cannon_position.x >= max_world_coordinate) {
		direction = Direction::Left;
	}
}

bool check_swarm_reached_bottom(const Swarm& swarm) noexcept {
	WorldCoordinate bottomright_position = swarm.get_bottomright_position();
	return bottomright_position.y >= max_world_coordinate;
}

void clear_screen() {
	std::print("\x1b[2J\x1b[H");
}

void render_swarm(const Swarm& swarm) {
	const std::uint8_t num_rows = swarm.get_rows();
	const std::uint8_t num_columns = swarm.get_columns();
	for (std::uint8_t row = 0u; row < num_rows; row++) {
		for (std::uint8_t col = 0u; col < num_columns; col++) {
			WorldCoordinate alien_world = swarm.get_alien_position(row, col);
			ScreenCoordinate alien_screen = world_to_screen(alien_world, screen_width, screen_height);
			Alien::Species alien_species = swarm.get_alien_species(row, col);
			char alien_character;
			switch (alien_species) {
				case Alien::Species::Octopus: alien_character = 'O'; break;
				case Alien::Species::Crab:    alien_character = 'C'; break;
				case Alien::Species::Squid:   alien_character = 'S'; break;
			}
			std::print("\x1b[{};{}H{}", alien_screen.y + 1u, alien_screen.x + 1u, alien_character);
		}
	}
}

void render_cannon(const Cannon& cannon) {
	WorldCoordinate cannon_world = cannon.get_position();
	ScreenCoordinate cannon_screen = world_to_screen(cannon_world, screen_width, screen_height);
	std::println("\x1b[{};{}HP", cannon_screen.y + 1u, cannon_screen.x + 1u);
}

void render_border() {
	// Bottom wall
	for (std::uint8_t i = 1u; i <= screen_width + 1u; i++) {
		std::print("\x1b[{};{}H#", screen_height + 2u, i);
	}
	// Right wall
	for (std::uint8_t i = 1u; i <= screen_height + 1u; i++) {
		std::print("\x1b[{};{}H#", i, screen_width + 1u);
	}
}

void space_invaders() {
	// Initialize from file
	constexpr std::uint8_t num_alien_rows = 5u;
	constexpr std::uint8_t num_alien_columns = 10u;
	Swarm swarm(num_alien_rows, num_alien_columns);
	Direction swarm_direction = Direction::Right;
	Cannon cannon(cannon_starting_position);
	Direction cannon_direction = Direction::Left;

	// Game loop
	using time_point = std::chrono::time_point<std::chrono::steady_clock>;
	time_point last_frame = std::chrono::steady_clock::now();
	bool has_swarm_reached_bottom = false;
	while (!has_swarm_reached_bottom) {
		// Time calculation
		time_point current_frame = std::chrono::steady_clock::now();
		float delta_time_seconds = (std::chrono::duration<float>(current_frame - last_frame)).count();
		last_frame = current_frame;

		// Check for input in a non-blocking manner

		// Process data
		move_swarm(swarm, swarm_direction, delta_time_seconds);
		move_cannon(cannon, cannon_direction, delta_time_seconds);
		update_swarm_direction(swarm, swarm_direction);
		update_cannon_direction(cannon, cannon_direction);
		has_swarm_reached_bottom = check_swarm_reached_bottom(swarm);

		// Render visuals
		clear_screen();
		render_border();
		render_swarm(swarm);
		render_cannon(cannon);
	}
	// Output results to file

	// Cleanup
}

} // anonymous namespace

