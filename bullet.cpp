/**
 * @file bullet.cpp
 * @brief A projectile that an entity may fire.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "bullet.hpp"
#include "coordinate.hpp"
#include "direction.hpp"

namespace {

/**
 * @brief The base movement speed of the cannon in world units per second.
 */
constexpr float movement_speed = max_world_coordinate * 0.5f;

} // anonymous namespace

Bullet::Bullet(const Category bullet_category) noexcept
    : category(bullet_category) {}

void Bullet::move(
    const Direction direction, const float delta_time_seconds
) noexcept {
    const float velocity = movement_speed * delta_time_seconds;
    switch(direction) {
        case Direction::Up:   position.y -= velocity; break;
        case Direction::Down: position.y += velocity; break;
        case Direction::Left:  break;
        case Direction::Right: break;
    }
}

void Bullet::set_position(const WorldCoordinate starting_position) noexcept {
    position = starting_position;
}

void Bullet::set_active_status(const bool is_active) noexcept {
    is_in_flight = is_active;
}

bool Bullet::is_active() const noexcept {
    return is_in_flight;
}

Bullet::Category Bullet::get_category() const noexcept {
    return category;
}

WorldCoordinate Bullet::get_position() const noexcept {
    return position;
}
