/**
 * @file alien.cpp
 * @brief An alien invader.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "alien.hpp"
#include "coordinate.hpp"
#include "direction.hpp"
#include <cassert>

Alien::Alien(
    const Species alien_species, const WorldCoordinate alien_position
) noexcept: species(alien_species), position(alien_position) {}

void Alien::move(
    const Direction direction, const float delta_time_seconds
) noexcept {
    assert(delta_time_seconds > 0.0f);
    const float velocity = horizontal_movement_speed * delta_time_seconds;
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

void Alien::descend() noexcept {
    assert(vertical_drop > 0.0f);
    position.y += vertical_drop;
}

Alien::Species Alien::get_species() const noexcept {
    return species;
}

WorldCoordinate Alien::get_position() const noexcept {
    return position;
}
