/**
 * @file alien.cpp
 * @brief An alien invader.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "alien.hpp"
#include "world.hpp"

namespace {

/**
 * @brief The base horizontal movement speed of an alien in units per second.
 */
constexpr float horizontal_movement_speed = max_world_coordinate * 0.1f;

/**
 * @brief The number of fixed world space units to shift downward by.
 */
constexpr float vertical_drop = max_world_coordinate * 0.05f;

} // anonymous namespace

Alien::Alien(const Species alien_species, const Coordinate2D alien_position) noexcept: species(alien_species), position(alien_position) {}

void Alien::move(const Direction direction, const float delta_time_seconds) noexcept {
	// TODO: check world bounds here
	switch (direction) {
		case Direction::Left: {
			const float velocity = horizontal_movement_speed * delta_time_seconds;
			position.x -= velocity;
			break;
		}
		case Direction::Right: {
			const float velocity = horizontal_movement_speed * delta_time_seconds;
			position.x += velocity;
			break;
		}
		case Direction::Down: {
			// TODO: reconsider the downward movement
			position.y += vertical_drop;
			break;
		}
	}
}

Alien::Species Alien::get_species() const noexcept {
	return species;
}

Coordinate2D Alien::get_position() const noexcept {
	return position;
}
