/**
 * @file player.cpp
 * @brief Player-related data.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "player.hpp"
#include <cstdint>

namespace {

/**
 * @brief The maximum allowed player score.
 */
constexpr std::uint32_t max_player_score = 10000u;

} // anonymous namespace

Player::Player(
    const std::uint8_t starting_lives
) noexcept : lives(starting_lives) {};

std::uint8_t Player::get_remaining_lives() const noexcept {
    return lives;
}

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

std::uint32_t Player::get_score() const noexcept {
    return score;
}

std::uint32_t Player::get_rounds_cleared() const noexcept {
    return rounds_cleared;
}
