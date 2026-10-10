/**
 * @file player.hpp
 * @brief Player-related data.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once
#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <cstdint>

/**
 * @brief A representation of relevant player data.
 */
class Player {
private:

	/**
	 * @brief The number of lives the player has remaining.
	 */
	std::uint8_t lives;

	/**
	 * @brief The player's score.
	 */
	std::uint32_t score = 0u;

public:

	/**
	 * @brief Construct a player object
	 * @param[in] starting_lives The number of lives the player starts with.
	 */
	explicit Player(const std::uint8_t starting_lives) noexcept;

	/**
	 * @brief Update the player score by adding a provided value.
	 * @param[in] score_addend The number to add to the player's score.
	 */
	void update_score(const std::uint8_t score_addend) noexcept;

	/**
	 * @brief Retrieve the player's current score.
	 * @return The player's score.
	 */
	std::uint32_t get_score() const noexcept;

	/**
	 * @brief Retrieve the player's number of remaining lives.
	 * @return The number of lives.
	 */
	std::uint8_t get_remaining_lives() const noexcept;
};

#endif // PLAYER_HPP
