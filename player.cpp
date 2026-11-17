/**
 * @file player.cpp
 * @brief Player-related data.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "player.hpp"
#include <cassert>
#include <cstdint>

Player::Player(
    const std::uint8_t starting_lives
) noexcept
    : lives(starting_lives)
{}

void Player::lose_life() noexcept {
    assert(lives);
    lives--;
}

void Player::clear_round() noexcept {
    rounds_cleared++;
}

void Player::update_score(const std::uint8_t score_addend) noexcept {
    aliens_eliminated++;
    if (score == max_player_score) {
        return;
    }
    score += score_addend;
    if (score > max_player_score) {
        score = max_player_score;
    }
}

void Player::update_elapsed_time(const double milliseconds_addend) noexcept {
    assert(milliseconds_addend >= 0.0);
    elapsed_time_milliseconds += milliseconds_addend;
}

std::uint32_t Player::get_score() const noexcept {
    return score;
}

double Player::get_elapsed_time() const noexcept {
    return elapsed_time_milliseconds;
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

