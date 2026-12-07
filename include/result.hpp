/**
 * @file result.hpp
 * @brief Output final game results to a file.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include <filesystem>
#include <cstdint>

/**
 * @brief Write the final game results to a formatted text file.
 * @param[in] path The output file path.
 * @param[in] elapsed_time_seconds The number of seconds the game ran for.
 * @param[in] player_score The player's final score.
 * @param[in] player_aliens_eliminated The player's number of aliens eliminated.
 * @param[in] player_rounds_cleared The number of rounds cleared by the player.
 */
void write_results_to_file(
    const std::filesystem::path& path,
    const double elapsed_time_seconds,
    const std::uint32_t player_score,
    const std::uint32_t player_aliens_eliminated,
    const std::uint32_t player_rounds_cleared);

