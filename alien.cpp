/**
 * @file alien.cpp
 * @brief An alien invader.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "alien.hpp"
#include "coordinate.hpp"
#include "direction.hpp"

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

Alien::Alien(
    const Species alien_species, const WorldCoordinate alien_position
) noexcept: species(alien_species), position(alien_position) {}

void Alien::move(
    const Direction direction, const float delta_time_seconds
) noexcept {
    const float velocity = horizontal_movement_speed * delta_time_seconds;
    switch (direction) {
        case Direction::Left:  position.x -= velocity; break;
        case Direction::Right: position.x += velocity; break;
        case Direction::Up:   break;
        case Direction::Down: break;
    }
}

void Alien::descend() noexcept {
    position.y += vertical_drop;
}

Alien::Species Alien::get_species() const noexcept {
    return species;
}

WorldCoordinate Alien::get_position() const noexcept {
    return position;
}
