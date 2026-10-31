/**
 * @file bullet.hpp
 * @brief A projectile that an entity may fire.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include "grid.hpp"

/**
 * @brief A projectile that an entity may fire.
 */
class Bullet {
private:

    /**
     * @brief Set the position of the bullet.
     * @param[in] new_position The new position of the bullet.
     */
    void set_position(const Coordinate new_position) noexcept;

protected:

    /**
     * @brief The position of the bullet.
     */
    Coordinate position;

    /**
     * @brief Whether the bullet is actively in flight or not.
     */
    bool is_in_flight = false;

    /**
     * @brief Set the active status of the bullet.
     * @param[in] is_bullet_active The new status of the bullet.
     */
    void set_active_status(const bool is_active) noexcept;

public:

    /**
     * @brief Construct a Bullet object.
     */
    Bullet() noexcept = default;

    /**
     * @brief Destroy a Bullet object.
     */
    virtual ~Bullet() noexcept = default;

    /**
     * @brief Fire the bullet.
     * @param[in] starting_position The initial position of the bullet.
     */
    void fire(const Coordinate starting_position) noexcept;

    /**
     * @brief Move the bullet in the direction of fire.
     */
    virtual void move() noexcept = 0;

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
     * @brief Retrieve the current position of the bullet.
     * @return The coordinate of the bullet within the game grid.
     */
    Coordinate get_position() const noexcept;
};

/**
 * @brief A projectile that a cannon fires.
 */
class CannonBullet : public Bullet {
public:

    /**
     * @brief Construct a CannonBullet object.
     */
    CannonBullet() noexcept = default;

    /**
     * @brief Destroy a CannonBullet object.
     */
    ~CannonBullet() noexcept = default;

    /**
     * @brief Move the bullet upward.
     */
    void move() noexcept override;
};

/**
 * @brief A projectile that an alien fires.
 */
class AlienBullet : public Bullet {
public:

    /**
     * @brief Construct an AlienBullet object.
     */
    AlienBullet() noexcept = default;

    /**
     * @brief Destroy a AlienBullet object.
     */
    ~AlienBullet() noexcept = default;

    /**
     * @brief Move the bullet downward.
     */
    void move() noexcept override;
};

