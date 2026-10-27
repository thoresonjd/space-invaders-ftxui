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
#include <thread>

namespace {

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
    .y = static_cast<std::uint8_t>(grid_height * 0.95f)
};

/**
 * @brief The amount of time to yield CPU usage per frame.
 */
constexpr std::chrono::milliseconds cpu_yield_time =
    std::chrono::milliseconds{1};

/**
 * @brief Stop moving the cannon if no input is received within this timeout.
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
 * @brief The interval in which the alien swarm moves in milliseconds.
 */
constexpr double swarm_movement_interval = 1'000.0 / swarm_speed;

/**
 * @brief The interval in which the moves moves in milliseconds.
 */
constexpr double cannon_movement_interval = 1'000.0 / cannon_speed;

/**
 * @brief The interval in which a bullet moves in milliseconds.
 */
constexpr double bullet_movement_interval = 1'000.0 / bullet_speed;

/**
 * @brief March the alien swarm left, right, or down.
 * @param[in,out] swarm The alien swarm.
 * @param[in,out] direction The swarm's direction of travel.
 */
void advance_swarm(Swarm& swarm, Direction& direction) noexcept;

/**
 * @brief Determine whether the invading alien swarm has reached the bottom of
 *        the grid/screen.
 * @param[in] swarm The alien swarm.
 * @return True if the alien swarm has reached the bottom, false otherwise.
 */
bool has_swarm_reached_bottom(const Swarm& swarm) noexcept;

/**
 * @brief Convert an alien species to a color representation.
 * @param[in] species The type of alien/the alien species.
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
 * @param[in] cannon_bullet The bullet fired by the cannon.
 * @return An FTXUI element representing the scene.
 */
ftxui::Element render_scene(
    const Swarm& swarm, const Cannon& cannon, const Bullet& cannon_bullet);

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

void advance_swarm(Swarm& swarm, Direction& direction) noexcept {
    Coordinate topleft_position = swarm.get_topleft_position();
    Coordinate bottomright_position = swarm.get_bottomright_position();
    if (direction == Direction::Down) {
        if (bottomright_position.x >= grid_width - 1u) {
            direction = Direction::Left;
        } else if (topleft_position.x <= 0u) {
            direction = Direction::Right;
        }
    } else if (bottomright_position.x >= grid_width - 1u
        || topleft_position.x <= 0u) {
        direction = Direction::Down;
    }
    swarm.move(direction);
}

bool has_swarm_reached_bottom(const Swarm& swarm) noexcept {
    Coordinate bottomright_position = swarm.get_bottomright_position();
    return bottomright_position.y >= grid_height;
}

ftxui::Color alien_species_to_color(const Alien::Species species) noexcept {
    ftxui::Color color;
    switch (species) {
        case Alien::Species::Squid:   color = ftxui::Color::CyanLight;    break;
        case Alien::Species::Crab:    color = ftxui::Color::BlueLight;    break;
        case Alien::Species::Octopus: color = ftxui::Color::MediumPurple; break;
    }
    return color;
}

void render_swarm(ftxui::Canvas& canvas, const Swarm& swarm) {
    ftxui::Cell cell;
    cell.character = "█";
    const std::uint8_t num_rows = swarm.get_rows();
    const std::uint8_t num_columns = swarm.get_columns();
    for (std::uint8_t row = 0u; row < num_rows; row++) {
        for (std::uint8_t col = 0u; col < num_columns; col++) {
            Coordinate alien_pos = swarm.get_alien_position(row, col);
            Alien::Species alien_species = swarm.get_alien_species(row, col);
            cell.foreground_color = alien_species_to_color(alien_species);
            canvas.DrawCell(
                alien_pos.x * canvas_width_scalar,
                alien_pos.y * canvas_height_scalar,
                cell);
        }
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
    const Swarm& swarm, const Cannon& cannon, const Bullet& cannon_bullet
) {
    ftxui::Canvas canvas(
        grid_width * canvas_width_scalar,
        grid_height * canvas_height_scalar);
    render_swarm(canvas, swarm);
    render_cannon(canvas, cannon);
    if (cannon_bullet.is_active()) {
        render_bullet(canvas, cannon_bullet);
    }
    return ftxui::canvas(std::move(canvas)) | ftxui::border;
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

void space_invaders() {
    // Initialize from file
    const std::filesystem::path config_file("config.txt");
    SpaceInvadersConfig config = parse_config(config_file);
    Player player(config.num_player_lives);
    Swarm swarm(config.num_swarm_rows, config.num_swarm_cols);
    Cannon cannon(cannon_starting_position);
    Bullet cannon_bullet(Bullet::Category::Cannon);
    Direction swarm_direction = Direction::Right;
    Direction cannon_direction = Direction::None;

    // Time setup
    using hirez_clock = std::chrono::high_resolution_clock;
    using time_point = std::chrono::time_point<hirez_clock>;
    double delta_time_milliseconds = 0.0;
    double elapsed_time_milliseconds = 0.0;
    double last_swarm_move_time = 0.0;
    double last_cannon_move_time = 0.0;
    double last_cannon_bullet_move_time = 0.0;
    double last_key_press_time = 0.0;

    // FTXUI setup
    auto render_func = [&swarm, &cannon, &cannon_bullet] {
        return render_scene(swarm, cannon, cannon_bullet);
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
            (std::chrono::duration<double, std::milli>(current_frame - last_frame)).count();
        elapsed_time_milliseconds += delta_time_milliseconds;
        last_frame = current_frame;

        // Handle input and render visuals
        loop.RunOnce();

        // Update swarm
        if (elapsed_time_milliseconds - last_swarm_move_time >= swarm_movement_interval) {
            advance_swarm(swarm, swarm_direction);
            last_swarm_move_time += swarm_movement_interval;
        }
        if (!is_game_over && has_swarm_reached_bottom(swarm)) {
            is_game_over = true;
        }

        // Update cannon
        if (cannon_direction != Direction::None) {
            if (elapsed_time_milliseconds - last_key_press_time > cannon_move_timeout) {
                cannon_direction = Direction::None;
            }
        }
        if (elapsed_time_milliseconds - last_cannon_move_time >= cannon_movement_interval) {
            if (cannon_direction != Direction::None) {
                cannon.move(cannon_direction);
            }
            last_cannon_move_time += cannon_movement_interval;
        }

        // Update cannon bullet
        if (elapsed_time_milliseconds - last_cannon_bullet_move_time >= bullet_movement_interval) {
            if (cannon_bullet.is_active()) {
                cannon_bullet.move(Direction::Up);
            }
            last_cannon_bullet_move_time += bullet_movement_interval;
        }

        // Flush output buffer
        app.PostEvent(ftxui::Event::Custom);

        // Reduce CPU utilization with small yield time
        std::this_thread::sleep_for(cpu_yield_time);
    }

    // Output results to file
    // TEMP: artificially inflate player's score,
    //       rounds completed, aliens eliminated
    const std::uint8_t new_player_score = 100u;
    player.update_score(new_player_score);
    player.update_rounds_cleared();
    player.update_aliens_eliminated();
    const std::filesystem::path output_file("results.txt");
    write_results_to_file(
        output_file, static_cast<float>(elapsed_time_milliseconds * 1'000.0),
        player.get_score(), player.get_rounds_cleared(),
        player.get_aliens_eliminated());
}

} // anonymous namespace

