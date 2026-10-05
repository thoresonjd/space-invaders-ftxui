/**
 * @file alien.cpp
 * @brief An alien invader.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "alien.hpp"
#include "coordinate.hpp"

Alien::Alien(const Species alien_species, const Coordinate alien_position, const Direction alien_direction) noexcept: species(alien_species), position(alien_position), direction(alien_direction) {}

void Alien::advance() noexcept {
	switch (direction) {
		case Direction::Left:  position.x--; break;
		case Direction::Right: position.x++; break;
		case Direction::Down:  position.y++; break;
	}
}

void Alien::set_direction(Direction alien_direction) noexcept {
	direction = alien_direction;
}

Alien::Species Alien::get_species() const noexcept {
	return species;
}

Coordinate Alien::get_position() const noexcept {
	return position;
}
