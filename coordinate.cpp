/**
 * @file coordinate.cpp
 * @brief Two-dimensional world space and screen space coordinate systems.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "coordinate.hpp"
#include <algorithm>
#include <cstdint>

ScreenCoordinate world_to_screen(
    const WorldCoordinate& world_coordinate,
    const std::uint8_t& screen_width,
    const std::uint8_t& screen_height
) {
    WorldCoordinate normalized = {
        .x = (world_coordinate.x - min_world_coordinate)
            / (max_world_coordinate - min_world_coordinate),
        .y = (world_coordinate.y - min_world_coordinate)
            / (max_world_coordinate - min_world_coordinate)
    };
    normalized.x = std::clamp(normalized.x, 0.0f, 1.0f);
    normalized.y = std::clamp(normalized.y, 0.0f, 1.0f);
    ScreenCoordinate screen_coordinate = {
        .x = static_cast<std::uint8_t>(
            normalized.x * static_cast<float>(screen_width)),
        .y = static_cast<std::uint8_t>(
            normalized.y * static_cast<float>(screen_height))
    };
    return screen_coordinate;
}

