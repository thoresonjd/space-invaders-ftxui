/**
 * @file bunker.hpp
 * @brief A destructible bunker/shield.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#pragma once

#include <grid.hpp>
#include <array>
#include <cstddef>
#include <cstdint>

/**
 * @brief A segmented bunker that remains fixed in place and can be destroyed.
 */
class Bunker {
public:

    /**
     * @brief A bunker segment.
     */
    struct Segment {

        /**
         * @brief The integrity (damage taken) of a bunker segment.
         */
        enum class Integrity : std::uint8_t {
            Destroyed,
            Weak,
            Fair,
            Strong,
        };

        /**
         * @brief The position of a segment.
         */
        Coordinate position{};

        /**
         * @brief The segment integrity (damage taken).
          */
        Integrity integrity = Integrity::Strong;
    };

private:

    /**
     * @brief The width of a bunker.
     */
    static constexpr std::uint8_t width = 5u;

    /**
     * @brief The height of a bunker.
     */
    static constexpr std::uint8_t height = 3u;

    /**
     * @brief The total number of segments a bunker has.
     */
    static constexpr std::size_t total_segments = width * height;

    /**
     * @brief The container of bunker segments.
     */
    using Segments = std::array<Segment, total_segments>;

    /**
     * @brief The bunker's segments.
     */
    Segments segments;

public:

    /**
     * @brief Construct a Bunker object.
     */
    Bunker() = default;

    /**
     * @brief Construct a Bunker object.
     * @param[in] top_left The position of the top-left corner of the bunker.
     */
    explicit Bunker(const Coordinate top_left) noexcept;

    /**
     * @brief Damage one of the bunker's segments.
     * @param[in] position The position of the bunker segment.
     * @return True if a segment at the position was damaged, false otherwise.
     */
    bool damage_segment(const Coordinate position) noexcept;

    /**
     * @brief Destroy one of the bunker's segments.
     * @param[in] position The position of the bunker segment.
     * @return True if a segment at the position was destroyed, false otherwise.
     */
    bool destroy_segment(const Coordinate position) noexcept;

    /**
     * @brief Fully restore the bunker.
     */
    void restore() noexcept;

    /**
     * @brief Retrieve the total number of segments comprising the bunker.
     * @return The number of bunker segments.
     */
    std::size_t get_size() const noexcept;

    /**
     * @brief Retrieve the integrity (damage taken) of a bunker segment.
     * @param[in] index The index of the segment comprising the bunker.
     * @return The segment's integrity.
     */
    Segment::Integrity get_segment_integrity(
        const std::size_t index) const noexcept;

    /**
     * @brief Retrieve the position of a bunker segment.
     * @param[in] index The index of the segment comprising the bunker.
     * @return The position of the segment.
     */
    Coordinate get_segment_position(const std::size_t index) const noexcept;

    /**
     * @brief Retrieve the bunker's width.
     * @return The width of the bunker.
     */
    std::uint8_t get_width() const noexcept;

    /**
     * @brief Retrieve the bunker's height.
     * @return The height of the bunker.
     */
    std::uint8_t get_height() const noexcept;
};
