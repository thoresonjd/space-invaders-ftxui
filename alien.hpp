/**
 * @file alien.hpp
 * @brief An alien invader.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include "grid.hpp"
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
     * @brief The species of the alien.
     */
    Species species;

    /**
     * @brief The position of the alien.
     */
    Coordinate position;

public:

    /**
     * @brief Construct an Alien object.
     * @param[in] alien_species The type/species of the alien.
     * @param[in] alien_position The alien's starting position.
     */
    Alien(
        const Species alien_species, const Coordinate alien_position) noexcept;

    /**
     * @brief Move the alien in the provided direction.
     * @param[in] direction The direction in which to move the alien.
     */
    void move(const Direction direction) noexcept;

    /**
     * @brief If the given position collides with the alien, kill the alien.
     * @return True if the alien collides with the position, false otherwise.
     */
    bool collide(const Coordinate other_position) const noexcept;

    /**
     * @brief Retrieve the species of the alien.
     * @return The alien's species.
     */
    Species get_species() const noexcept;

    /**
     * @brief Retrieve the current position of the alien.
     * @return The coordinate of the alien within the grid.
     */
    Coordinate get_position() const noexcept;
};

