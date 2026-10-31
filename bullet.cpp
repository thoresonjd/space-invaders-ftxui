/**
 * @file bullet.cpp
 * @brief A projectile that an entity may fire.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "bullet.hpp"
#include "grid.hpp"

void Bullet::fire(const Coordinate starting_position) noexcept {
    set_position(starting_position);
    set_active_status(true);
}

void Bullet::deactivate() noexcept {
    is_in_flight = false;
}

bool Bullet::is_active() const noexcept {
    return is_in_flight;
}

Coordinate Bullet::get_position() const noexcept {
    return position;
}

void Bullet::set_position(const Coordinate new_position) noexcept {
    position = new_position;
}

void Bullet::set_active_status(const bool is_active) noexcept {
    is_in_flight = is_active;
}

void CannonBullet::move() noexcept {
    if (!is_in_flight) {
        return;
    }
    if (position.y == 0u) {
        set_active_status(false);
    }
    else if (position.y > 0u) {
        position.y--;
    }
}

void AlienBullet::move() noexcept {
    if (!is_in_flight) {
        return;
    }
    if (position.y == grid_height - 1u) {
        set_active_status(false);
    }
    else if (position.y < grid_height - 1u) {
        position.y++;
    }
}

