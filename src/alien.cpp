/**
 * @file alien.cpp
 * @brief An alien invader.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include <alien.hpp>
#include <grid.hpp>
#include <direction.hpp>
#include <cassert>

Alien::Alien(
    const Species alien_species,
    const Coordinate starting_position
) noexcept
    : species(alien_species),
      position(starting_position)
{
    assert(alien_species != Species::None);
}

std::uint8_t Alien::species_to_score(const Species species) noexcept {
    return static_cast<std::uint8_t>(species);
}

void Alien::move(const Direction direction) noexcept {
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
        case Direction::Down:
            if (position.y < grid_height - 1u) {
                position.y++;
            }
            break;
        case Direction::Up:   break;
        case Direction::None: break;
    }
}

Alien::Species Alien::get_species() const noexcept {
    assert(species != Species::None);
    return species;
}

Coordinate Alien::get_position() const noexcept {
    return position;
}
