/**
 * @file swarm.hpp
 * @brief A swarm of alien invaders.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include <alien.hpp>
#include <grid.hpp>
#include <direction.hpp>
#include <cstdint>
#include <vector>

/**
 * @brief A collective swarm of invading aliens.
 */
class Swarm {
private:

    /**
     * @brief The minimum number of rows in the alien swarm.
     */
    static constexpr std::uint8_t min_swarm_rows = 3u;

    /**
     * @brief The maximum number of rows in the alien swarm.
     */
    static constexpr std::uint8_t max_swarm_rows =
        static_cast<std::uint8_t>(grid_height / 3u);

    /**
     * @brief The minimum number of columns in the alien swarm.
     */
    static constexpr std::uint8_t min_swarm_cols = 1u;

    /**
     * @brief The maximum number of columns in the alien swarm.
     */
    static constexpr std::uint8_t max_swarm_cols =
        static_cast<std::uint8_t>(grid_width / 3u);

    /**
     * @brief The offset/margin of the swarm within the grid.
     */
    static constexpr std::uint8_t swarm_grid_offset = 1u;

    /**
     * @brief The underlying collection of aliens within the swarm.
     */
    std::vector<Alien> aliens;

    /**
     * @brief The number of rows comprising the swarm.
     */
    std::uint8_t num_rows;

    /**
     * @brief The number of columns comprising the swarm.
     */
    std::uint8_t num_cols;

    /**
     * @brief The swarm's current direction of travel.
     */
    Direction direction = Direction::Right;

    /**
     * @brief Populate the swarm with alien invaders.
     *
     * Each alien in the swarm occupies a cell in a grid of rows and columns.
     *
     * A swarm is comprised of sections, and the number of sections is equal to
     * the number of alien types in the swarm. Each section contains one or more
     * rows and is comprised of a single alien species. Aliens within the swarm
     * are separated by an empty cell.
     *
     * @param[in] num_swarm_rows The number of rows comprising the swarm.
     * @param[in] num_swarm_cols The number of columns comprising the swarm.
     */
    void populate(
        const std::uint8_t num_swarm_rows,
        const std::uint8_t num_swarm_cols) noexcept;

    /**
     * @brief Collectively move the aliens within the swarm.
     */
    void move_aliens() noexcept;

    /**
     * @brief Retrieve the position of the swarm's lowest alien.
     * @return The grid space coordinate of the bottom alien.
     */
    Coordinate get_bottom() const noexcept;

    /**
     * @brief Retrieve the position of the swarm's left-most alien.
     * @return The grid space coordinate of the left-most alien.
     */
    Coordinate get_left() const noexcept;

    /**
     * @brief Retrieve the position of the swarm's right-most alien.
     * @return The grid space coordinate of the right-most alien.
     */
    Coordinate get_right() const noexcept;

public:

    /**
     * @brief Construct a Swarm object.
     * @param[in] num_swarm_rows The number of rows comprising the swarm.
     * @param[in] num_swarm_cols The number of columns comprising the swarm.
     */
    Swarm(
        const std::uint8_t num_swarm_rows,
        const std::uint8_t num_swarm_cols) noexcept;

    /**
     * @brief March the alien swarm left, right, or down.
     */
    void advance() noexcept;

    /**
     * @brief Determine whether swarm has reached the bottom of the grid/screen.
     * @return True if the alien swarm has reached the bottom, false otherwise.
     */
    bool has_reached_bottom() const noexcept;

    /**
     * @brief Eliminate an alien within the swarm.
     * @param[in] position The position of the alien to eliminate.
     * @return The species of the alien that was removed.
     */
    Alien::Species kill_alien(const Coordinate& position) noexcept;

    /**
     * @brief Repopulate the alien swarm.
     */
    void repopulate() noexcept;

    /**
     * @brief Retrieve, at random, the position of an alien within the swarm
     *        who is the lowest alien within its respective column.
     * @return The coordinate of an unobstructed alien or, if there are no
     *         aliens within the swarm, the grid width and height.
     */
    Coordinate get_random_unobstructed_alien_position() const noexcept;

    /**
     * @brief Retrieve the number of aliens within the swarm.
     * @return The size of the swarm.
     */
    std::size_t get_size() const noexcept;

    /**
     * @brief Retrieve the species of an alien within the swarm.
     * @param[in] index The index of the alien within the swarm.
     * @return The alien's species.
     */
    Alien::Species get_alien_species(const std::size_t index) const noexcept;

    /**
     * @brief Retrieve the position of an alien within the swarm.
     * @param[in] index The index of the alien within the swarm.
     * @return The alien's position.
     */
    Coordinate get_alien_position(const std::size_t index) const noexcept;
};

