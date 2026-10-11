/**
 * @file swarm.hpp
 * @brief A swarm of alien invaders.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once
#ifndef SWARM_HPP
#define SWARM_HPP

#include "alien.hpp"
#include "coordinate.hpp"
#include "direction.hpp"
#include <cstdint>
#include <vector>

/**
 * @brief A collective swarm of invading aliens.
 */
class Swarm {
private:

    /**
     * @brief The underlying collection of aliens within the swarm.
     */
    std::vector<Alien> aliens;

    /**
     * @brief The number of rows comprising the swarm.
     */
    std::uint8_t num_rows;

    /**
     * @brief The number of columns comprising the swarm.
     */
    std::uint8_t num_columns;

    /**
     * @brief Create a swarm of alien invaders.
     *
     * Each alien in the swarm occupies a cell in a grid of rows and columns.
     *
     * A swarm is comprised of sections, and the number of sections is equal to
     * the number of alien types in the swarm. Each section contains one or more
     * rows and is comprised of a single alien type.
     *
     * Aliens within the swarm are separated by an offset, which is determined
     * dyncamically based on the size of the swarm relative to world space.
     *
     * @param[in] num_swarm_rows The number of rows comprising the swarm.
     * @param[in] num_swarm_columns The number of columns comprising the swarm.
     * @return A collection of Alien objects: a Swarm.
     */
    void initialize(
        const std::uint8_t num_rows, const std::uint8_t num_columns) noexcept;

public:

    /**
     * @brief Construct a Swarm object.
     * @param[in] num_swarm_rows The number of rows comprising the swarm
     * @param[in] num_swarm_columns The number of columns comprising the swarm
     */
    Swarm(
        const std::uint8_t num_swarm_rows,
        const std::uint8_t num_swarm_columns) noexcept;

    /**
     * @brief Collectively move the aliens within the swarm in the provided direction.
     * @param[in] direction The direction in which to move the swarm.
     * @param[in] delta_time_seconds The seconds that it takes to move.
     */
    void move(
        const Direction direction, const float delta_time_seconds) noexcept;

    /**
     * @brief Descend the swarm downward.
     */
    void descend() noexcept;

    /**
     * @brief Retrieve the number of rows within the swarm.
     * @return The number of rows.
     */
    std::uint8_t get_rows() const noexcept;

    /**
     * @brief Retrieve the number of columns within the swarm.
     * @return The number of columns.
     */
    std::uint8_t get_columns() const noexcept;

    /**
     * @brief Retrieve the species of an alien within the swarm.
     * @param[in] row The row of the alien.
     * @param[in] column The column of the alien.
     * @return The alien's species.
     */
    Alien::Species get_alien_species(
        const std::uint8_t row, const std::uint8_t column) const noexcept;

    /**
     * @brief Retrieve the position of an alien within the swarm.
     * @param[in] row The row of the alien.
     * @param[in] column The column of the alien.
     * @return The alien's position.
     */
    WorldCoordinate get_alien_position(
        const std::uint8_t row, const std::uint8_t column) const noexcept;

    /**
     * @brief Retrieve the position of the swarm's top-left-most alien.
     * @return The world space coordinate of the top left alien.
     */
    WorldCoordinate get_topleft_position() const noexcept;

    /**
     * @brief Retrieve the position of the swarm's bottom-right-most alien.
     * @return The world space coordinate of the bottom right alien.
     */
    WorldCoordinate get_bottomright_position() const noexcept;
};

#endif // SWARM_HPP

