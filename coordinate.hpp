/**
 * @file coordinate.hpp
 * @brief Two-dimensional world space and screen space coordinate systems.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once
#ifndef COORDINATE_HPP
#define COORDINATE_HPP

#include <cstdint>

/**
 * @brief The minimum possible value of a two-dimensional world coordinate.
 */
constexpr float min_world_coordinate = 0.0f;

/**
 * @brief The maximum possible value of a two-dimensional world coordinate.
 */
constexpr float max_world_coordinate = 100.0f;

/**
 * @brief A coordinate within two-dimensional world space.
 */
struct WorldCoordinate {

    /**
     * @brief The horizontal component of the coordinate.
     */
    float x;

    /**
     * @brief The vertical component of the coordinate.
     */
    float y;

};

/**
 * @brief A coordinate in screen space.
 */
struct ScreenCoordinate {

    /**
     * @brief The horizontal component of the coordinate.
     */
    std::uint8_t x;

    /**
     * @brief The vertical component of the coordinate.
     */
    std::uint8_t y;

};

/**
 * @brief Convert world space coordinates to screen space coordinates.
 * @param[in] world_coordinate The coordinate in world space.
 * @param[in] screen_width The width of the screen.
 * @param[in] screen_height The height of the screen.
 * @return The coordinate in screen space.
 */
ScreenCoordinate world_to_screen(
    const WorldCoordinate& world_coordinate,
    const std::uint8_t& screen_width,
    const std::uint8_t& screen_height);

#endif // COORDINATE_HPP
