/**
 * @file cannon.hpp
 * @brief A cannon.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once
#ifndef CANNON_HPP
#define CANNON_HPP

#include "coordinate.hpp"
#include "direction.hpp"
#include <cstdint>

/**
 * @brief The cannon controlled by the player.
 */
class Cannon {
private:

    /**
     * @brief The base movement speed of the cannon in world units per second.
     */
    static constexpr float movement_speed = max_world_coordinate * 0.3f;

    /**
     * TEMP:
     * @brief The degree in which to magnify the movement speed.
     *
     * Currently, the input is solely based on STDIN, so this is necessary to
     * combat the key rate limiting (WSL).
     */
    #ifdef __linux__
    static constexpr float movement_speed_magnifier = 250.0f;
    #elifdef _MSC_VER
    static constexpr float movement_speed_magnifier = 10.0f;
    #endif

    /**
     * @brief The cannon's position within the game grid.
     */
    WorldCoordinate position;

public:

    /**
     * @brief Construct a Cannon object.
     * @param[in] cannon_position The starting position of the cannon.
     */
    explicit Cannon(const WorldCoordinate cannon_position) noexcept;

    /**
     * @brief Move the cannon in the provided direction.
     * @param[in] direction The direction in which to move the cannon.
     * @param[in] delta_time_seconds The seconds that it takes to move.
     */
    void move(
        const Direction direction, const float delta_time_seconds) noexcept;

    /**
     * @brief Retrieve the cannon's current position.
     * @return The coordiante of the cannon in world space.
     */
    WorldCoordinate get_position() const noexcept;
};

#endif // CANNON_HPP
