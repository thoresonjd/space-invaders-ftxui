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
#include <thread>
#include <chrono>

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

/**
 * @brief The cannon controlled by the player.
 */
class Cannon {
public:

	/**
	 * @brief Enumeration of all directions in which the cannon can move.
	 */
	enum class Direction : std::uint8_t {
		Left  = 0u,
		Right = 1u
	};

private:

	/**
	 * @brief The cannon's position within the game grid.
	 */
	Coordinate position;

public:

	/**
	 * @brief Construct a Cannon object.
	 * @param[in] cannon_position The starting position of the cannon.
	 */
	explicit Cannon(const Coordinate cannon_position) noexcept;

	/**
	 * @brief Move the cannon in the provided direction.
	 * @param[in] direction The direction in which to move the cannon.
	 */
	void move(const Direction direction) noexcept;

	/**
	 * @brief Retrieve the cannon's current position.
	 * @return The cannon's position.
	 */
	Coordinate get_position() const noexcept;
};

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

Alien::Alien(const Species alien_species, const Coordinate alien_position, const Direction alien_direction) noexcept: species(alien_species), position(alien_position), direction(alien_direction) {}

void Alien::advance() noexcept {
	switch (direction) {
		case Direction::Left:  position.x--; break;
		case Direction::Right: position.x++; break;
		case Direction::Down:  position.y++; break;
	}
}

void Alien::set_direction(Direction alien_direction) noexcept {
	direction = alien_direction;
}

Alien::Species Alien::get_species() const noexcept {
	return species;
}

Coordinate Alien::get_position() const noexcept {
	return position;
}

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

Cannon::Cannon(const Coordinate cannon_position) noexcept: position(cannon_position) {}

void Cannon::move(const Direction direction) noexcept {
	switch (direction) {
		case Direction::Left: position.x--; break;
		case Direction::Right: position.x++; break;
	}
}

Coordinate Cannon::get_position() const noexcept {
	return position;
}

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

