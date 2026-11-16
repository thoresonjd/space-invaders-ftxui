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
    is_in_flight = true;
}

void Bullet::deactivate() noexcept {
    is_in_flight = false;
}

bool Bullet::is_active() const noexcept {
    return is_in_flight;
}

void Bullet::set_position(const Coordinate new_position) noexcept {
    position = new_position;
}

Coordinate Bullet::get_position() const noexcept {
    return position;
}

void CannonBullet::move() noexcept {
    if (!is_active()) {
        return;
    }
    Coordinate bullet_position = get_position();
    if (bullet_position.y == 0u) {
        deactivate();
    }
    else if (bullet_position.y > 0u) {
        bullet_position.y--;
        set_position(bullet_position);
    }
}

void AlienBullet::move() noexcept {
    if (!is_active()) {
        return;
    }
    Coordinate bullet_position = get_position();
    if (bullet_position.y == grid_height - 1u) {
        deactivate();
    }
    else if (bullet_position.y < grid_height - 1u) {
        bullet_position.y++;
        set_position(bullet_position);
    }
}

