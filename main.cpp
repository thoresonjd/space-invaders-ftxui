/**
 * @file main.cpp
 * @brief Space Invaders
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include <print>
#include <cstdint>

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

	// Game loop
		// Check for input in a non-blocking manner

		// Process data

		// Render visuals
		for (std::uint8_t i = 0u; i < grid_height; i++) {
			for (std::uint8_t j = 0u; j < grid_width; j++) {
				std::print("#");
			}
			std::println();
		}
	// Output results to file

	// Cleanup
}

} // anonymous namespace
