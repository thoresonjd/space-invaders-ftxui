/**
 * @file swarm.cpp
 * @brief A swarm of alien invaders.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "swarm.hpp"
#include "grid.hpp"
#include "direction.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <random>

Swarm::Swarm(
    const std::uint8_t num_swarm_rows, const std::uint8_t num_swarm_cols
) noexcept: num_rows(num_swarm_rows), num_cols(num_swarm_cols) {
    populate(num_rows, num_cols);
}

void Swarm::populate(
    const std::uint8_t num_swarm_rows, const std::uint8_t num_swarm_cols
) noexcept {
    // Input configuration is validated before the swarm is initialized
    assert(num_swarm_rows >= min_swarm_rows);
    assert(num_swarm_rows <= max_swarm_rows);
    assert(num_swarm_cols >= min_swarm_cols);
    assert(num_swarm_cols <= max_swarm_cols);
    aliens.reserve(
        static_cast<std::size_t>(num_swarm_rows * num_swarm_cols));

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
        for (std::uint8_t col = 0u; col < num_swarm_cols; col++) {
            Coordinate position = {
                .x = static_cast<std::uint8_t>(
                    col + swarm_grid_offset + col_offset),
                .y = static_cast<std::uint8_t>(
                    row + swarm_grid_offset + row_offset)
            };
            col_offset++;
            aliens.emplace_back(species, position);
        }
        row_offset++;
    }
}

void Swarm::advance() noexcept {
    const std::uint8_t left_x_coord = get_left().x;
    const std::uint8_t right_x_coord = get_right().x;
    constexpr std::uint8_t max_x_coord = grid_width - 1u;
    if (direction == Direction::Right && right_x_coord >= max_x_coord) {
        direction = Direction::Down;
        move_aliens();
        direction = Direction::Left;
    } else if (direction == Direction::Left && left_x_coord == 0u) {
        direction = Direction::Down;
        move_aliens();
        direction = Direction::Right;
    } else {
        move_aliens();
    }
}

void Swarm::move_aliens() noexcept {
    for (Alien& alien : aliens) {
        alien.move(direction);
    }
}

Alien::Species Swarm::kill_alien(const Coordinate& position) noexcept {
    auto alien_located = [position](Alien& alien) {
        Coordinate alien_pos = alien.get_position();
        return alien_pos == position;
    };
    auto it = std::find_if(aliens.begin(), aliens.end(), alien_located);
    if (it != aliens.end()) {
        const Alien::Species species = it->get_species();
        aliens.erase(it);
        return species;
    }
    return Alien::Species::None;
}

bool Swarm::has_reached_bottom() const noexcept {
    if (aliens.empty()) {
        return false;
    }
    return get_bottom().y >= grid_height - 1u;
}

void Swarm::repopulate() noexcept {
    assert(aliens.empty());
    populate(num_rows, num_cols);
    direction = Direction::Right;
}

Coordinate Swarm::get_random_unobstructed_alien_position() const noexcept {
    if (aliens.empty()) {
        return {
            .x = grid_width,
            .y = grid_height
        };
    }

    // Get highest y coordinate for each column
    std::array<std::uint8_t, grid_width> highest_y_coords;
    highest_y_coords.fill(grid_height);
    for (const Alien& alien : aliens) {
        const Coordinate alien_pos = alien.get_position();
        if (highest_y_coords[alien_pos.x] == grid_height
            || alien_pos.y > highest_y_coords[alien_pos.x]) {
            highest_y_coords[alien_pos.x] = alien_pos.y;
        }
    }

    // Get overall position of the lowest aliens (highest y coordinate)
    std::array<Coordinate, grid_width> unobstructed;
    std::size_t unobstructed_count = 0u;
    for (std::size_t x = 0u; x < grid_width; x++) {
        if (highest_y_coords[x] != grid_height) {
            unobstructed[unobstructed_count++] = {
                .x = static_cast<std::uint8_t>(x),
                .y = highest_y_coords[x]
            };
        }
    }

    // Get random lowest alien
    thread_local std::mt19937 engine(std::random_device{}());
    std::uniform_int_distribution<std::size_t> distribution(
        0u, unobstructed_count - 1u);
    return unobstructed[distribution(engine)];
}

std::size_t Swarm::get_size() const noexcept {
    return aliens.size();
}

Alien::Species Swarm::get_alien_species(
    const std::size_t index
) const noexcept {
    assert(index < aliens.size());
    return aliens[index].get_species();
}

Coordinate Swarm::get_alien_position(const std::size_t index) const noexcept {
    assert(index < aliens.size());
    return aliens[index].get_position();
}

Coordinate Swarm::get_bottom() const noexcept {
    assert(!aliens.empty());
    return aliens[aliens.size() - 1u].get_position();
}

Coordinate Swarm::get_left() const noexcept {
    assert(!aliens.empty());
    constexpr std::uint8_t max = std::numeric_limits<std::uint8_t>::max();
    Coordinate left = { .x = max, .y = max };
    for (const Alien& alien : aliens) {
        Coordinate alien_position = alien.get_position();
        if (alien_position.x < left.x) {
            left = alien_position;
        }
    }
    return left;
}

Coordinate Swarm::get_right() const noexcept {
    assert(!aliens.empty());
    Coordinate right = { .x = 0u, .y = 0u };
    for (const Alien& alien : aliens) {
        Coordinate alien_position = alien.get_position();
        if (alien_position.x > right.x) {
            right = alien_position;
        }
    }
    return right;
}
