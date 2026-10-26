/**
 * @file bullet.hpp
 * @brief A projectile that an entity may fire.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include "coordinate.hpp"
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
     * @brief The base movement speed of the cannon in world units per second.
     */
    static constexpr float movement_speed = max_world_coordinate * 0.5f;

    /**
     * @brief The bullet category.
     */
    Category category;

    /**
     * @brief The position of the bullet.
     */
    WorldCoordinate position;

    /**
     * @brief Whether the bullet is actively in flight or not.
     */
    bool is_in_flight = false;

    /**
     * @brief Set the position of the bullet.
     * @param[in] new_position The new position of the bullet.
     */
    void set_position(const WorldCoordinate new_position) noexcept;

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
    void fire(const WorldCoordinate starting_position) noexcept;

    /**
     * @brief Move the bullet in the direction of fire.
     * @param[in] direction The direction in which to move the bullet.
     * @param[in] delta_time_seconds The seconds that it takes to move.
     */
    void move(const Direction direction, float delta_time_seconds) noexcept;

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
     * @return The coordinate of the bullet in world space.
     */
    WorldCoordinate get_position() const noexcept;
};

