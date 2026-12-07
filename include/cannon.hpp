/**
 * @file cannon.hpp
 * @brief A cannon.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include <grid.hpp>
#include <direction.hpp>
#include <cstdint>

/**
 * @brief The cannon controlled by the player.
 */
class Cannon {
private:

    /**
     * @brief The cannon's position within the game grid.
     */
    Coordinate position;

    /**
     * @brief The cannon's original starting position.
     */
    Coordinate original_position;

public:

    /**
     * @brief Construct a Cannon object.
     * @param[in] cannon_position The starting position of the cannon.
     */
    explicit Cannon(const Coordinate cannon_position) noexcept;

    /**
     * @brief Move the cannon in the provided direction.
     * @param[in] direction The direction in which to move the cannon.
     */
    void move(const Direction direction) noexcept;

    /**
     * @brief Reset the cannon's position to its original starting position.
     */
    void reset_position() noexcept;

    /**
     * @brief Retrieve the cannon's current position.
     * @return The coordinate of the cannon within the game grid.
     */
    Coordinate get_position() const noexcept;
};

