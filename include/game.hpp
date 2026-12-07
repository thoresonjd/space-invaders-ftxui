/**
 * @file game.hpp
 * @brief The core Space Invaders game logic.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include <bunker.hpp>
#include <bullet.hpp>
#include <cannon.hpp>
#include <config.hpp>
#include <direction.hpp>
#include <grid.hpp>
#include <player.hpp>
#include <saucer.hpp>
#include <swarm.hpp>
#include <array>
#include <cstdint>
#include <string>

/**
 * @brief Space Invaders game state and logic.
 */
class Game {
private:

    /**
     * @brief The minimum speed at which the alien swarm travels across the
     * grid.
     *
     * Units are in grid cells per second.
     */
    static constexpr std::uint8_t minimum_swarm_speed = 1u;

    /**
     * @brief The maximum speed at which the alien swarm travels across the
     * grid.
     *
     * Units are in grid cells per second.
     */
    static constexpr std::uint8_t maximum_swarm_speed = 5u;

    /**
     * @brief The speed at which the flying saucer travels across the grid.
     *
     * Units are in grid cells per second.
     */
    static constexpr std::uint8_t saucer_speed = 7u;

    /**
     * @brief The speed at which the cannon travels horizontally across the
     * grid.
     *
     * Units are in grid cells per second.
     */
    static constexpr std::uint8_t cannon_speed = 15u;

    /**
     * @brief The speed at which a bullet travels across the grid.
     *
     * Units are in grid cells per second.
     */
    static constexpr std::uint8_t bullet_speed = 10u;

    /**
     * @brief The probability in which the flying saucer will spawn.
     */
    static constexpr double saucer_spawn_chance = 0.005;

    /**
     * @brief The number of milliseconds per second.
     */
    static constexpr double millis_per_second = 1'000.0;

    /**
     * @brief The interval at which the flying saucer moves in milliseconds.
     */
    static constexpr double saucer_movement_interval =
        millis_per_second / saucer_speed;

    /**
     * @brief The interval at which the cannon moves in milliseconds.
     */
    static constexpr double cannon_movement_interval =
        millis_per_second / cannon_speed;

    /**
     * @brief The interval at which a bullet moves in milliseconds.
     */
    static constexpr double bullet_movement_interval =
        millis_per_second / bullet_speed;

    /**
     * @brief The starting position of the cannon.
     */
    static constexpr Coordinate cannon_starting_position = {
        .x = static_cast<std::uint8_t>(grid_width / 2u),
        .y = grid_height - 1u
    };

    /**
     * @brief The number of bunkers.
     */
    static constexpr std::uint8_t num_bunkers = 4u;

public:

    /**
     * @brief Enumeration of all possible game statuses.
     */
    enum class Status {
        Playing,
        OutOfLives,
        SwarmReachedBottom
    };

    /**
     * @brief A collection of destructible bunkers.
     */
    using Bunkers = std::array<Bunker, num_bunkers>;

private:

    /**
     * @brief The current status of the game.
     */
    Status status = Status::Playing;

    /**
     * @brief The player's data.
     */
    Player player;

    /**
     * @brief The cannon controlled by the player.
     */
    Cannon cannon;

    /**
     * @brief The flying saucer.
     */
    Saucer saucer;

    /**
     * @brief The alien swarm.
     */
    Swarm swarm;

    /**
     * @brief A collection of all bunkers.
     */
    Bunkers bunkers;

    /**
     * @brief The bullet fired by the cannon.
     */
    CannonBullet cannon_bullet;

    /**
     * @brief The bullet fired by an alien within the alien swarm.
     */
    AlienBullet alien_bullet;

    /**
     * @brief The cannon's current direction of travel.
     */
    Direction cannon_direction = Direction::None;

    /**
     * @brief The speed at which the alien swarm travels across the grid.
     *
     * Units are in grid cells per second.
     */
    std::uint8_t swarm_speed = 0u;

    /**
     * @brief The interval at which the alien swarm moves in milliseconds.
     */
    double swarm_movement_interval = 0.0;

    /**
     * @brief The total elapsed time in milliseconds.
     */
    double elapsed_ms = 0.0;

    /**
     * @brief The last time, in milliseconds, the saucer moved.
     */
    double last_saucer_move_ms = 0.0;

    /**
     * @brief The last time, in milliseconds, the swarm moved.
     */
    double last_swarm_move_ms = 0.0;

    /**
     * @brief The last time, in milliseconds, the cannon moved.
     */
    double last_cannon_move_ms = 0.0;

    /**
     * @brief The last time, in milliseconds, the cannon bullet moved.
     */
    double last_cannon_bullet_move_ms = 0.0;

    /**
     * @brief The last time, in milliseconds, the alien bullet moved.
     */
    double last_alien_bullet_move_ms = 0.0;

    /**
     * @brief The amount of time, in milliseconds, the cannon must move.
     *
     * When the cannon needs to move, accumulate the "delta time" in which the
     * cannon should move for in future frames.
     */
    double cannon_must_move_ms = 0.0;

    /**
     * @brief Create the bunkers.
     *
     * Four bunkers are evenly spaced. The first bunker resides at 20% of the
     * width of the screen, the second bunker resides at 40%, the third at 60%,
     * and the fourth at 80%.
     *
     * The bunkers reside on the same plane, separated from the player by one
     * empty row.
     */
    void init_bunkers() noexcept;

    /**
     * @brief Calculate the movement speed of the alien swarm according to how
     *        many aliens comprise the swarm.
     *
     * The speed of the swarm is calculated according to how many tens of aliens
     * comprise the swarm. Larger swarms move slower; smaller swarms move
     * faster. When an alien is eliminated from the swarm such that the swarm
     * size ends in a 9, the swarm increases in speed. A minimum and maximum
     * speed is enforced.
     */
    void calculate_swarm_speed() noexcept;

    /**
     * @brief Update the cannon.
     * @param[in] delta_time_ms The change in time in milliseconds.
     */
    void update_cannon(const double delta_time_ms) noexcept;

    /**
     * @brief Update the alien swarm.
     */
    void update_swarm() noexcept;

    /**
     * @brief Update the flying saucer.
     */
    void update_saucer() noexcept;

    /**
     * @brief Update the bullet fired by the cannon.
     */
    void update_cannon_bullet() noexcept;

    /**
     * @brief Update the bullet fired by an alien.
     */
    void update_alien_bullet() noexcept;

    /**
     * @brief Detect and process collision between entities.
     */
    void handle_collision() noexcept;

    /**
     * @brief Handle collision with the cannon's bullet.
     */
    void handle_cannon_bullet_collision() noexcept;

    /**
     * @brief Handle collision with the aliens' bullet.
     */
    void handle_alien_bullet_collision() noexcept;

    /**
     * @brief Handle collision between a bullet and the bunkers
     * @param[in,out] bullet The bullet potentially colliding with a bunker.
     */
    void handle_bullet_bunker_collision(Bullet& bullet) noexcept;

    /**
     * @brief Handle collision between the swarm and the bunkers.
     */
    void handle_swarm_bunker_collision() noexcept;

    /**
     * @brief Advance the game by starting a new round.
     */
    void commence_new_round() noexcept;

public:

    /**
     * @brief Initialize the game by constructing a Game object.
     * @param[in] config The Space Invaders configuration.
     */
    explicit Game(const SpaceInvadersConfig config) noexcept;

    Game(const Game&) = delete;
    Game(Game&&) = delete;
    Game& operator=(const Game&) = delete;
    Game& operator=(Game&&) = delete;

    /**
     * @brief Update the game state.
     * @param[in] delta_time_ms The change in time in milliseconds.
     */
    void update(const double delta_time_ms) noexcept;

    /**
     * @brief Fire the cannon's bullet.
     */
    void fire_cannon_bullet() noexcept;

    /**
     * @brief Set the cannon's direction of movement.
     */
    void set_cannon_direction(const Direction direction) noexcept;

    /**
     * @brief Retrieve the elapsed play time in seconds.
     */
    double get_elapsed_seconds() const noexcept;

    /**
     * @brief Retrieve the current game status.
     * @return The game status.
     */
    Status get_status() const noexcept;

    /**
     * @brief Retrieve the player.
     * @return A constant reference to the player.
     */
    const Player& get_player() const noexcept;

    /**
     * @brief Retrieve the cannon.
     * @return A constant reference to the cannon.
     */
    const Cannon& get_cannon() const noexcept;

    /**
     * @brief Retrieve the flying saucer.
     * @return A constant reference to the saucer.
     */
    const Saucer& get_saucer() const noexcept;

    /**
     * @brief Retrieve the alien swarm.
     * @return A constant reference to the swarm.
     */
    const Swarm& get_swarm() const noexcept;

    /**
     * @brief Retrieve the destructible bunkers.
     * @return A constant reference to the bunkers.
     */
    const Bunkers& get_bunkers() const noexcept;

    /**
     * @brief Retrieve the cannon's bullet.
     * @return A constant reference to the bullet.
     */
    const CannonBullet& get_cannon_bullet() const noexcept;

    /**
     * @brief Retrieve the aliens' bullet.
     * @return A constant reference to the bullet.
     */
    const AlienBullet& get_alien_bullet() const noexcept;
};

