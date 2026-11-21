/**
 * @file main.cpp
 * @brief Space Invaders
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "alien.hpp"
#include "bullet.hpp"
#include "bunker.hpp"
#include "cannon.hpp"
#include "config.hpp"
#include "direction.hpp"
#include "grid.hpp"
#include "player.hpp"
#include "result.hpp"
#include "saucer.hpp"
#include "swarm.hpp"
#include <ftxui/ftxui.hpp>
#include <array>
#include <cassert>
#include <cctype>
#include <chrono>
#include <cstdint>
#include <exception>
#include <filesystem>
#include <format>
#include <print>
#include <random>
#include <string>
#include <thread>
#include <utility>

namespace {

/**
 * @brief The title of the game, which is displayed with the game grid.
 */
const std::string game_title = "Space Invaders";

/**
 * @brief The horizontal multiplier to plot coordinates to the rendered canvas.
 */
constexpr std::uint8_t canvas_width_scalar = 2u;

/**
 * @brief The vertical multiplier to plot coordinates to the rendered canvas.
 */
constexpr std::uint8_t canvas_height_scalar = 4u;

/**
 * @brief The starting position of the cannon.
 */
constexpr Coordinate cannon_starting_position = {
    .x = static_cast<std::uint8_t>(grid_width / 2u),
    .y = grid_height - 1u
};

/**
 * @brief The timeout threshold after which the cannon stops moving.
 */
constexpr double cannon_move_timeout = 50.0;

/**
 * @brief The speed at which the alien swarm travels across the grid.
 *
 * Units are in grid cells per second.
 */
constexpr std::uint8_t swarm_speed = 4u;

/**
 * @brief The speed at which the flying saucer travels across the grid.
 *
 * Units are in grid cells per second.
 */
constexpr std::uint8_t saucer_speed = 7u;

/**
 * @brief The speed at which the cannon travels horizontally across the grid.
 *
 * Units are in grid cells per second.
 */
constexpr std::uint8_t cannon_speed = 15u;

/**
 * @brief The speed at which a bullet travels across the grid.
 *
 * Units are in grid cells per second.
 */
constexpr std::uint8_t bullet_speed = 10u;

/**
 * @brief The probability in which the flying saucer will spawn.
 */
constexpr double saucer_spawn_chance = 0.005;

/**
 * @brief The number of milliseconds per second.
 */
constexpr double millis_per_second = 1'000.0;

/**
 * @brief The targeted frames per second.
 */
constexpr double frames_per_second = 60.0;

/**
 * @brief The amout of milliseconds to sleep for between frames.
 */
constexpr std::chrono::milliseconds cpu_yield_time_per_frame =
    std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::duration<double, std::milli>(
            millis_per_second / frames_per_second));

/**
 * @brief The interval at which the alien swarm moves in milliseconds.
 */
constexpr double swarm_movement_interval = millis_per_second / swarm_speed;

/**
 * @brief The interval at which the flying saucer moves in milliseconds.
 */
constexpr double saucer_movement_interval = millis_per_second / saucer_speed;

/**
 * @brief The interval at which the cannon moves in milliseconds.
 */
constexpr double cannon_movement_interval = millis_per_second / cannon_speed;

/**
 * @brief The interval at which a bullet moves in milliseconds.
 */
constexpr double bullet_movement_interval = millis_per_second / bullet_speed;

/**
 * @brief The number of bunkers.
 */
constexpr std::uint8_t num_bunkers = 4u;

/**
 * @brief A collection of destructible bunkers.
 */
using Bunkers = std::array<Bunker, num_bunkers>;

/**
 * @brief Create the bunkers.
 *
 * Four bunkers are evenly spaced. The first bunker resides at 20% of the width
 * of the screen, the second bunker resides at 40%, the third at 60%, and the
 * fourth at 80%.
 *
 * The bunkers reside on the same plane, separated from the player by one empty
 * row.
 *
 * @return The collection of bunkers.
 */
Bunkers init_bunkers();

/**
 * @brief Update the alien swarm.
 * @param[in,out] swarm The alien swarm.
 * @param[in] elapsed_time_milliseconds The time elapsed since the game started.
 * @param[in,out] last_swarm_move_time The last time the swarm moved.
 * @param[in,out] is_game_over Whether the game should end or not.
 */
void update_swarm(
    Swarm& swarm,
    const double elapsed_time_milliseconds,
    double& last_swarm_move_time,
    bool& is_game_over) noexcept;

/**
 * @brief Update the flying saucer.
 * @param[in,out] saucer The flying saucer.
 * @param[in] elapsed_time_milliseconds The time elapsed since the game started.
 * @param[in,out] last_saucer_move_time The last time the saucer moved.
 */
void update_saucer(
    Saucer& saucer,
    const double elapsed_time_milliseconds,
    double& last_saucer_move_time) noexcept;

/**
 * @brief Update the cannon.
 * @param[in,out] cannon The cannon.
 * @param[in,out] cannon_direction The cannon's direction of travel.
 * @param[in] elapsed_time_milliseconds The time elapsed since the game started.
 * @param[in] last_key_press_time The last time a keyboard key was pressed.
 * @param[in,out] last_cannon_move_time The last time the cannon moved.
 */
void update_cannon(
    Cannon& cannon,
    Direction& cannon_direction,
    const double elapsed_time_milliseconds,
    const double last_key_press_time,
    double& last_cannon_move_time) noexcept;

/**
 * @brief Update the bullet fired by the cannon.
 * @param[in,out] cannon_bullet The bullet fired by the cannon.
 * @param[in] elapsed_time_milliseconds The time elapsed since the game started.
 * @param[in,out] last_cannon_bullet_move_time The last time the bullet moved.
 */
void update_cannon_bullet(
    CannonBullet& cannon_bullet,
    const double elapsed_time_milliseconds,
    double& last_cannon_bullet_move_time) noexcept;

/**
 * @brief Update the bullet fired by an alien.
 * @param[in,out] alien_bullet The bullet fired by an alien within the swarm.
 * @param[in] swarm The alien swarm.
 * @param[in] elapsed_time_milliseconds The time elapsed since the game started.
 * @param[in,out] last_alien_bullet_move_time The last time the bullet moved.
 */
void update_alien_bullet(
    AlienBullet& alien_bullet,
    const Swarm& swarm,
    const double elapsed_time_milliseconds,
    double& last_alien_bullet_move_time) noexcept;

/**
 * @brief Detect and process collision between entities.
 * @param[in,out] bunkers A collection of bunkers.
 * @param[in,out] cannon The cannon.
 * @param[in,out] saucer The flying saucer.
 * @param[in,out] swarm The alien swarm.
 * @param[in,out] cannon_bullet The bullet fired by the cannon.
 * @param[in,out] alien_bullet The bullet fired by an alien within the swarm.
 * @param[in,out] player The player's data.
 * @param[in,out] is_game_over Whether the game should end or not.
 * @param[in,out] app The FTXUI application.
 */
void handle_collision(
    Bunkers& bunkers,
    Cannon& cannon,
    Saucer& saucer,
    Swarm& swarm,
    CannonBullet& cannon_bullet,
    AlienBullet& alien_bullet,
    Player& player,
    bool& is_game_over,
    ftxui::ScreenInteractive& app) noexcept;

/**
 * @brief Convert an alien species to a color representation.
 * @param[in] species The type of alien; the alien species.
 * @return The color representing the alien.
 */
ftxui::Color alien_species_to_color(const Alien::Species species) noexcept;

/**
 * @brief Convert bunker integrity to a color representation.
 * @param[in] integrity The bunker integrity/severity of damage taken.
 * @return The color representing the bunker segment.
 */
ftxui::Color bunker_integrity_to_color(
    const Bunker::Segment::Integrity integrity) noexcept;

/**
 * @brief Render the alien swarm.
 * @param[in] canvas The canvas to render to.
 * @param[in] swarm The swarm to render.
 */
void render_swarm(ftxui::Canvas& canvas, const Swarm& swarm);

/**
 * @brief Render the flying saucer.
 * @param[in] canvas The canvas to render to.
 * @param[in] saucer The flying saucer to render.
 */
void render_saucer(ftxui::Canvas& canvas, const Saucer& saucer);

/**
 * @brief Render the cannon.
 * @param[in] canvas The canvas to render to.
 * @param[in] cannon The cannon to render.
 */
void render_cannon(ftxui::Canvas& canvas, const Cannon& cannon);

/**
 * @brief Render a bullet.
 * @param[in] canvas The canvas to render to.
 * @param[in] bullet The bullet to render.
 */
void render_bullet(ftxui::Canvas& canvas, const Bullet& bullet);

/**
 * @brief Render a bunker.
 * @param[in] canvas The canvas to render to.
 * @param[in] bunker The bunker to render.
 */
void render_bunker(ftxui::Canvas& canvas, const Bunker& bunker);

/**
 * @brief Render the bunkers.
 * @param[in] canvas The canvas to render to.
 * @param[in] bunkers The collection of bunkers.
 */
void render_bunkers(ftxui::Canvas& canvas, const Bunkers& bunkers);

/**
 * @brief Render the game scene.
 * @param[in] swarm The alien swarm.
 * @param[in] saucer The flying saucer.
 * @param[in] bunkers The collection of bunkers to render.
 * @param[in] cannon The cannon.
 * @param[in] alien_bullet The bullet fired by the alien swarm.
 * @param[in] cannon_bullet The bullet fired by the cannon.
 * @param[in] player The player and their corresponding information.
 * @return An FTXUI element representing the scene.
 */
ftxui::Element render_scene(
    const Swarm& swarm,
    const Saucer& saucer,
    const Bunkers& bunkers,
    const Cannon& cannon,
    const AlienBullet& alien_bullet,
    const CannonBullet& cannon_bullet,
    const Player& player);

/**
 * @brief Initializes FTXUI event/input handling.
 * @param[in,out] app An FTXUI application.
 * @param[in,out] component An FTXUI component.
 * @param[in,out] cannon_bullet The bullet fired by the cannon.
 * @param[in] cannon The cannon.
 * @param[in,out] cannon_direction The cannon's direction of travel.
 * @param[in,out] last_key_press_time The last time a key was pressed.
 * @param[in,out] elapsed_time_milliseconds The total time elapsed since the
 *                game started.
 */
void init_event_handling(
    ftxui::ScreenInteractive& app,
    ftxui::Component& component,
    Bullet& cannon_bullet,
    const Cannon& cannon,
    Direction& cannon_direction,
    double& last_key_press_time,
    double& elapsed_time_milliseconds);

/**
 * @brief Run the Space Invaders game and catch any exceptions thrown.
 */
void try_space_invaders();

/**
 * @brief Run the Space Invaders game.
 * @param[in,out] player The player's data.
 * @param[in] config The Space Invaders game configuration.
 */
void space_invaders(Player& player, const SpaceInvadersConfig config);

} // anonymous namespace

int main() {
    try_space_invaders();
    return 0;
}

namespace {

Bunkers init_bunkers() {
    Bunkers bunkers;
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
            (grid_width * x_percentage) - (bunkers[i].get_width() / 2u));
        const std::uint8_t y_pos = static_cast<std::uint8_t>(
            cannon_starting_position.y - (bunkers[i].get_height() + 1u));

        bunkers[i] = Bunker({ .x = x_pos, .y = y_pos});
    }
    return bunkers;
}

void update_swarm(
    Swarm& swarm,
    const double elapsed_time_milliseconds,
    double& last_swarm_move_time,
    bool& is_game_over
) noexcept {
    if (elapsed_time_milliseconds - last_swarm_move_time
        >= swarm_movement_interval
    ) {
        swarm.advance();
        last_swarm_move_time += swarm_movement_interval;
    }
    if (!is_game_over && swarm.has_reached_bottom()) {
        is_game_over = true;
    }
}

void update_cannon(
    Cannon& cannon,
    Direction& cannon_direction,
    const double elapsed_time_milliseconds,
    const double last_key_press_time,
    double& last_cannon_move_time
) noexcept {
    if (cannon_direction != Direction::None
        && elapsed_time_milliseconds - last_key_press_time
        > cannon_move_timeout
    ) {
        cannon_direction = Direction::None;
    }
    if (elapsed_time_milliseconds - last_cannon_move_time
        >= cannon_movement_interval
    ) {
        if (cannon_direction != Direction::None) {
            cannon.move(cannon_direction);
        }
        last_cannon_move_time += cannon_movement_interval;
    }
}

void update_saucer(
    Saucer& saucer,
    const double elapsed_time_milliseconds,
    double& last_saucer_move_time
) noexcept {
    if (!saucer.is_active()) {
        thread_local std::mt19937 generator(std::random_device{}());
        thread_local std::bernoulli_distribution distribution(
            saucer_spawn_chance);
        if (distribution(generator)) {
            saucer.activate();
            last_saucer_move_time = elapsed_time_milliseconds;
        }
    } else if (elapsed_time_milliseconds - last_saucer_move_time
        >= saucer_movement_interval
    ) {
        saucer.move();
        last_saucer_move_time += saucer_movement_interval;
    }
}

void update_cannon_bullet(
    CannonBullet& cannon_bullet,
    const double elapsed_time_milliseconds,
    double& last_cannon_bullet_move_time
) noexcept {
    if (elapsed_time_milliseconds - last_cannon_bullet_move_time
        >= bullet_movement_interval
    ) {
        if (cannon_bullet.is_active()) {
            cannon_bullet.move();
        }
        last_cannon_bullet_move_time += bullet_movement_interval;
    }
}

void update_alien_bullet(
    AlienBullet& alien_bullet,
    const Swarm& swarm,
    const double elapsed_time_milliseconds,
    double& last_alien_bullet_move_time
) noexcept {
    if (elapsed_time_milliseconds - last_alien_bullet_move_time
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
        last_alien_bullet_move_time += bullet_movement_interval;
    }
}

void handle_collision(
    Bunkers& bunkers,
    Cannon& cannon,
    Saucer& saucer,
    Swarm& swarm,
    CannonBullet& cannon_bullet,
    AlienBullet& alien_bullet,
    Player& player,
    bool& is_game_over,
    ftxui::ScreenInteractive& app
) noexcept {
    if (cannon_bullet.is_active()) {
        const Coordinate bullet_pos = cannon_bullet.get_position();
        const Alien::Species species =
            swarm.kill_alien(bullet_pos);
        if (species != Alien::Species::None) {
            cannon_bullet.deactivate();
            player.update_score(Alien::species_to_score(species));
        } else if (bullet_pos == saucer.get_position()) {
            cannon_bullet.deactivate();
            saucer.deactivate();
            player.update_score(saucer.get_score());
        } else {
            for (Bunker& bunker : bunkers) {
                if (bunker.damage_segment(bullet_pos)) {
                    cannon_bullet.deactivate();
                    break;
                }
            }
        }
    }
    if (!swarm.get_size()) {
        player.clear_round();
        cannon.reset_position();
        cannon_bullet.deactivate();
        alien_bullet.deactivate();
        swarm.repopulate();
    } else {
        if (alien_bullet.is_active()) {
            const Coordinate bullet_pos = alien_bullet.get_position();
            if (bullet_pos == cannon.get_position()) {
                alien_bullet.deactivate();
                cannon.reset_position();
                player.lose_life();
                if (!player.get_remaining_lives()) {
                    app.Exit();
                    is_game_over = true;
                }
            } else {
                for (Bunker& bunker : bunkers) {
                    if (bunker.damage_segment(bullet_pos)) {
                        alien_bullet.deactivate();
                        break;
                    }
                }
            }
        }
        const std::size_t num_aliens = swarm.get_size();
        for (Bunker& bunker : bunkers) {
            for (std::size_t i = 0; i < num_aliens; i++) {
                bunker.destroy_segment(swarm.get_alien_position(i));
            }
        }
    }
}

ftxui::Color alien_species_to_color(const Alien::Species species) noexcept {
    assert(species != Alien::Species::None);
    ftxui::Color color;
    switch (species) {
        case Alien::Species::Squid:   color = ftxui::Color::CyanLight;    break;
        case Alien::Species::Crab:    color = ftxui::Color::BlueLight;    break;
        case Alien::Species::Octopus: color = ftxui::Color::MediumPurple; break;
        case Alien::Species::None:    color = ftxui::Color::White;        break;
    }
    return color;
}

ftxui::Color bunker_integrity_to_color(
    const Bunker::Segment::Integrity integrity
) noexcept {
    ftxui::Color color;
    switch (integrity) {
        case Bunker::Segment::Integrity::Strong:    color = ftxui::Color::Green;   break;
        case Bunker::Segment::Integrity::Fair:      color = ftxui::Color::Yellow;  break;
        case Bunker::Segment::Integrity::Weak:      color = ftxui::Color::Orange1; break;
        case Bunker::Segment::Integrity::Destroyed: color = ftxui::Color::White;   break;
    }
    return color;
}

void render_swarm(ftxui::Canvas& canvas, const Swarm& swarm) {
    ftxui::Cell cell;
    cell.character = "█";
    const std::size_t num_aliens = swarm.get_size();
    for (std::size_t i = 0u; i < num_aliens; i++) {
        const Coordinate alien_pos = swarm.get_alien_position(i);
        const Alien::Species alien_species = swarm.get_alien_species(i);
        assert(alien_species != Alien::Species::None);
        cell.foreground_color = alien_species_to_color(alien_species);
        canvas.DrawCell(
            alien_pos.x * canvas_width_scalar,
            alien_pos.y * canvas_height_scalar,
            cell);
    }
}

void render_saucer(ftxui::Canvas& canvas, const Saucer& saucer) {
    ftxui::Cell cell;
    cell.foreground_color = ftxui::Color::Red;
    cell.character = "█";
    const Coordinate saucer_pos = saucer.get_position();
    canvas.DrawCell(
        saucer_pos.x * canvas_width_scalar,
        saucer_pos.y * canvas_height_scalar,
        cell);
}

void render_cannon(ftxui::Canvas& canvas, const Cannon& cannon) {
    ftxui::Cell cell;
    cell.foreground_color = ftxui::Color::LightGreen;
    cell.character = "█";
    const Coordinate cannon_pos = cannon.get_position();
    canvas.DrawCell(
        cannon_pos.x * canvas_width_scalar,
        cannon_pos.y * canvas_height_scalar,
        cell);
}

void render_bullet(ftxui::Canvas& canvas, const Bullet& bullet) {
    ftxui::Cell cell;
    cell.foreground_color = ftxui::Color::White;
    cell.character = '|';
    const Coordinate bullet_pos = bullet.get_position();
    canvas.DrawCell(
        bullet_pos.x * canvas_width_scalar,
        bullet_pos.y * canvas_height_scalar,
        cell);
}

void render_bunker(ftxui::Canvas& canvas, const Bunker& bunker) {
    ftxui::Cell cell;
    cell.character = "█";
    const std::size_t num_segments = bunker.get_size();
    for (std::size_t i = 0u; i < num_segments; i++) {
        const Coordinate segment_pos = bunker.get_segment_position(i);
        const Bunker::Segment::Integrity segment_integrity =
            bunker.get_segment_integrity(i);
        cell.foreground_color = bunker_integrity_to_color(segment_integrity);
        if (segment_integrity != Bunker::Segment::Integrity::Destroyed) {
            canvas.DrawCell(
                segment_pos.x * canvas_width_scalar,
                segment_pos.y * canvas_height_scalar,
                cell);
        }
    }
}

void render_bunkers(ftxui::Canvas& canvas, const Bunkers& bunkers) {
    for (const Bunker& bunker : bunkers) {
        render_bunker(canvas, bunker);
    }
}

ftxui::Element render_scene(
    const Swarm& swarm,
    const Saucer& saucer,
    const Bunkers& bunkers,
    const Cannon& cannon,
    const AlienBullet& alien_bullet,
    const CannonBullet& cannon_bullet,
    const Player& player
) {
    ftxui::Canvas canvas(
        grid_width * canvas_width_scalar,
        grid_height * canvas_height_scalar);
    render_swarm(canvas, swarm);
    if (saucer.is_active()) {
        render_saucer(canvas, saucer);
    }
    render_bunkers(canvas, bunkers);
    render_cannon(canvas, cannon);
    if (cannon_bullet.is_active()) {
        render_bullet(canvas, cannon_bullet);
    }
    if (alien_bullet.is_active()) {
        render_bullet(canvas, alien_bullet);
    }
    return ftxui::vbox({
        ftxui::text(game_title) | ftxui::bold | ftxui::center,
        ftxui::hbox({
            ftxui::text("Score: ") | ftxui::bold,
            ftxui::text(std::format("{}", player.get_score())),
            ftxui::text("  "),
            ftxui::text("Lives: ") | ftxui::bold,
            ftxui::text(std::format("{}", player.get_remaining_lives())),
            ftxui::text("  "),
            ftxui::text("Rounds Cleared: ") | ftxui::bold,
            ftxui::text(std::format("{}", player.get_rounds_cleared()))
        }) | ftxui::center,
        ftxui::canvas(std::move(canvas)) | ftxui::border | ftxui::center,
        ftxui::hbox({
            ftxui::text(" A/← ") | ftxui::bold | ftxui::inverted,
            ftxui::text(" Move Left  "),
            ftxui::text(" D/→ ") | ftxui::bold | ftxui::inverted,
            ftxui::text(" Move Right  "),
            ftxui::text(" SPACE ") | ftxui::bold | ftxui::inverted,
            ftxui::text(" Shoot  "),
            ftxui::text(" Q ") | ftxui::bold | ftxui::inverted,
            ftxui::text(" Quit "),
        }) | ftxui::center
    });
}

void init_event_handling(
    ftxui::ScreenInteractive& app,
    ftxui::Component& component,
    Bullet& cannon_bullet,
    const Cannon& cannon,
    Direction& cannon_direction,
    double& last_key_press_time,
    double& elapsed_time_milliseconds
) {
    auto on_event = [
        &app, &cannon_bullet, &cannon, &cannon_direction,
        &last_key_press_time, &elapsed_time_milliseconds
    ](ftxui::Event event) {
        if (event.is_character()) {
            const unsigned char character = static_cast<unsigned char>(
                std::toupper(static_cast<unsigned char>(event.character()[0])));
            switch (character) {
                case ' ':  {
                    if (!cannon_bullet.is_active()) {
                        Coordinate bullet_pos = cannon.get_position();
                        bullet_pos.y--;
                        cannon_bullet.fire(bullet_pos);
                    }
                    return true;
                }
                case 'A':
                    cannon_direction = Direction::Left;
                    last_key_press_time = elapsed_time_milliseconds;
                    return true;
                case 'D':
                    cannon_direction = Direction::Right;
                    last_key_press_time = elapsed_time_milliseconds;
                    return true;
                case 'Q':
                    app.Exit();
                    return true;
            }
        }

        if (event == ftxui::Event::ArrowLeft) {
            cannon_direction = Direction::Left;
            last_key_press_time = elapsed_time_milliseconds;
            return true;
        }
        if (event == ftxui::Event::ArrowRight) {
            cannon_direction = Direction::Right;
            last_key_press_time = elapsed_time_milliseconds;
            return true;
        }
        if (event == ftxui::Event::Escape) {
            app.Exit();
            return true;
        }
        return false;
    };
    component = ftxui::CatchEvent(component, on_event);
}

void try_space_invaders() {
    try {

        // Parse Space Invaders configuration from file
        const std::filesystem::path config_file("config.txt");
        SpaceInvadersConfig config = parse_config(config_file);
        Player player(config.num_player_lives);

        // Play Space Invaders
        space_invaders(player, config);

        // Output results to file
        const std::filesystem::path output_file("results.txt");
        write_results_to_file(
            output_file, player.get_elapsed_time() / millis_per_second,
            player.get_score(), player.get_aliens_eliminated(),
            player.get_rounds_cleared());

    } catch (const std::exception& e) {
        std::println("Exception thrown: {}", e.what());
    }
}

void space_invaders(Player& player, const SpaceInvadersConfig config) {
    // Entity setup
    Saucer saucer;
    Swarm swarm(config.num_swarm_rows, config.num_swarm_cols);
    Cannon cannon(cannon_starting_position);
    Bunkers bunkers = init_bunkers();
    Direction cannon_direction = Direction::None;
    CannonBullet cannon_bullet;
    AlienBullet alien_bullet;

    // Time setup
    using hirez_clock = std::chrono::high_resolution_clock;
    using time_point = std::chrono::time_point<hirez_clock>;
    using duration = std::chrono::duration<double, std::milli>;
    double delta_time_milliseconds = 0.0;
    double elapsed_time_milliseconds = 0.0;
    double last_swarm_move_time = 0.0;
    double last_saucer_move_time = 0.0;
    double last_cannon_move_time = 0.0;
    double last_cannon_bullet_move_time = 0.0;
    double last_alien_bullet_move_time = 0.0;
    double last_key_press_time = 0.0;

    // FTXUI setup
    auto render_func = [
        &swarm, &saucer, &bunkers, &cannon,
        &alien_bullet, &cannon_bullet, &player
    ] {
        return render_scene(
            swarm, saucer, bunkers, cannon,
            alien_bullet, cannon_bullet, player);
    };
    ftxui::Component component = ftxui::Renderer(render_func);
    ftxui::ScreenInteractive app = ftxui::ScreenInteractive::FitComponent();
    init_event_handling(
        app, component, cannon_bullet, cannon, cannon_direction,
        last_key_press_time, elapsed_time_milliseconds);

    // Game loop
    time_point last_frame = hirez_clock::now();
    bool is_game_over = false;
    ftxui::Loop loop(&app, component);
    while (!loop.HasQuitted() && !is_game_over) {
        // Time calculation
        time_point current_frame = hirez_clock::now();
        delta_time_milliseconds =
            (duration(current_frame - last_frame)).count();
        elapsed_time_milliseconds += delta_time_milliseconds;
        last_frame = current_frame;

        // Handle input and render visuals
        loop.RunOnce();

        // Update bullets
        update_cannon_bullet(
            cannon_bullet, elapsed_time_milliseconds,
            last_cannon_bullet_move_time);
        update_alien_bullet(
            alien_bullet, swarm, elapsed_time_milliseconds,
            last_alien_bullet_move_time);

        // Collision detection
        handle_collision(
            bunkers, cannon, saucer, swarm, cannon_bullet, alien_bullet,
            player, is_game_over, app);

        // Update aliens + cannon
        update_swarm(
            swarm, elapsed_time_milliseconds,
            last_swarm_move_time, is_game_over);
        update_saucer(
            saucer, elapsed_time_milliseconds,
            last_saucer_move_time);
        update_cannon(
            cannon, cannon_direction, elapsed_time_milliseconds,
            last_key_press_time, last_cannon_move_time);

        // Post an event to trigger a redraw for each frame
        app.PostEvent(ftxui::Event::Custom);

        // Sleep to target desired frames per second
        std::this_thread::sleep_until(last_frame + cpu_yield_time_per_frame);
    }
    player.update_elapsed_time(elapsed_time_milliseconds);
}

} // anonymous namespace

