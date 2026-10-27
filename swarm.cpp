/**
 * @file swarm.cpp
 * @brief A swarm of alien invaders.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "swarm.hpp"
#include "grid.hpp"
#include "direction.hpp"
#include <cassert>
#include <cstdint>
#include <cstdlib>

Swarm::Swarm(
    const std::uint8_t num_swarm_rows,
    const std::uint8_t num_swarm_columns
) noexcept: num_rows(num_swarm_rows), num_columns(num_swarm_columns) {
    initialize(num_rows, num_columns);
}

void Swarm::initialize(
    const std::uint8_t num_swarm_rows,
    const std::uint8_t num_swarm_columns
) noexcept {
    assert(num_swarm_rows >= min_swarm_rows);
    assert(num_swarm_rows <= max_swarm_rows);
    assert(num_swarm_columns >= min_swarm_columns);
    assert(num_swarm_columns <= max_swarm_columns);
    aliens.reserve(
        static_cast<std::size_t>(num_swarm_rows * num_swarm_columns));

    // Calculate sections
    const std::uint8_t section_base = static_cast<std::uint8_t>(
        num_swarm_rows / min_swarm_rows);
    const std::uint8_t section_remainder = static_cast<std::uint8_t>(
        num_swarm_rows % min_swarm_rows);
    std::uint8_t section = 0u;
    std::uint8_t section_rows_remaining = static_cast<std::uint8_t>(
        section_base + (section < section_remainder));

    // Populate swarm
    std::uint8_t row_offset = 0u;
    for (std::uint8_t row = 0u; row < num_swarm_rows; row++) {
        if (!section_rows_remaining) {
            section++;
            section_rows_remaining = static_cast<std::uint8_t>(
                section_base + (section < section_remainder));
        }
        section_rows_remaining--;
        Alien::Species species;
        if (section == 0u) {
            species = Alien::Species::Squid;
        } else if (section == 1u) {
            species = Alien::Species::Crab;
        } else {
            species = Alien::Species::Octopus;
        }
        std::uint8_t col_offset = 0u;
        for (std::uint8_t col = 0u; col < num_swarm_columns; col++) {
            Coordinate position = {
                .x = static_cast<std::uint8_t>(col + swarm_grid_offset + col_offset),
                .y = static_cast<std::uint8_t>(row + swarm_grid_offset + row_offset)
            };
            col_offset++;
            aliens.emplace_back(species, position);
        }
        row_offset++;
    }
}

void Swarm::move(const Direction direction) noexcept {
    for (Alien& alien : aliens) {
        alien.move(direction);
    }
}

std::uint8_t Swarm::get_rows() const noexcept {
    return num_rows;
}

std::uint8_t Swarm::get_columns() const noexcept {
    return num_columns;
}

Alien::Species Swarm::get_alien_species(
    const std::uint8_t row, const std::uint8_t column
) const noexcept {
    assert(row < num_rows && column < num_columns);
    return aliens[static_cast<std::size_t>(row + column * num_rows)]
        .get_species();
}

Coordinate Swarm::get_alien_position(
    const std::uint8_t row, const std::uint8_t column
) const noexcept {
    assert(row < num_rows && column < num_columns);
    return aliens[static_cast<std::size_t>(row + column * num_rows)]
        .get_position();
}

Coordinate Swarm::get_topleft_position() const noexcept {
    assert(aliens.size());
    return aliens[0].get_position();
}

Coordinate Swarm::get_bottomright_position() const noexcept {
    assert(aliens.size() && num_rows && num_columns);
    return aliens[num_rows * num_columns - 1u].get_position();
}
