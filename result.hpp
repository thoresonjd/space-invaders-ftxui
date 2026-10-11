/**
 * @file result.hpp
 * @brief Output final game results to a file.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once
#ifndef RESULT_HPP
#define RESULT_HPP

#include <filesystem>

/**
 * @brief Write the final game results to a formatted text file.
 * @param[in] path The output file path.
 * @param[in] elapsed_time_seconds The number of seconds the game ran for.
 */
void write_results_to_file(
    const std::filesystem::path& path,
    const float elapsed_time_seconds,
    const std::uint32_t player_score,
    const std::uint32_t player_rounds_cleared,
    const std::uint32_t player_aliens_eliminated);

#endif // RESULT_HPP
