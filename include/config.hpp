/**
 * @file config.hpp
 * @brief Configuration file utilities.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>

/**
 * @brief Configuration data for Space Invaders.
 */
struct SpaceInvadersConfig {

    /**
     * @brief The number of starting lives the player has.
     */
    std::uint8_t num_player_lives;

    /**
     * @brief The number of rows in the invading alien swarm.
     */
    std::uint8_t num_swarm_rows;

    /**
     * @brief The number of columns in the invading alien swarm.
     */
    std::uint8_t num_swarm_cols;
};

/**
 * @brief The result of parsing the configuration file for Space Invaders.
 */
struct SpaceInvadersConfigResult {

    /**
     * @brief The Space Invaders configuration data.
     */
    SpaceInvadersConfig config;

    /**
     * @brief A warning, if any, after parsing the configuration.
     */
    std::optional<std::string> warning;
};

/**
 * @brief Parse the Space Invaders configuration from a file.
 *
 * If the configuration file is invalid in any way, a default configuration is
 * used instead.
 *
 * @param[in] path The configuration file path.
 * @return The structure containing the parsed configuration data and a warning
 *         if there was an issue parsing the configuration file.
 */
SpaceInvadersConfigResult parse_config(const std::filesystem::path& path);

