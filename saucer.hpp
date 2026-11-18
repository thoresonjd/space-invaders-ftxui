/**
 * @file saucer.hpp
 * @brief A flying saucer.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include "grid.hpp"
#include "direction.hpp"
#include <cstdint>

/**
 * @brief A flying saucer.
 */
class Saucer {
private:

    /**
     * @brief The saucer's score value.
     */
    static constexpr std::uint8_t score = 100u;

    /**
     * @brief The top left position of the grid.
     */
    static constexpr Coordinate top_left = { .x = 0u, .y = 0u };

    /**
     * @brief The top right position of the grid.
     */
    static constexpr Coordinate top_right = { .x = grid_width - 1u, .y = 0u };

    /**
     * @brief The position of the saucer.
     */
    Coordinate position = top_left;

    /**
     * @brief The saucer's current direction of travel.
     */
    Direction direction = Direction::Right;

    /**
     * @brief Whether the saucer is actively in flight.
     */
    bool is_in_flight = false;

public:

    /**
     * @brief Construct an Saucer object.
     */
    explicit Saucer() noexcept = default;

    /**
     * @brief Move the saucer in the provided direction.
     */
    void move() noexcept;

    /**
     * @brief Deactivate the saucer.
     */
    void deactivate() noexcept;

    /**
     * @brief Activate the saucer.
     */
    void activate() noexcept;

    /**
     * @brief Determine if the saucer is actively in flight.
     */
    bool is_active() const noexcept;

    /**
     * @brief Retrieve the current position of the saucer.
     * @return The coordinate of the saucer within the grid.
     */
    Coordinate get_position() const noexcept;

    /**
     * @brief Retrieve the saucer's score value.
     * @return The saucer's score.
     */
    std::uint8_t get_score() const noexcept;
};

