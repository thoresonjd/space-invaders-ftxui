/**
 * @file result.cpp
 * @brief Output final game results to a file.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "result.hpp"
#include <chrono>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <stdexcept>

namespace {

/**
 * @brief The output file header; the name of the game.
 */
const std::string output_header = "Space Invaders";

/**
 * @brief The label for the output date.
 */
const std::string date_label = "Date";

/**
 * @brief The label for the output elapsed time.
 */
const std::string elapsed_time_label = "Time Elapsed";

/**
 * @brief The label for the units the elapsed time is measured in.
 */
const std::string time_units_label = "seconds";

/**
 * @brief The label for the output player score.
 */
const std::string player_score_label = "Score";

/**
 * @brief The label for the output enemies eliminated.
 */
const std::string player_enemies_eliminated_label = "Enemies Eliminated";

/**
 * @brief The label for the output number of rounds cleared by the player.
 */
const std::string player_rounds_cleared_label = "Rounds Cleared";

/**
 * @brief Retrieve the current date.
 */
std::chrono::year_month_day get_date();

} // anonymous namespace

void write_results_to_file(
    const std::filesystem::path& path,
    const double elapsed_time_seconds,
    const std::uint32_t player_score,
    const std::uint32_t player_enemies_eliminated,
    const std::uint32_t player_rounds_cleared
) {
    std::ofstream file(path);
    if (!file) {
        throw std::runtime_error(
            "Failed to open result file: " + path.string());
    }
    file.write(
        output_header.data(),
        static_cast<std::streamsize>(output_header.size()));
    file << '\n' << date_label << ": " << get_date();
    file << '\n' << elapsed_time_label << ": "
        << static_cast<std::uint64_t>(elapsed_time_seconds) << ' '
        << time_units_label;
    file << '\n' << player_score_label << ": " << player_score;
    file << '\n' << player_enemies_eliminated_label << ": "
        << player_enemies_eliminated;
    file << '\n' << player_rounds_cleared_label
        << ": " << player_rounds_cleared << '\n';
}

namespace {

std::chrono::year_month_day get_date() {
    return std::chrono::floor<std::chrono::days>(
        std::chrono::system_clock::now());
}

} // anonymous namespace

