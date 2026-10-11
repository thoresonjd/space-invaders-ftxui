/**
 * @file cannon.cpp
 * @brief A cannon.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "cannon.hpp"
#include "coordinate.hpp"
#include "direction.hpp"
#include <cassert>

Cannon::Cannon(
    const WorldCoordinate cannon_position
) noexcept: position(cannon_position) {}

void Cannon::move(
    const Direction direction, const float delta_time_seconds
) noexcept {
    assert(delta_time_seconds > 0.0f);
    const float velocity =
        movement_speed * delta_time_seconds * movement_speed_magnifier;
    switch (direction) {
        case Direction::Left:
            position.x -= velocity;
            if (position.x < min_world_coordinate) {
                position.x = min_world_coordinate;
            }
            break;
        case Direction::Right:
            position.x += velocity;
            if (position.x > max_world_coordinate) {
                position.x = max_world_coordinate;
            }
            break;
        case Direction::Up:   break;
        case Direction::Down: break;
    }
}

WorldCoordinate Cannon::get_position() const noexcept {
    return position;
}
