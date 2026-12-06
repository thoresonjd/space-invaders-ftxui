/**
 * @file cannon.cpp
 * @brief A cannon.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "cannon.hpp"
#include "grid.hpp"
#include "direction.hpp"

Cannon::Cannon(const Coordinate cannon_position) noexcept
    : position(cannon_position),
      original_position(cannon_position)
{}

void Cannon::move(const Direction direction) noexcept {
    switch (direction) {
        case Direction::Left:
            if (position.x > 0u) {
                position.x--;
            }
            break;
        case Direction::Right:
            if (position.x < grid_width - 1u) {
                position.x++;
            }
            break;
        case Direction::Up:   break;
        case Direction::Down: break;
        case Direction::None: break;
    }
}

void Cannon::reset_position() noexcept {
    position = original_position;
}

Coordinate Cannon::get_position() const noexcept {
    return position;
}
