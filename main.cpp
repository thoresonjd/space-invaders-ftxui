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
#include "direction.hpp"
#include "grid.hpp"
#include "player.hpp"
#include "result.hpp"
#include "swarm.hpp"
#include <ftxui/ftxui.hpp>
#include <cassert>
#include <cctype>
#include <chrono>
#include <cstdint>
#include <exception>
#include <print>
#include <string>
#include <thread>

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
 * @brief The amount of time to yield CPU usage per frame.
 */
constexpr std::chrono::milliseconds cpu_yield_time =
    std::chrono::milliseconds{1};

/**
 * @brief The timeout in which, when exceeded, the cannon stops moving.
 */
constexpr double cannon_move_timeout = 50.0;

/**
 * @brief The speed in which the alien swarm travels across the grid.
 *
 * Units are in grid cells per second.
 */
constexpr std::uint8_t swarm_speed = 4u;

/**
 * @brief The speed in which the cannon travels horizontally across the grid.
 *
 * Units are in grid cells per second.
 */
constexpr std::uint8_t cannon_speed = 15u;

/**
 * @brief The speed in which a bullet travels across the grid.
 *
 * Units are in grid cells per second.
 */
constexpr std::uint8_t bullet_speed = 10u;

/**
 * @brief The number of milliseconds per second.
 */
constexpr double millis_per_second = 1'000.0;

/**
 * @brief The interval in which the alien swarm moves in milliseconds.
 */
constexpr double swarm_movement_interval = millis_per_second / swarm_speed;

/**
 * @brief The interval in which the cannon moves in milliseconds.
 */
constexpr double cannon_movement_interval = millis_per_second / cannon_speed;

/**
 * @brief The interval in which a bullet moves in milliseconds.
 */
constexpr double bullet_movement_interval = millis_per_second / bullet_speed;

/**
 * @brief Convert an alien species to a color representation.
 * @param[in] species The type of alien; the alien species.
 * @return The color representing the alien.
 */
ftxui::Color alien_species_to_color(const Alien::Species species) noexcept;

/**
 * @brief Render the alien swarm.
 * @param[in] canvas The canvas to render to.
 * @param[in] swarm The swarm to render.
 */
void render_swarm(ftxui::Canvas& canvas, const Swarm& swarm);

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
 * @brief Render the game scene.
 * @param[in] swarm The alien swarm.
 * @param[in] cannon The cannon.
 * @param[in] alien_bullet The bullet fired by the alien swarm.
 * @param[in] cannon_bullet The bullet fired by the cannon.
 * @param[in] player The player and their corresponding information.
 * @return An FTXUI element representing the scene.
 */
ftxui::Element render_scene(
    const Swarm& swarm,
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

void render_swarm(ftxui::Canvas& canvas, const Swarm& swarm) {
    ftxui::Cell cell;
    cell.character = "█";
    const std::size_t num_aliens = swarm.get_size();
    for (std::size_t i = 0u; i < num_aliens; i++) {
        Coordinate alien_pos = swarm.get_alien_position(i);
        Alien::Species alien_species = swarm.get_alien_species(i);
        assert(alien_species != Alien::Species::None);
        cell.foreground_color = alien_species_to_color(alien_species);
        canvas.DrawCell(
            alien_pos.x * canvas_width_scalar,
            alien_pos.y * canvas_height_scalar,
            cell);
    }
}

void render_cannon(ftxui::Canvas& canvas, const Cannon& cannon) {
    ftxui::Cell cell;
    cell.foreground_color = ftxui::Color::LightGreen;
    cell.character = "█";
    Coordinate cannon_pos = cannon.get_position();
    canvas.DrawCell(
        cannon_pos.x * canvas_width_scalar,
        cannon_pos.y * canvas_height_scalar,
        cell);
}

void render_bullet(ftxui::Canvas& canvas, const Bullet& bullet) {
    ftxui::Cell cell;
    cell.foreground_color = ftxui::Color::White;
    cell.character = '|';
    Coordinate bullet_pos = bullet.get_position();
    canvas.DrawCell(
        bullet_pos.x * canvas_width_scalar,
        bullet_pos.y * canvas_height_scalar,
        cell);
}

ftxui::Element render_scene(
    const Swarm& swarm,
    const Cannon& cannon,
    const AlienBullet& alien_bullet,
    const CannonBullet& cannon_bullet,
    const Player& player
) {
    ftxui::Canvas canvas(
        grid_width * canvas_width_scalar,
        grid_height * canvas_height_scalar);
    render_swarm(canvas, swarm);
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
            ftxui::text("←") | ftxui::bold, ftxui::text(" Move Left  "),
            ftxui::text("→") | ftxui::bold, ftxui::text(" Move Right  "),
            ftxui::text("SPACE") | ftxui::bold, ftxui::text(" Shoot  "),
            ftxui::text("Q") | ftxui::bold, ftxui::text(" Quit "),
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
            const char character = static_cast<char>(
                std::toupper(event.character()[0]));
            switch (character) {
                case ' ':  {
                    if (!cannon_bullet.is_active()) {
                        Coordinate bullet_pos = cannon.get_position();
                        bullet_pos.y--;
                        cannon_bullet.fire(bullet_pos);
                    }
                    return true;
                }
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
            player.get_score(), player.get_rounds_cleared());

    } catch (const std::exception& e) {
        std::println("Exception thrown: {}", e.what());
    }
}

void space_invaders(Player& player, const SpaceInvadersConfig config) {
    // Entity setup
    Swarm swarm(config.num_swarm_rows, config.num_swarm_cols);
    Cannon cannon(cannon_starting_position);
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
    double last_cannon_move_time = 0.0;
    double last_cannon_bullet_move_time = 0.0;
    double last_alien_bullet_move_time = 0.0;
    double last_key_press_time = 0.0;

    // FTXUI setup
    auto render_func = [
        &swarm, &cannon, &alien_bullet, &cannon_bullet, &player
    ] {
        return render_scene(swarm, cannon, alien_bullet, cannon_bullet, player);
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

        // Update swarm
        if (elapsed_time_milliseconds - last_swarm_move_time 
            >= swarm_movement_interval
        ) {
            swarm.advance();
            last_swarm_move_time += swarm_movement_interval;
        }
        if (!is_game_over && swarm.has_reached_bottom()) {
            is_game_over = true;
        }

        // Update cannon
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

        // Update bullets
        if (elapsed_time_milliseconds - last_cannon_bullet_move_time
            >= bullet_movement_interval
        ) {
            if (cannon_bullet.is_active()) {
                cannon_bullet.move();
            }
            last_cannon_bullet_move_time += bullet_movement_interval;
        }
        if (elapsed_time_milliseconds - last_alien_bullet_move_time
            >= bullet_movement_interval
        ) {
            if (alien_bullet.is_active()) {
                alien_bullet.move();
            } else {
                Coordinate random_alien_pos =
                    swarm.get_random_unobstructed_alien_position();
                random_alien_pos.y++;
                alien_bullet.fire(random_alien_pos);
            }
            last_alien_bullet_move_time += bullet_movement_interval;
        }

        // Collision detection
        if (cannon_bullet.is_active()) {
            const Alien::Species species =
                swarm.kill_alien(cannon_bullet.get_position());
            if (species != Alien::Species::None) {
                cannon_bullet.deactivate();
                player.update_score(Alien::species_to_score(species));
            }
        }
        if (!swarm.get_size()) {
            player.clear_round();
            cannon.reset_position();
            swarm.repopulate();
        }
        else if (alien_bullet.is_active()
            && alien_bullet.get_position() == cannon.get_position()
        ) {
            alien_bullet.deactivate();
            cannon.reset_position();
            player.lose_life();
            if (!player.get_remaining_lives()) {
                app.Exit();
            }
        }

        // Flush output buffer
        app.PostEvent(ftxui::Event::Custom);

        // Reduce CPU utilization with small yield time
        std::this_thread::sleep_for(cpu_yield_time);
    }
    player.update_elapsed_time(elapsed_time_milliseconds);
}

} // anonymous namespace

