/**
 * @file cannon.cpp
 * @brief A cannon.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "cannon.hpp"
#include "direction.hpp"
#include "coordinate.hpp"

namespace {

/**
 * @brief The base movement speed of the cannon in world units per second.
 */
constexpr float movement_speed = max_world_coordinate * 0.3f;

} // anonymous namespace

Cannon::Cannon(const WorldCoordinate cannon_position) noexcept: position(cannon_position) {}

void Cannon::move(const Direction direction, const float delta_time_seconds) noexcept {
	const float velocity = movement_speed * delta_time_seconds;
	// TODO: check world bounds here
	switch (direction) {
		case Direction::Left:  position.x -= velocity; break;
		case Direction::Right: position.x += velocity; break;
	}
}

WorldCoordinate Cannon::get_position() const noexcept {
	return position;
}
