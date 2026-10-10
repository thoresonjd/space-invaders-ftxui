/**
 * @file player.cpp
 * @brief Player-related data.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "player.hpp"
#include <cstdint>

Player::Player(const std::uint8_t starting_lives) noexcept : lives(starting_lives) {};

std::uint8_t Player::get_remaining_lives() const noexcept {
	return lives;
}
