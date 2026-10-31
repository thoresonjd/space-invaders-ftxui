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
        None    = 0u,
        Squid   = 10u,
        Crab    = 20u,
        Octopus = 30u
    };

    /**
     * @brief Convert an alien species to a score value.
     * @param[in] species The alien species.
     * @return The alien's score value.
     */
    static std::uint8_t species_to_score(const Species species) noexcept;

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
     * @param[in] starting_position The alien's starting position.
     */
    Alien(
        const Species alien_species,
        const Coordinate starting_position) noexcept;

    /**
     * @brief Move the alien in the provided direction.
     * @param[in] direction The direction in which to move the alien.
     */
    void move(const Direction direction) noexcept;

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

