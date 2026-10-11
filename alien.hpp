/**
 * @file alien.hpp
 * @brief An alien invader.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once
#ifndef ALIEN_HPP
#define ALIEN_HPP

#include "coordinate.hpp"
#include "direction.hpp"
#include <cstdint>

/**
 * @brief An alien invader.
 */
class Alien {
public:

    /**
     * @brief Enumeration of all alien species, each with a corresponding score.
     *
     * A squid is worth 10 points, a crab is worth 20 points, and an octopus is
     * worth 30 points.
     */
    enum class Species : std::uint8_t {
        Squid   = 10u,
        Crab    = 20u,
        Octopus = 30u
    };

private:

    /**
     * @brief The base horizontal movement speed of an alien (units per second).
     */
    static constexpr float horizontal_movement_speed =
        max_world_coordinate * 0.1f;

    /**
     * @brief The number of fixed world space units to shift downward by.
     */
    static constexpr float vertical_drop = max_world_coordinate * 0.05f;

    /**
     * @brief The species of the alien.
     */
    Species species;

    /**
     * @brief The position of the alien.
     */
    WorldCoordinate position;

public:

    /**
     * @brief Construct an Alien object.
     * @param[in] alien_species The type/species of the alien.
     * @param[in] alien_position The alien's starting position.
     */
    Alien(
        const Species alien_species, const WorldCoordinate alien_position) noexcept;

    /**
     * @brief Move the alien in the provided direction.
     * @param[in] direction The direction in which to move the alien.
     * @param[in] delta_time_seconds The seconds that it takes to move.
     */
    void move(
        const Direction direction, const float delta_time_seconds) noexcept;

    /**
     * @brief Descend the alien downward.
     */
    void descend() noexcept;

    /**
     * @brief Retrieve the species of the alien.
     * @return The alien's species.
     */
    Species get_species() const noexcept;

    /**
     * @brief Retrieve the current position of the alien.
     * @return The coordinate of the alien in world space.
     */
    WorldCoordinate get_position() const noexcept;
};

#endif // ALIEN_HPP

