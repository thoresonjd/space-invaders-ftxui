/**
 * @file config.cpp
 * @brief Configuration file utilities.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "config.hpp"
#include "grid.hpp"
#include <array>
#include <cassert>
#include <cstdint>
#include <exception>
#include <filesystem>
#include <format>
#include <fstream>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>

namespace {

/**
 * @brief The line at the start of a Space Invaders config file.
 */
const std::string config_file_header = "SpaceInvaders";

/**
 * @brief The total number of required configuration key-value pairs.
 */
constexpr std::uint8_t num_required_pairs = 3u;

/**
 * @brief The string representing the number of starting lives the player has.
 */
const std::string player_lives_key = "playerLives";

/**
 * @brief The string representing the number of rows in the alien swarm.
 */
const std::string swarm_rows_key = "swarmRows";

/**
 * @brief The string representing the number of columns in the alien swarm.
 */
const std::string swarm_cols_key = "swarmCols";

/**
 * @brief The list of required configuration keys.
 */
const std::array<std::string, num_required_pairs> required_keys = {
    player_lives_key,
    swarm_rows_key,
    swarm_cols_key
};

/**
 * @brief The delimiter between a raw key-value pair.
 */
constexpr char key_value_delimiter = '=';

/**
 * @brief The minimum number of lives the player can start with.
 */
constexpr std::uint8_t min_player_lives = 1u;

/**
 * @brief The maximum number of lives the player can start with.
 */
constexpr std::uint8_t max_player_lives = 3u;

/**
 * @brief The default number of lives the player has.
 */
constexpr std::uint8_t default_player_lives = max_player_lives;

/**
 * @brief The minimum number of rows in the alien swarm.
 */
constexpr std::uint8_t min_swarm_rows = 3u;

/**
 * @brief The minimum number of columns in the alien swarm.
 */
constexpr std::uint8_t min_swarm_cols = 1u;

/**
 * @brief The maximum number of rows in the alien swarm.
 */
constexpr std::uint8_t max_swarm_rows =
    static_cast<std::uint8_t>(grid_height / 3u);

/**
 * @brief The maximum number of columns in the alien swarm.
 */
constexpr std::uint8_t max_swarm_cols =
    static_cast<std::uint8_t>(grid_width / 3u);

/**
 * @brief A visual description for how to write a configration file.
 */
const std::string config_file_format_help = std::format(
    "Configuration file format:\n"
    "\tSpaceInvaders\n"
    "\t{}=[{}...{}]\n"
    "\t{}=[{}...{}]\n"
    "\t{}=[{}...{}]",
    player_lives_key, min_player_lives, max_player_lives,
    swarm_rows_key, min_swarm_rows, max_swarm_rows,
    swarm_cols_key, min_swarm_cols, max_swarm_cols
);

/**
 * @brief The default number of rows in the alien swarm.
 */
constexpr std::uint8_t default_swarm_rows = 5u;

/**
 * @brief The default number of columns in the alien swarm.
 */
constexpr std::uint8_t default_swarm_cols = 11u;

/**
 * @brief The default Space Invaders configuration.
 */
constexpr SpaceInvadersConfig default_config = {
    .num_player_lives = default_player_lives,
    .num_swarm_rows = default_swarm_rows,
    .num_swarm_cols = default_swarm_cols
};

/**
 * @brief Read raw configuration data from a file.
 * @param[in] path The configuration file path.
 * @return A string containing raw configuration file data.
 */
std::string read_raw_config(const std::filesystem::path& path);

/**
 * @brief Read a line from a stream accounting for CR, LF, and CRLF.
 * @see https://en.cppreference.com/cpp/string/basic_string/getline
 * @param[in,out] input_stream The stream to parse a line from.
 * @param[in,out] line The line parsed from the file.
 * @return The input stream provided.
 */
std::istream& parse_line(std::istream& input_stream, std::string& line);

/**
 * @brief Parse raw configuration data from a string.
 * @param[in] raw_config The string containing the raw configuration data.
 * @return A hash map containing raw key-value pairs of the configuration data.
 */
std::unordered_map<std::string, std::string> parse_raw_config(
    const std::string& raw_config);

/**
 * @brief Validate the raw parsed key-value pairs of the configuration data.
 * @param[in] raw_parsed_config The raw key-value pairs of the configuration.
 */
void validate_raw_parsed_config(
    const std::unordered_map<std::string, std::string>& raw_parsed_config);

/**
 * @brief Parse a uint8_t value from a raw string entry in the configuration.
 * @param[in] key The key corresponding to the value to be parsed.
 * @param[in] raw_value The raw value to parse.
 * @param[in] min_value The minimum allowed uint8_t value.
 * @param[in] max_value The maximum allowed uint8_t value.
 * @return The parsed uint8_t value.
 */
std::uint8_t parse_uint8_from_config(
    const std::string& key,
    const std::string& raw_value,
    const std::uint8_t min_value,
    const std::uint8_t max_value);

/**
 * @brief Parse the Space Invaders configuration from a file.
 * @param[in] path The configuration file path.
 * @return The structure containing the parsed configuration data.
 */
SpaceInvadersConfig parse_config_from_file(
    const std::filesystem::path& path);

} // anonymous namespace

SpaceInvadersConfigResult parse_config(const std::filesystem::path& path) {
    SpaceInvadersConfigResult result;
    try {
        result.config = parse_config_from_file(path);
        result.warning = std::nullopt;
    } catch (const std::exception& e) {
        result.config = default_config;
        result.warning = e.what();
        (*result.warning).append("\n");
        (*result.warning).append(config_file_format_help);
    }
    assert(result.config.num_swarm_rows >= min_swarm_rows);
    assert(result.config.num_swarm_rows <= max_swarm_rows);
    assert(result.config.num_swarm_cols >= min_swarm_cols);
    assert(result.config.num_swarm_cols <= max_swarm_cols);
    assert(result.config.num_player_lives > 0u);
    assert(result.config.num_player_lives <= max_player_lives);
    return result;
}

namespace {

std::string read_raw_config(const std::filesystem::path& path) {
    const auto file_size = std::filesystem::file_size(path);
    std::string raw_config(static_cast<std::size_t>(file_size), '\0');
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("Failed to open file: " + path.string());
    }
    file.read(raw_config.data(), static_cast<std::streamsize>(file_size));
    std::streamsize chars_read = file.gcount();
    raw_config.resize(static_cast<size_t>(chars_read));
    return raw_config;
}

std::istream& parse_line(std::istream& input_stream, std::string& line) {
    line.clear();
    char c;
    while (input_stream.get(c)) {
        switch (c) {
            case '\n': // LF
                return input_stream;
            case '\r': // CR
                if (input_stream.peek() == '\n') { // LF
                    input_stream.get(c);
                }
                return input_stream;
            default:
                line += c;
        }
    }
    if (line.empty() && input_stream.eof()) {
        input_stream.setstate(std::ios::failbit);
    }
    return input_stream;
}

std::unordered_map<std::string, std::string> parse_raw_config(
    const std::string& raw_config
) {
    std::unordered_map<std::string, std::string> raw_parsed_config;
    std::istringstream string_stream(raw_config);
    std::string line;
    parse_line(string_stream, line);
    if (!line.contains(config_file_header)) {
        throw std::runtime_error("File doesn't contain required header \""
            + config_file_header + "\".");
    }
    while (parse_line(string_stream, line)) {
        if (line.empty()) {
            continue;
        }
        std::size_t delimiter_index = line.find(key_value_delimiter);
        if (delimiter_index == std::string::npos) {
            throw std::runtime_error("Failed to parse line: " + line);
        }
        std::string key = line.substr(0u, delimiter_index);
        std::string value = line.substr(delimiter_index + 1u);
        if (raw_parsed_config.contains(key)) {
            throw std::runtime_error("Duplicate key found: " + key);
        }
        raw_parsed_config[key] = value;
    }
    return raw_parsed_config;
}

void validate_raw_parsed_config(
    const std::unordered_map<std::string, std::string>& raw_parsed_config
) {
    if (raw_parsed_config.size() != num_required_pairs) {
        throw std::runtime_error("Invalid number of key-value pairs.");
    }
    for (const std::string& key : required_keys) {
        if (!raw_parsed_config.contains(key)) {
            throw std::runtime_error("Required key \"" + key + "\" not found.");
        }
    }
}

std::uint8_t parse_uint8_from_config(
    const std::string& key,
    const std::string& raw_value,
    const std::uint8_t min_value,
    const std::uint8_t max_value
) {
    std::uint64_t parsed_value;
    try {
        parsed_value = std::stoul(raw_value);
    } catch (...) {
        throw std::runtime_error("Failed to parse \"" + key
            + "\" value: " + raw_value);
    }
    if (parsed_value < min_value || parsed_value > max_value) {
        throw std::runtime_error("Invalid configuration value for \"" + key
            + "\": " + raw_value);
    }
    return static_cast<std::uint8_t>(parsed_value);
}

SpaceInvadersConfig parse_config_from_file(
    const std::filesystem::path& path
) {
    std::string raw_config = read_raw_config(path);
    std::unordered_map<std::string, std::string> raw_parsed_config =
        parse_raw_config(raw_config);
    validate_raw_parsed_config(raw_parsed_config);
    SpaceInvadersConfig config = {};
    config.num_player_lives = parse_uint8_from_config(
        player_lives_key,
        raw_parsed_config[player_lives_key],
        min_player_lives,
        max_player_lives);
    config.num_swarm_rows = parse_uint8_from_config(
        swarm_rows_key,
        raw_parsed_config[swarm_rows_key],
        min_swarm_rows,
        max_swarm_rows);
    config.num_swarm_cols = parse_uint8_from_config(
        swarm_cols_key,
        raw_parsed_config[swarm_cols_key],
        min_swarm_cols,
        max_swarm_cols);
    return config;
}

} // anonymous namespace

