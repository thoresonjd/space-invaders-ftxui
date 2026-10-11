/**
 * @file swarm.cpp
 * @brief A swarm of alien invaders.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "swarm.hpp"
#include "coordinate.hpp"
#include "direction.hpp"
#include <cassert>
#include <cstdint>
#include <cstdlib>

namespace {

/**
 * @brief The minimum number of rows in the alien swarm.
 */
constexpr std::uint8_t min_swarm_rows = 3u;

/**
 * @brief The maximum number of rows in the alien swarm.
 */
constexpr std::uint8_t max_swarm_rows = static_cast<std::uint8_t>(
    max_world_coordinate / 4u);

/**
 * @brief The minimum number of columns in the alien swarm.
 */
constexpr std::uint8_t min_swarm_columns = 1u;

/**
 * @brief The maximum number of columns in the alien swarm.
 */
constexpr std::uint8_t max_swarm_columns = static_cast<std::uint8_t>(
    max_world_coordinate / 4u);

/**
 * @brief The total width of the world the swarm occupies.
 *
 * Used to offset the aliens within the swarm along the x-axis.
 * Measured from 0.0 to 1.0 (percentage).
 */
constexpr float swarm_world_occupancy_x = 0.6f;

/**
 * @brief The total height of the world the swarm occupies.
 *
 * Used to offset the aliens within the swarm along the y-axis.
 * Measured from 0.0 to 1.0 (percentage).
 */
constexpr float swarm_world_occupancy_y = 0.4f;

/**
 * @brief The offset/margin of the swarm within world space.
 */
constexpr float swarm_world_offset = 0.1f;

} // anonymous namespace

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

    // Calculate alien offsets
    float world_range = max_world_coordinate - min_world_coordinate;
    float offset_x = (world_range * swarm_world_occupancy_x)
        / static_cast<float>(num_swarm_columns - 1u);
    float offset_y = (world_range * swarm_world_occupancy_y)
        / static_cast<float>(num_swarm_rows - 1u);
    float start = min_world_coordinate + (world_range * swarm_world_offset);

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
        for (std::uint8_t col = 0u; col < num_swarm_columns; col++) {
            WorldCoordinate position = {
                .x = start + static_cast<float>(col) * offset_x,
                .y = start + static_cast<float>(row) * offset_y
            };
            aliens.emplace_back(species, position);
        }
    }
}

void Swarm::move(
    const Direction direction, const float delta_time_seconds
) noexcept {
    assert(delta_time_seconds > 0.0f);
    for (Alien& alien : aliens) {
        alien.move(direction, delta_time_seconds);
    }
}

void Swarm::descend() noexcept {
    for (Alien& alien : aliens) {
        alien.descend();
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

WorldCoordinate Swarm::get_alien_position(
    const std::uint8_t row, const std::uint8_t column
) const noexcept {
    assert(row < num_rows && column < num_columns);
    return aliens[static_cast<std::size_t>(row + column * num_rows)]
        .get_position();
}

WorldCoordinate Swarm::get_topleft_position() const noexcept {
    assert(aliens.size());
    return aliens[0].get_position();
}

WorldCoordinate Swarm::get_bottomright_position() const noexcept {
    assert(aliens.size() && num_rows && num_columns);
    return aliens[num_rows * num_columns - 1u].get_position();
}
