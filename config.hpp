/**
 * @file config.hpp
 * @brief Configuration file utilities.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once
#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <cstdint>
#include <filesystem>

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
 * @brief Parse the Space Invaders configuration from a file.
 *
 * If the configuration file is invalid in any way, a default configuration is
 * used instead.
 *
 * @param[in] path The configuration file path.
 * @return The structure containing the parsed configuration data.
 */
SpaceInvadersConfig parse_config(const std::filesystem::path& path);

#endif // CONFIG_HPP
