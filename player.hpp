/**
 * @file player.hpp
 * @brief Player-related data.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include <cstdint>

/**
 * @brief A representation of relevant player data.
 */
class Player {
private:

    /**
     * @brief The maximum allowed player score.
     */
    static constexpr std::uint32_t max_player_score = 10'000u;

    /**
     * @brief The number of lives the player has remaining.
     */
    std::uint8_t lives;

    /**
     * @brief The player's score.
     */
    std::uint32_t score = 0u;

    /**
     * @brief The number of rounds cleared by the player.
     *
     * A single cleared round represents one entire alien swarm defeated.
     */
    std::uint32_t rounds_cleared = 0u;

    /**
     * @brief The number of aliens eliminated by the player.
     */
    std::uint32_t aliens_eliminated = 0u;

    /**
     * @brief The amount of time played in milliseconds.
     */
    double elapsed_time_milliseconds = 0.0;

public:

    /**
     * @brief Construct a player object.
     * @param[in] starting_lives The number of lives the player starts with.
     */
    explicit Player(const std::uint8_t starting_lives) noexcept;

    /**
     * @brief Lose a life.
     */
    void lose_life() noexcept;

    /**
     * @brief Increment the number of rounds cleared by the player.
     */
    void clear_round() noexcept;

    /**
     * @brief Update the player score by adding a provided value.
     * @param[in] score_addend The number to add to the player's score.
     */
    void update_score(const std::uint8_t score_addend) noexcept;

    /**
     * @brief Update the player's time played by adding a millisecond value.
     * @param[in] milliseconds_addend The number of milliseconds to add.
     */
    void update_elapsed_time(const double milliseconds_addend) noexcept;

    /**
     * @brief Retrieve the player's current score.
     * @return The player's score.
     */
    std::uint32_t get_score() const noexcept;

    /**
     * @brief Retrieve the player's time played in milliseconds.
     * @return The time played.
     */
    double get_elapsed_time() const noexcept;

    /**
     * @brief Retrieve the player's number of rounds cleared.
     * @return The player's number of cleared rounds.
     */
    std::uint32_t get_rounds_cleared() const noexcept;

    /**
     * @brief Retrieve the player's number of aliens eliminated.
     * @return The player's number of aliens eliminated;
     */
    std::uint32_t get_aliens_eliminated() const noexcept;

    /**
     * @brief Retrieve the player's number of remaining lives.
     * @return The number of lives.
     */
    std::uint8_t get_remaining_lives() const noexcept;
};

