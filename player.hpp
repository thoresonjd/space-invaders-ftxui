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

public:

	/**
	 * @brief Construct a player object
	 * @param[in] starting_lives The number of lives the player starts with.
	 */
	explicit Player(const std::uint8_t starting_lives) noexcept;

	/**
	 * @brief Retrieve the player's number of remaining lives.
	 * @return The number of lives.
	 */
	std::uint8_t get_remaining_lives() const noexcept;
};

#endif // PLAYER_HPP
