/**
 * @file bullet.cpp
 * @brief A projectile that an entity may fire.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "bullet.hpp"
#include "grid.hpp"

void Bullet::fire(const Coordinate starting_position) noexcept {
    position = starting_position;
    is_in_flight = true;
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

void CannonBullet::move() noexcept {
    if (!is_in_flight) {
        return;
    }
    if (position.y == 0u) {
        deactivate();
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
        deactivate();
    }
    else if (position.y < grid_height - 1u) {
        position.y++;
    }
}

