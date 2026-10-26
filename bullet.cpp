/**
 * @file bullet.cpp
 * @brief A projectile that an entity may fire.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "bullet.hpp"
#include "coordinate.hpp"
#include "direction.hpp"

Bullet::Bullet(const Category bullet_category) noexcept
    : category(bullet_category) {}

void Bullet::fire(const WorldCoordinate starting_position) noexcept {
    set_position(starting_position);
    set_active_status(true);
}

void Bullet::move(
    const Direction direction, const float delta_time_seconds
) noexcept {
    const float velocity = movement_speed * delta_time_seconds;
    switch(direction) {
        case Direction::Up:
            position.y -= velocity;
            if (position.y < min_world_coordinate) {
                position.y = min_world_coordinate;
                set_active_status(false);
            }
            break;
        case Direction::Down:
            position.y += velocity;
            if (position.y > max_world_coordinate) {
                position.y = max_world_coordinate;
                set_active_status(false);
            }
            break;
        case Direction::Left:  break;
        case Direction::Right: break;
    }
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

void Bullet::set_position(const WorldCoordinate new_position) noexcept {
    position = new_position;
}

void Bullet::set_active_status(const bool is_active) noexcept {
    is_in_flight = is_active;
}
