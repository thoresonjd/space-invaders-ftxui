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
#include "game.hpp"
#include "grid.hpp"
#include "player.hpp"
#include "result.hpp"
#include "saucer.hpp"
#include "swarm.hpp"
#include <ftxui/ftxui.hpp>
#include <cassert>
#include <cctype>
#include <chrono>
#include <cstdint>
#include <exception>
#include <filesystem>
#include <format>
#include <print>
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
 * @brief Convert an alien species to a color representation.
 * @param[in] species The type of alien; the alien species.
 * @return The color representing the alien.
 */
ftxui::Color alien_species_to_color(const Alien::Species species) noexcept;

/**
 * @brief Convert bunker integrity to a character representation.
 * @param[in] integrity The bunker integrity/severity of damage taken.
 * @return The character representing the bunker segment.
 */
std::string bunker_integrity_to_character(
    const Bunker::Segment::Integrity integrity) noexcept;

/**
 * @brief Convert the game status to a string representation.
 * @param[in] status The game status.
 * @return The string representing the game status.
 */
std::string game_status_to_string(const Game::Status status) noexcept;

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
void render_bunkers(ftxui::Canvas& canvas, const Game::Bunkers& bunkers);

/**
 * @brief Render the game scene.
 * @param[in] game The game state.
 * @return An FTXUI element representing the scene.
 */
ftxui::Element render_scene(const Game& game);

/**
 * @brief Initializes FTXUI event/input handling.
 * @param[in,out] app An FTXUI application.
 * @param[in,out] component An FTXUI component.
 * @param[in,out] game The game state.
 */
void init_event_handling(
    ftxui::ScreenInteractive& app, ftxui::Component& component, Game& game);

/**
 * @brief Run the Space Invaders game and catch any exceptions thrown.
 */
void try_space_invaders();

/**
 * @brief Run the Space Invaders game.
 * @param[in,out] game The game state.
 */
void space_invaders(Game& game);

} // anonymous namespace

int main() {
    try_space_invaders();
    return 0;
}

namespace {

ftxui::Color alien_species_to_color(const Alien::Species species) noexcept {
    assert(species != Alien::Species::None);
    switch (species) {
        case Alien::Species::Squid:   return ftxui::Color::CyanLight;
        case Alien::Species::Crab:    return ftxui::Color::BlueLight;
        case Alien::Species::Octopus: return ftxui::Color::MediumPurple;
        case Alien::Species::None:    return ftxui::Color::White;
    }
    return ftxui::Color::White;
}

std::string bunker_integrity_to_character(
    const Bunker::Segment::Integrity integrity
) noexcept {
    switch (integrity) {
        case Bunker::Segment::Integrity::Strong:    return "█"; // U+2588
        case Bunker::Segment::Integrity::Fair:      return "▒"; // U+2592
        case Bunker::Segment::Integrity::Weak:      return "░"; // U+2591
        case Bunker::Segment::Integrity::Destroyed: return "";
    }
    return "";

}

std::string game_status_to_string(const Game::Status status) noexcept {
    switch (status) {
        case Game::Status::Playing:
            return "The game is in progress.";
        case Game::Status::OutOfLives:
            return "The player has no lives remaining.";
        case Game::Status::SwarmReachedBottom:
            return "The swarm has reached the bottom of the world.";
    }
    return "";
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
    cell.foreground_color = ftxui::Color::Green;
    const std::size_t num_segments = bunker.get_size();
    for (std::size_t i = 0u; i < num_segments; i++) {
        const Coordinate segment_pos = bunker.get_segment_position(i);
        const Bunker::Segment::Integrity segment_integrity =
            bunker.get_segment_integrity(i);
        if (segment_integrity != Bunker::Segment::Integrity::Destroyed) {
            cell.character = bunker_integrity_to_character(segment_integrity);
            canvas.DrawCell(
                segment_pos.x * canvas_width_scalar,
                segment_pos.y * canvas_height_scalar,
                cell);
        }
    }
}

void render_bunkers(ftxui::Canvas& canvas, const Game::Bunkers& bunkers) {
    for (const Bunker& bunker : bunkers) {
        render_bunker(canvas, bunker);
    }
}

ftxui::Element render_scene(const Game& game) {
    const Player& player = game.get_player();
    const Cannon& cannon = game.get_cannon();
    const Saucer& saucer = game.get_saucer();
    const Swarm& swarm = game.get_swarm();
    const Game::Bunkers& bunkers = game.get_bunkers();
    const CannonBullet& cannon_bullet = game.get_cannon_bullet();
    const AlienBullet& alien_bullet = game.get_alien_bullet();
    ftxui::Canvas canvas(
        grid_width * canvas_width_scalar,
        grid_height * canvas_height_scalar);
    render_swarm(canvas, swarm);
    if (saucer.is_active()) {
        render_saucer(canvas, saucer);
    }
    render_bunkers(canvas, bunkers);
    if (player.get_remaining_lives()) {
        render_cannon(canvas, cannon);
    }
    if (cannon_bullet.is_active()) {
        render_bullet(canvas, cannon_bullet);
    }
    if (alien_bullet.is_active()) {
        render_bullet(canvas, alien_bullet);
    }
    ftxui::Element grid = ftxui::canvas(std::move(canvas));
    Game::Status game_status = game.get_status();
    if (game_status != Game::Status::Playing) {
        ftxui::Element game_over = ftxui::vbox({
            ftxui::text("GAME OVER") | ftxui::bold | ftxui::center,
            ftxui::text(game_status_to_string(game_status)) | ftxui::center
        }) | ftxui::border
            | ftxui::color(ftxui::Color::Red)
            | ftxui::clear_under
            | ftxui::center;
        grid = ftxui::dbox({
            std::move(grid),
            std::move(game_over)
        });
    }
    const std::uint32_t score = player.get_score();
    const std::uint32_t max_score = player.get_max_score();
    return ftxui::vbox({
        ftxui::text(game_title) | ftxui::bold | ftxui::center,
        ftxui::hbox({
            ftxui::text("Score: ") | ftxui::bold,
            ftxui::text(std::format("{} ", score)),
            score == max_score ? ftxui::text("(MAX)  ") : ftxui::text("  "),
            ftxui::text("Lives: ") | ftxui::bold,
            ftxui::text(std::format("{}", player.get_remaining_lives())),
            ftxui::text("  "),
            ftxui::text("Rounds Cleared: ") | ftxui::bold,
            ftxui::text(std::format("{}", player.get_rounds_cleared()))
        }) | ftxui::center,
        std::move(grid) | ftxui::border | ftxui::center,
        ftxui::hbox({
            ftxui::text(" A/← ") | ftxui::bold | ftxui::inverted,
            ftxui::text(" Move Left  "),
            ftxui::text(" D/→ ") | ftxui::bold | ftxui::inverted,
            ftxui::text(" Move Right  "),
            ftxui::text(" SPACE ") | ftxui::bold | ftxui::inverted,
            ftxui::text(" Shoot  "),
            ftxui::text(" Q ") | ftxui::bold | ftxui::inverted,
            ftxui::text(" Quit"),
        }) | ftxui::center
    });
}

void init_event_handling(
    ftxui::ScreenInteractive& app, ftxui::Component& component, Game& game
) {
    auto on_event = [&app, &game] (ftxui::Event event) {
        if (event.is_character()) {
            const unsigned char character = static_cast<unsigned char>(
                std::toupper(static_cast<unsigned char>(event.character()[0])));
            switch (character) {
                case ' ':
                    game.fire_cannon_bullet();
                    return true;
                case 'A':
                    game.set_cannon_direction(Direction::Left);
                    return true;
                case 'D':
                    game.set_cannon_direction(Direction::Right);
                    return true;
                case 'Q':
                    app.Exit();
                    return true;
            }
        }

        if (event == ftxui::Event::ArrowLeft) {
            game.set_cannon_direction(Direction::Left);
            return true;
        }
        if (event == ftxui::Event::ArrowRight) {
            game.set_cannon_direction(Direction::Right);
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
        SpaceInvadersConfigResult config_result = parse_config(config_file);
        if (config_result.warning) {
            std::println("WARNING: Failed to parse configuration file");
            std::println("Falling back to defaults");
            std::println("{}\n", config_result.warning.value());
        }
        Game game(config_result.config);

        // Play Space Invaders
        space_invaders(game);

        // Output results to file
        const std::filesystem::path output_file("results.txt");
        const Player& player = game.get_player();
        write_results_to_file(
            output_file, game.get_elapsed_seconds(),
            player.get_score(), player.get_enemies_eliminated(),
            player.get_rounds_cleared());

    } catch (const std::exception& e) {
        std::println("Exception thrown: {}", e.what());
    }
}

void space_invaders(Game& game) {
    // Time setup
    using hirez_clock = std::chrono::high_resolution_clock;
    using time_point = std::chrono::time_point<hirez_clock>;
    using duration = std::chrono::duration<double, std::milli>;
    double delta_time_ms = 0.0;

    // FTXUI setup
    auto render_func = [&game] {
        return render_scene(game);
    };
    ftxui::Component component = ftxui::Renderer(render_func);
    ftxui::ScreenInteractive app = ftxui::ScreenInteractive::FitComponent();
    init_event_handling(app, component, game);

    // Game loop
    time_point last_frame = hirez_clock::now();
    ftxui::Loop loop(&app, component);
    while (!loop.HasQuitted() && game.get_status() == Game::Status::Playing) {
        // Time calculation
        time_point current_frame = hirez_clock::now();
        delta_time_ms = (duration(current_frame - last_frame)).count();
        last_frame = current_frame;

        // Handle input and render visuals
        loop.RunOnce();

        // Update game state
        game.update(delta_time_ms);

        // Post an event to trigger a redraw for each frame
        app.PostEvent(ftxui::Event::Custom);

        // Sleep to target desired frames per second
        std::this_thread::sleep_until(last_frame + cpu_yield_time_per_frame);
    }

    // Render one final frame
    loop.RunOnce();
}

} // anonymous namespace

