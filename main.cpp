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
#include <ftxui/ftxui.hpp>
#include <cassert>
#include <cctype>
#include <chrono>
#include <cstdint>
#include <exception>
#include <print>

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
constexpr WorldCoordinate cannon_starting_position = {
    .x = max_world_coordinate * 0.5f, // horizontally at the middle
    .y = max_world_coordinate * 0.95f // vertically 5% up from the bottom
};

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
 * @brief Determine whether the invading alien swarm has reached the bottom of
 *        the world/screen.
 * @param[in] swarm The alien swarm.
 * @return True if the alien swarm has reached the bottom, false otherwise.
 */
bool has_swarm_reached_bottom(const Swarm& swarm) noexcept;

/**
 * @brief Convert an alien species to character representation.
 * @param[in] species The type of alien/the alien species.
 * @return The single character representing the alien.
 */
char alien_species_to_character(const Alien::Species species) noexcept;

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
 * @param[in,out] cannon The cannon.
 * @param[in,out] cannon_bullet The bullet fired by the cannon.
 * @param[in] delta_time_seconds The time elapsed between the current frame
 *            and the last frame in seconds.
 */
void init_event_handling(
    ftxui::ScreenInteractive& app,
    ftxui::Component& component,
    Cannon& cannon,
    Bullet& cannon_bullet,
    const float& delta_time_seconds);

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

void move_bullet(
    Bullet& bullet,
    const Direction direction,
    const float delta_time_seconds
) noexcept {
    if (direction == Direction::Up) {
        bullet.move(Direction::Up, delta_time_seconds);
    } else if (direction == Direction::Down) {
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

bool has_swarm_reached_bottom(const Swarm& swarm) noexcept {
    WorldCoordinate bottomright_position = swarm.get_bottomright_position();
    return bottomright_position.y >= max_world_coordinate;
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

void render_swarm(ftxui::Canvas& canvas, const Swarm& swarm) {
    ftxui::Cell cell;
    cell.foreground_color = ftxui::Color::Red;
    const std::uint8_t num_rows = swarm.get_rows();
    const std::uint8_t num_columns = swarm.get_columns();
    for (std::uint8_t row = 0u; row < num_rows; row++) {
        for (std::uint8_t col = 0u; col < num_columns; col++) {
            WorldCoordinate alien_world = swarm.get_alien_position(row, col);
            ScreenCoordinate alien_screen =
                world_to_screen(alien_world, screen_width, screen_height);
            Alien::Species alien_species = swarm.get_alien_species(row, col);
            cell.character = alien_species_to_character(alien_species);
            canvas.DrawCell(
                alien_screen.x * canvas_width_scalar,
                alien_screen.y * canvas_height_scalar,
                cell);
        }
    }
}

void render_cannon(ftxui::Canvas& canvas, const Cannon& cannon) {
    ftxui::Cell cell;
    cell.foreground_color = ftxui::Color::Green;
    cell.character = 'P';
    WorldCoordinate cannon_world = cannon.get_position();
    ScreenCoordinate cannon_screen =
        world_to_screen(cannon_world, screen_width, screen_height);
    canvas.DrawCell(
        cannon_screen.x * canvas_width_scalar,
        cannon_screen.y * canvas_height_scalar,
        cell);
}

void render_bullet(ftxui::Canvas& canvas, const Bullet& bullet) {
    ftxui::Cell cell;
    cell.foreground_color = ftxui::Color::Blue;
    cell.character = '|';
    WorldCoordinate bullet_world = bullet.get_position();
    ScreenCoordinate bullet_screen =
        world_to_screen(bullet_world, screen_width, screen_height);
    canvas.DrawCell(
        bullet_screen.x * canvas_width_scalar,
        bullet_screen.y * canvas_height_scalar,
        cell);
}

ftxui::Element render_scene(
    const Swarm& swarm, const Cannon& cannon, const Bullet& cannon_bullet
) {
    ftxui::Canvas canvas(
        screen_width * canvas_width_scalar,
        screen_height * canvas_height_scalar);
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
    Cannon& cannon,
    Bullet& cannon_bullet,
    const float& delta_time_seconds
) {
    auto on_event = [
        &app, &cannon, &cannon_bullet, &delta_time_seconds
    ](ftxui::Event event) {
        // Handle characters
        if (event.is_character()) {
            const char character = static_cast<char>(
                std::toupper(event.character()[0]));
            switch (character) {
                case ' ': 
                    cannon_bullet.fire(cannon.get_position());
                    return true;
                case 'A':
                    cannon.move(Direction::Left, delta_time_seconds);
                    return true;
                case 'D':
                    cannon.move(Direction::Right, delta_time_seconds);
                    return true;
                case 'Q':
                    app.Exit();
                    return true;
            }
        }

        // Handle special events
        // See: https://arthursonzogni.com/FTXUI/doc/structftxui_1_1Event.html
        if (event == ftxui::Event::ArrowLeft) {
            cannon.move(Direction::Left, delta_time_seconds);
            return true;
        }
        if (event == ftxui::Event::ArrowRight) {
            cannon.move(Direction::Right, delta_time_seconds);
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
    Direction swarm_direction = Direction::Right;
    Cannon cannon(cannon_starting_position);
    Bullet cannon_bullet(Bullet::Category::Cannon);

    // Time setup
    using hirez_clock = std::chrono::high_resolution_clock;
    using time_point = std::chrono::time_point<hirez_clock>;
    float delta_time_seconds = 0.0f;
    float elapsed_time_seconds = 0.0f;

    // FTXUI setup
    auto render_func = [&swarm, &cannon, &cannon_bullet] {
        return render_scene(swarm, cannon, cannon_bullet);
    };
    ftxui::Component component = ftxui::Renderer(render_func);
    ftxui::ScreenInteractive app = ftxui::ScreenInteractive::FitComponent();
    init_event_handling(
        app, component, cannon, cannon_bullet, delta_time_seconds);

    // Game loop
    time_point last_frame = hirez_clock::now();
    bool is_game_over = false;
    ftxui::Loop loop(&app, component);
    while (!loop.HasQuitted() && !is_game_over) {
        // Handle input and render visuals
        loop.RunOnce();

        // Time calculation
        time_point current_frame = hirez_clock::now();
        delta_time_seconds =
            (std::chrono::duration<float>(current_frame - last_frame)).count();
        elapsed_time_seconds += delta_time_seconds;
        last_frame = current_frame;

        // Process data
        move_swarm(swarm, swarm_direction, delta_time_seconds);
        if (cannon_bullet.is_active()) {
            move_bullet(cannon_bullet, Direction::Up, delta_time_seconds);
        }
        update_swarm_direction(swarm, swarm_direction);
        if (!is_game_over && has_swarm_reached_bottom(swarm)) {
            is_game_over = true;
        }

        // Flush output buffer
        app.PostEvent(ftxui::Event::Custom);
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
        output_file, elapsed_time_seconds,
        player.get_score(), player.get_rounds_cleared(),
        player.get_aliens_eliminated());
}

} // anonymous namespace

