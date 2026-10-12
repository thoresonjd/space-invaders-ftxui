/**
 * @file player.cpp
 * @brief Player-related data.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "player.hpp"
#include <cstdint>

Player::Player(
    const std::uint8_t starting_lives
) noexcept : lives(starting_lives) {};

void Player::update_score(const std::uint8_t score_addend) noexcept {
    if (score == max_player_score) {
        return;
    }
    score += score_addend;
    if (score > max_player_score) {
        score = max_player_score;
    }
}

void Player::update_rounds_cleared() noexcept {
    rounds_cleared++;
}

void Player::update_aliens_eliminated() noexcept {
    aliens_eliminated++;
}

std::uint32_t Player::get_score() const noexcept {
    return score;
}

std::uint32_t Player::get_rounds_cleared() const noexcept {
    return rounds_cleared;
}

std::uint32_t Player::get_aliens_eliminated() const noexcept {
    return aliens_eliminated;
}

std::uint8_t Player::get_remaining_lives() const noexcept {
    return lives;
}

