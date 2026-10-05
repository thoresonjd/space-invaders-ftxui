/**
 * @file cannon.cpp
 * @brief A cannon.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "cannon.hpp"
#include "coordinate.hpp"

Cannon::Cannon(const Coordinate cannon_position) noexcept: position(cannon_position) {}

void Cannon::move(const Direction direction) noexcept {
	switch (direction) {
		case Direction::Left: position.x--; break;
		case Direction::Right: position.x++; break;
	}
}

Coordinate Cannon::get_position() const noexcept {
	return position;
}
