/**
 * @file cannon.cpp
 * @brief A cannon.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "cannon.hpp"
#include "grid.hpp"
#include "direction.hpp"
#include <cassert>

Cannon::Cannon(
    const Coordinate cannon_position
) noexcept: position(cannon_position) {}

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

bool Cannon::collide(const Coordinate other_position) noexcept {
    return position.x == other_position.x && position.y == other_position.y;
}

Coordinate Cannon::get_position() const noexcept {
    return position;
}
