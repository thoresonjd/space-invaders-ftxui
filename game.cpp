/**
 * @file game.cpp
 * @brief The core Space Invaders game logic.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "game.hpp"
#include "bunker.hpp"
#include "bullet.hpp"
#include "cannon.hpp"
#include "config.hpp"
#include "direction.hpp"
#include "grid.hpp"
#include "player.hpp"
#include "saucer.hpp"
#include "swarm.hpp"
#include <algorithm>
#include <cstdint>
#include <random>

Game::Game(const SpaceInvadersConfig config) noexcept
    : player(config.num_player_lives),
      cannon(cannon_starting_position),
      swarm(config.num_swarm_rows, config.num_swarm_cols)
{
    init_bunkers();
    calculate_swarm_speed();
}

void Game::init_bunkers() noexcept {
    for (std::size_t i = 0; i < num_bunkers; i++) {
        // If there are four bunkers, the screen width is divided into fifths.
        // Each bunker resides on the dividing line between two fifths.
        const float one_nth = 1.0f / static_cast<float>(num_bunkers + 1u);
        const float x_percentage = static_cast<float>(i + 1u) * one_nth;

        // The input coordinate is the bunker's top-left corner.
        // Subtract the half of the width to place the bunker at the center of
        // the bunker at the desired x-coordinate.
        // Subtract the one more than the height to separate the bunker from the
        // player by one row.
        const std::uint8_t x_pos = static_cast<std::uint8_t>(
            (grid_width * x_percentage)
                - static_cast<std::uint8_t>(bunkers[i].get_width() / 2u));
        const std::uint8_t y_pos = static_cast<std::uint8_t>(
            cannon_starting_position.y - (bunkers[i].get_height() + 1u));

        bunkers[i] = Bunker({ .x = x_pos, .y = y_pos});
    }
}

void Game::calculate_swarm_speed() noexcept {
    const std::uint8_t num_tens_of_aliens =
        static_cast<std::uint8_t>(swarm.get_size() / 10u);
    if (num_tens_of_aliens >= maximum_swarm_speed) {
        swarm_speed = minimum_swarm_speed;
    } else if (num_tens_of_aliens <= minimum_swarm_speed) {
        swarm_speed = maximum_swarm_speed;
    } else {
        swarm_speed =
            static_cast<std::uint8_t>(maximum_swarm_speed - num_tens_of_aliens);
    }
    swarm_movement_interval = millis_per_second / swarm_speed;
}

void Game::update(const double delta_time_ms) noexcept {
    elapsed_ms += delta_time_ms;
    update_cannon_bullet();
    update_alien_bullet();
    handle_collision();
    update_swarm();
    update_saucer();
    update_cannon(delta_time_ms);
}

void Game::update_cannon(const double delta_time_ms) noexcept {
    if (cannon_direction == Direction::None || cannon_must_move_ms <= 0.0) {
        cannon_direction = Direction::None;
        cannon_must_move_ms = 0.0;
        last_cannon_move_ms = elapsed_ms;
        return;
    }

    const double cannon_move_amount_ms =
        std::min(delta_time_ms, cannon_must_move_ms);
    cannon_must_move_ms -= cannon_move_amount_ms;

    if (elapsed_ms - last_cannon_move_ms >= cannon_movement_interval) {
        cannon.move(cannon_direction);
        last_cannon_move_ms += cannon_movement_interval;
    }
    if (cannon_must_move_ms <= 0.0) {
        cannon_direction = Direction::None;
    }
}

void Game::update_swarm() noexcept {
    if (elapsed_ms - last_swarm_move_ms
        >= swarm_movement_interval
    ) {
        swarm.advance();
        last_swarm_move_ms += swarm_movement_interval;
    }
    if (status == Status::Playing && swarm.has_reached_bottom()) {
        status = Status::SwarmReachedBottom;
    }
}

void Game::update_saucer() noexcept {
    if (!saucer.is_active()) {
        thread_local std::mt19937 generator(std::random_device{}());
        thread_local std::bernoulli_distribution distribution(
            saucer_spawn_chance);
        if (distribution(generator)) {
            saucer.activate();
            last_saucer_move_ms = elapsed_ms;
        }
    } else if (elapsed_ms - last_saucer_move_ms
        >= saucer_movement_interval
    ) {
        saucer.move();
        last_saucer_move_ms += saucer_movement_interval;
    }
}

void Game::update_cannon_bullet() noexcept {
    if (elapsed_ms - last_cannon_bullet_move_ms
        >= bullet_movement_interval
    ) {
        if (cannon_bullet.is_active()) {
            cannon_bullet.move();
        }
        last_cannon_bullet_move_ms += bullet_movement_interval;
    }
}

void Game::update_alien_bullet() noexcept {
    if (elapsed_ms - last_alien_bullet_move_ms
        >= bullet_movement_interval
    ) {
        if (alien_bullet.is_active()) {
            alien_bullet.move();
        } else {
            Coordinate random_alien_pos =
                swarm.get_random_unobstructed_alien_position();
            if (random_alien_pos.x < grid_width
                && random_alien_pos.y < grid_height
            ) {
                random_alien_pos.y++;
                alien_bullet.fire(random_alien_pos);
            }
        }
        last_alien_bullet_move_ms += bullet_movement_interval;
    }
}

void Game::handle_collision() noexcept {
    if (cannon_bullet.is_active()) {
        handle_cannon_bullet_collision();
    }
    if (!swarm.get_size()) {
        commence_new_round();
        return;
    }
    if (alien_bullet.is_active()) {
        handle_alien_bullet_collision();
    }
    handle_swarm_bunker_collision();
}

void Game::handle_cannon_bullet_collision() noexcept {
    const Coordinate bullet_pos = cannon_bullet.get_position();
    const Alien::Species species =
        swarm.kill_alien(bullet_pos);
    if (species != Alien::Species::None) {
        cannon_bullet.deactivate();
        player.update_score(Alien::species_to_score(species));
        calculate_swarm_speed();
        return;
    }
    if (saucer.is_active() && bullet_pos == saucer.get_position()) {
        cannon_bullet.deactivate();
        saucer.deactivate();
        player.update_score(saucer.get_score());
        return;
    }
    handle_bullet_bunker_collision(cannon_bullet);
}

void Game::handle_alien_bullet_collision() noexcept {
    const Coordinate bullet_pos = alien_bullet.get_position();
    if (bullet_pos == cannon.get_position()) {
        alien_bullet.deactivate();
        cannon.reset_position();
        player.lose_life();
        if (!player.get_remaining_lives()) {
            status = Status::OutOfLives;
        }
        return;
    }
    handle_bullet_bunker_collision(alien_bullet);
}

void Game::handle_bullet_bunker_collision(Bullet& bullet) noexcept {
    const Coordinate bullet_pos = bullet.get_position();
    for (Bunker& bunker : bunkers) {
        if (bunker.damage_segment(bullet_pos)) {
            bullet.deactivate();
            return;
        }
    }
}

void Game::handle_swarm_bunker_collision() noexcept {
    const std::size_t num_aliens = swarm.get_size();
    for (std::size_t i = 0; i < num_aliens; i++) {
        for (Bunker& bunker : bunkers) {
            bunker.destroy_segment(swarm.get_alien_position(i));
        }
    }
}

void Game::commence_new_round() noexcept {
    player.clear_round();
    cannon.reset_position();
    cannon_bullet.deactivate();
    alien_bullet.deactivate();
    swarm.repopulate();
    calculate_swarm_speed();
    for (Bunker& bunker : bunkers) {
        bunker.restore();
    }
}

void Game::fire_cannon_bullet() noexcept {
    if (!cannon_bullet.is_active()) {
        Coordinate position = cannon.get_position();
        position.y--;
        cannon_bullet.fire(position);
    }
}

void Game::set_cannon_direction(const Direction direction) noexcept {
    if (direction == Direction::None) {
        cannon_direction = Direction::None;
        cannon_must_move_ms = 0.0;
        return;
    }

    if (cannon_direction != direction) {
        cannon_direction = direction;
        cannon_must_move_ms = cannon_movement_interval;
    } else {
        cannon_must_move_ms =
            std::min(cannon_movement_interval,
                cannon_must_move_ms + cannon_movement_interval);
    }
}

double Game::get_elapsed_seconds() const noexcept {
    return elapsed_ms / millis_per_second;
}

Game::Status Game::get_status() const noexcept {
    return status;
}

const Player& Game::get_player() const noexcept {
    return player;
}

const Cannon& Game::get_cannon() const noexcept {
    return cannon;
}

const Saucer& Game::get_saucer() const noexcept {
    return saucer;
}

const Swarm& Game::get_swarm() const noexcept {
    return swarm;
}

const Game::Bunkers& Game::get_bunkers() const noexcept {
    return bunkers;
}

const CannonBullet& Game::get_cannon_bullet() const noexcept {
    return cannon_bullet;
}

const AlienBullet& Game::get_alien_bullet() const noexcept {
    return alien_bullet;
}
