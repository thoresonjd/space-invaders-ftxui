/**
 * @file bullet.hpp
 * @brief A projectile that an entity may fire.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include "grid.hpp"
#include "direction.hpp"

/**
 * @brief A projectile that an entity may fire.
 */
class Bullet {
public:

    /**
     * @brief The category/type of bullet.
     */
    enum class Category {
        Cannon,
        Alien
    };

private:

    /**
     * @brief The bullet category.
     */
    Category category;

    /**
     * @brief The position of the bullet.
     */
    Coordinate position;

    /**
     * @brief Whether the bullet is actively in flight or not.
     */
    bool is_in_flight = false;

    /**
     * @brief Set the position of the bullet.
     * @param[in] new_position The new position of the bullet.
     */
    void set_position(const Coordinate new_position) noexcept;

    /**
     * @brief Set the active status of the bullet.
     * @param[in] is_bullet_active The new status of the bullet.
     */
    void set_active_status(const bool is_active) noexcept;

public:

    /**
     * @brief Construct a bullet object.
     * @param[in] bullet_category The category/type of bullet fired.
     */
    explicit Bullet(const Category bullet_category) noexcept;

    /**
     * @brief Fire the bullet.
     * @param[in] starting_position The initial position of the bullet.
     */
    void fire(const Coordinate starting_position) noexcept;

    /**
     * @brief Move the bullet in the direction of fire.
     * @param[in] direction The direction in which to move the bullet.
     */
    void move(const Direction direction) noexcept;

    /**
     * @brief If the bullet is actively in flight, deactivate it.
     */
    void deactivate() noexcept;

    /**
     * @brief Determine whether the bullet is actively in flight.
     * @return True if the bullet is active, false otherwise.
     */
    bool is_active() const noexcept;

    /**
     * @brief Retrieve the bullet category.
     * @return The category of the bullet.
     */
    Category get_category() const noexcept;

    /**
     * @brief Retrieve the current position of the bullet.
     * @return The coordinate of the bullet within the game grid.
     */
    Coordinate get_position() const noexcept;
};

