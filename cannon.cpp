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

namespace {

/**
 * @brief The base movement speed of the cannon in world units per second.
 */
constexpr float movement_speed = max_world_coordinate * 0.3f;

/**
 * TEMP:
 * @brief The degree in which to magnify the movement speed.
 *
 * Currently, the input is solely based on STDIN, so this is necessary to
 * combat the key rate limiting (WSL).
 */
#ifdef __linux__
constexpr float movement_speed_magnifier = 250.0f;
#elifdef _MSC_VER
constexpr float movement_speed_magnifier = 10.0f;
#endif

} // anonymous namespace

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
        case Direction::Left:  position.x -= velocity; break;
        case Direction::Right: position.x += velocity; break;
        case Direction::Up:   break;
        case Direction::Down: break;
    }
}

WorldCoordinate Cannon::get_position() const noexcept {
    return position;
}
