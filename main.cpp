/**
 * @file main.cpp
 * @brief Space Invaders
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "alien.hpp"
#include "bullet.hpp"
#include "cannon.hpp"
#include "config.hpp"
#include "coordinate.hpp"
#include "direction.hpp"
#include "player.hpp"
#include "result.hpp"
#include "swarm.hpp"
#include "terminal.hpp"
#include <cassert>
#include <cctype>
#include <chrono>
#include <cstdint>
#include <print>

// For nonblocking input
#ifdef __linux__
#include <poll.h>
#include <unistd.h>
#elifdef _MSC_VER
#include <conio.h>
#endif

namespace {

/**
 * @brief The width of the game grid.
 */
constexpr std::uint8_t screen_width = 60u;

/**
 * @brief The height of the game grid.
 */
constexpr std::uint8_t screen_height = 20u;

/**
 * @brief The starting position of the cannon.
 */
constexpr WorldCoordinate cannon_starting_position = {
    .x = max_world_coordinate * 0.5f, // horizontally at the middle
    .y = max_world_coordinate * 0.95f // vertically 5% up from the bottom
};

/**
 * @brief Enumeration of all possible commands that can be given by the player
 *        via keyboard input.
 */
enum class Command {
    None,
    Quit,
    MoveLeft,
    MoveRight,
    FireBullet
};

/**
 * @brief Read keyboard input.
 * @return A command given by the player's keyboard input.
 */
Command read_keyboard_input() noexcept;

/**
 * @brief Adjust the position of the alien swarm.
 * @param[in,out] swarm The swarm to move.
 * @param[in] direction The direction to move the swarm.
 * @param[in] delta_time_seconds The seconds that it takes to move the swarm.
 */
void move_swarm(
    Swarm& swarm,
    const Direction direction,
    const float delta_time_seconds) noexcept;

/**
 * @brief Adjust the position of the cannon.
 * @param[in,out] cannon The cannon to move.
 * @param[in] direction The direction to move the cannon.
 * @param[in] delta_time_seconds The seconds that it takes to move the cannon.
 */
void move_cannon(
    Cannon& cannon,
    const Direction direction,
    const float delta_time_seconds) noexcept;

/**
 * @brief Adjust the position of a bullet.
 * @param[in,out] bullet The bullet to move.
 * @param[in] direction The direction in which to move the bullet.
 * @[aram[in] delta_time_seconds The seconds that it takes to move the bullet.
 */
void move_bullet(
    Bullet& bullet,
    const Direction direction,
    const float delta_time_seconds) noexcept;

/**
 * @brief Change the alien swarm's direction of travel.
 * @param[in] swarm The alien swarm.
 * @param[in,out] direction The swarm's direction of travel.
 */
void update_swarm_direction(const Swarm& swarm, Direction& direction) noexcept;

/**
 * @brief Update the status of a bullet.
 * @param[in,out] bullet The bullet to update the status of.
 */
void update_bullet_status(Bullet& bullet) noexcept;

/**
 * @brief Fire a bullet
 * @param[in,out] bullet The bullet to fire.
 * @param[in] position The position in which the bullet is fired from.
 */
void fire_bullet(Bullet& bullet, const WorldCoordinate position) noexcept;

/**
 * @brief Determine whether the invading alien swarm has reached the bottom of
 *        the world/screen.
 * @param[in] swarm The alien swarm.
 * @return True if the alien swarm has reached the bottom, false otherwise.
 */
bool has_swarm_reached_bottom(const Swarm& swarm) noexcept;

/**
 * @brief Clear the terminal window.
 */
void clear_screen();

/**
 * @brief Convert an alien species to character representation.
 * @param[in] species The type of alien/the alien species.
 * @return The single character representing the alien.
 */
char alien_species_to_character(const Alien::Species species) noexcept;

/**
 * @brief Render the alien swarm.
 * @param[in] swarm The swarm to render.
 */
void render_swarm(const Swarm& swarm);

/**
 * @brief Render the cannon.
 * @param[in] cannon The cannon to render.
 */
void render_cannon(const Cannon& cannon);

/**
 * @brief Render a bullet.
 * @param[in] bullet The bullet to render.
 */
void render_bullet(const Bullet& bullet);

/**
 * @brief Render a border around the screen.
 */
void render_border();

/**
 * @brief Run the Space Invaders game.
 */
void space_invaders();

} // anonymous namespace

int main() {
    try {
        space_invaders();
    } catch (const std::exception& e) {
        std::println("Exception thrown: {}", e.what());
    }
    return 0;
}

namespace {

Command read_keyboard_input() noexcept {
#ifdef __linux__
    pollfd fds;
    fds.fd = STDIN_FILENO;
    fds.events = POLLIN;
    if (poll(&fds, 1, 0) > 0) {
        char c;
        if (read(STDIN_FILENO, &c, 1) > -1) {
            switch (static_cast<char>(std::toupper(c))) {
                case 'Q': return Command::Quit;
                case 'A': return Command::MoveLeft;
                case 'D': return Command::MoveRight;
                case ' ': return Command::FireBullet;
                default:  return Command::None;
            }
        }
    }
#elifdef _MSC_VER
    if (_kbhit()) {
        char c = static_cast<char>(_getch());
        switch (static_cast<char>(std::toupper(c))) {
            case 'Q': return Command::Quit;
            case 'A': return Command::MoveLeft;
            case 'D': return Command::MoveRight;
            case ' ': return Command::FireBullet;
            default:  return Command::None;
        }
    }
#endif
    return Command::None;
}

void move_swarm(
    Swarm& swarm,
    const Direction direction,
    const float delta_time_seconds
) noexcept {
    WorldCoordinate topleft_position = swarm.get_topleft_position();
    WorldCoordinate bottomright_position = swarm.get_bottomright_position();
    if (bottomright_position.x >= max_world_coordinate
        || topleft_position.x <= min_world_coordinate) {
        swarm.descend();
    }
    swarm.move(direction, delta_time_seconds);
}

void move_cannon(
    Cannon& cannon,
    const Direction direction,
    const float delta_time_seconds
) noexcept {
    WorldCoordinate cannon_position = cannon.get_position();
    if (direction == Direction::Left
        && cannon_position.x > min_world_coordinate) {
        cannon.move(Direction::Left, delta_time_seconds);
    } else if (direction == Direction::Right
        && cannon_position.x < max_world_coordinate) {
        cannon.move(Direction::Right, delta_time_seconds);
    }
}

void move_bullet(
    Bullet& bullet,
    const Direction direction,
    const float delta_time_seconds
) noexcept {
    WorldCoordinate bullet_position = bullet.get_position();
    if (direction == Direction::Up
        && bullet_position.y > min_world_coordinate) {
        bullet.move(Direction::Up, delta_time_seconds);
    } else if (direction == Direction::Down
        && bullet_position.y < max_world_coordinate) {
        bullet.move(Direction::Down, delta_time_seconds);
    }
}

void update_swarm_direction(const Swarm& swarm, Direction& direction) noexcept {
    WorldCoordinate topleft_position = swarm.get_topleft_position();
    WorldCoordinate bottomright_position = swarm.get_bottomright_position();
    if (bottomright_position.x >= max_world_coordinate) {
        direction = Direction::Left;
    } else if (topleft_position.x <= min_world_coordinate) {
        direction = Direction::Right;
    }
}

void update_bullet_status(Bullet& bullet) noexcept {
    WorldCoordinate bullet_position = bullet.get_position();
    if (bullet_position.y < 0.0f) {
        bullet.set_active_status(false);
    }
}

void fire_bullet(Bullet& bullet, const WorldCoordinate position) noexcept {
    assert(position.x >= min_world_coordinate);
    assert(position.x <= max_world_coordinate);
    assert(position.y >= min_world_coordinate);
    assert(position.y <= max_world_coordinate);
    bullet.set_position(position);
    bullet.set_active_status(true);
}

bool has_swarm_reached_bottom(const Swarm& swarm) noexcept {
    WorldCoordinate bottomright_position = swarm.get_bottomright_position();
    return bottomright_position.y >= max_world_coordinate;
}

void clear_screen() {
    std::print("\x1b[2J\x1b[H");
}

char alien_species_to_character(const Alien::Species species) noexcept {
    char alien_character = 0;
    switch (species) {
        case Alien::Species::Octopus: alien_character = 'O'; break;
        case Alien::Species::Crab:    alien_character = 'C'; break;
        case Alien::Species::Squid:   alien_character = 'S'; break;
    }
    return alien_character;
}

void render_swarm(const Swarm& swarm) {
    const std::uint8_t num_rows = swarm.get_rows();
    const std::uint8_t num_columns = swarm.get_columns();
    for (std::uint8_t row = 0u; row < num_rows; row++) {
        for (std::uint8_t col = 0u; col < num_columns; col++) {
            WorldCoordinate alien_world = swarm.get_alien_position(row, col);
            ScreenCoordinate alien_screen =
                world_to_screen(alien_world, screen_width, screen_height);
            Alien::Species alien_species = swarm.get_alien_species(row, col);
            char alien_character = alien_species_to_character(alien_species);
            std::print("\x1b[{};{}H{}",
                alien_screen.y + 1u, alien_screen.x + 1u, alien_character);
        }
    }
}

void render_cannon(const Cannon& cannon) {
    WorldCoordinate cannon_world = cannon.get_position();
    ScreenCoordinate cannon_screen =
        world_to_screen(cannon_world, screen_width, screen_height);
    const char cannon_character = 'P'; // P for "Player"
    std::print("\x1b[{};{}H{}",
        cannon_screen.y + 1u, cannon_screen.x + 1u, cannon_character);
}

void render_bullet(const Bullet& bullet) {
    if (!bullet.is_active()) {
        return;
    }
    WorldCoordinate bullet_world = bullet.get_position();
    ScreenCoordinate bullet_screen =
        world_to_screen(bullet_world, screen_width, screen_height);
    const char bullet_character = '|';
    std::print("\x1b[{};{}H{}",
        bullet_screen.y + 1u, bullet_screen.x + 1u, bullet_character);
}

void render_border() {
    const char border_character = '#';
    // Bottom wall
    for (std::uint8_t i = 1u; i <= screen_width + 1u; i++) {
        std::print("\x1b[{};{}H{}", screen_height + 2u, i, border_character);
    }
    // Right wall
    for (std::uint8_t i = 1u; i <= screen_height + 1u; i++) {
        std::print("\x1b[{};{}H{}", i, screen_width + 1u, border_character);
    }
}

void space_invaders() {
    // Configure terminal for nonblocking input
    Terminal terminal;

    // Initialize from file
    const std::filesystem::path config_file("config.txt");
    SpaceInvadersConfig config = parse_config_from_file(config_file);
    Player player(config.num_player_lives);
    Swarm swarm(config.num_swarm_rows, config.num_swarm_cols);
    Direction swarm_direction = Direction::Right;
    Cannon cannon(cannon_starting_position);
    Bullet cannon_bullet(Bullet::Category::Cannon);

    // Game loop
    using time_point = std::chrono::time_point<std::chrono::steady_clock>;
    time_point last_frame = std::chrono::steady_clock::now();
    float elapsed_time_seconds = 0.0f;
    bool is_game_over = false;
    while (!is_game_over) {
        // Time calculation
        time_point current_frame = std::chrono::steady_clock::now();
        float delta_time_seconds =
            (std::chrono::duration<float>(current_frame - last_frame)).count();
        elapsed_time_seconds += delta_time_seconds;
        last_frame = current_frame;

        // Check for input in a non-blocking manner
        Command command = read_keyboard_input();
        if (command == Command::Quit) {
            is_game_over = true;
        }

        // Process data
        move_swarm(swarm, swarm_direction, delta_time_seconds);
        move_bullet(cannon_bullet, Direction::Up, delta_time_seconds);
        if (command == Command::MoveLeft) {
            move_cannon(cannon, Direction::Left, delta_time_seconds);
        } else if (command == Command::MoveRight) {
            move_cannon(cannon, Direction::Right, delta_time_seconds);
        } else if (command == Command::FireBullet
            && !cannon_bullet.is_active()) {
            fire_bullet(cannon_bullet, cannon.get_position());
        }
        update_bullet_status(cannon_bullet);
        update_swarm_direction(swarm, swarm_direction);
        if (!is_game_over && has_swarm_reached_bottom(swarm)) {
            is_game_over = true;
        }

        // Render visuals
        clear_screen();
        render_border();
        render_swarm(swarm);
        render_cannon(cannon);
        render_bullet(cannon_bullet);
        std::println(); // flush buffer so previous print calls render
    }

    // Output results to file
    // TEMP: artificially inflate player's score
    player.update_score(100u);
    // TEMP: artificially inflate player's cleared rounds
    player.update_rounds_cleared();
    const std::filesystem::path output_file("results.txt");
    write_results_to_file(
        output_file, elapsed_time_seconds,
        player.get_score(), player.get_rounds_cleared());
}

} // anonymous namespace

