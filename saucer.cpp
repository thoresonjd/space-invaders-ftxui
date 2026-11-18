/**
 * @file saucer.cpp
 * @brief A flying saucer.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "saucer.hpp"
#include "grid.hpp"
#include "direction.hpp"
#include <cassert>

void Saucer::move() noexcept {
    switch (direction) {
        case Direction::Left:
            if (position.x > 0u) {
                position.x--;
            } else {
                deactivate();
            }
            break;
        case Direction::Right:
            if (position.x < grid_width - 1u) {
                position.x++;
            } else {
                deactivate();
            }
            break;
        case Direction::Down: break;
        case Direction::Up:   break;
        case Direction::None: break;
    }
}

void Saucer::deactivate() noexcept {
    is_in_flight = false;
}

void Saucer::activate() noexcept {
    if (direction == Direction::Left) {
        position = top_left;
        direction = Direction::Right;
    } else if (direction == Direction::Right) {
        position = top_right;
        direction = Direction::Left;
    }
    is_in_flight = true;
}

bool Saucer::is_active() const noexcept {
    return is_in_flight;
}

Coordinate Saucer::get_position() const noexcept {
    return position;
}

std::uint8_t Saucer::get_score() const noexcept {
    return score;
}
