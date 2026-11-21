/**
 * @file bunker.cpp
 * @brief A destructible bunker/shield.
 * @author Justin Thoreson
 * @date Fall 2026
 */

#include "bunker.hpp"
#include "grid.hpp"
#include <cassert>

Bunker::Bunker(const Coordinate top_left) noexcept {
    assert(top_left.x >= 0u && top_left.x + width - 1 < grid_width);
    assert(top_left.y >= 0u && top_left.y + height - 1 < grid_height);
    Coordinate position = top_left;
    for (std::size_t i = 0u; i < total_segments; i++) {
        segments[i].position = position;
        segments[i].integrity = Segment::Integrity::Strong;
        position.x++;
        if (position.x == top_left.x + width) {
            position.x = top_left.x;
            position.y++;
        }
    }
}

bool Bunker::damage_segment(const Coordinate position) noexcept {
    for (Segment& segment : segments) {
        if (segment.position == position
            && segment.integrity != Segment::Integrity::Destroyed) {
            segment.integrity = static_cast<Segment::Integrity>(
                static_cast<std::uint8_t>(segment.integrity) - 1u);
            return true;
        }
    }
    return false;
}

bool Bunker::destroy_segment(const Coordinate position) noexcept {
    for (Segment& segment : segments) {
        if (segment.position == position
            && segment.integrity != Segment::Integrity::Destroyed) {
            segment.integrity = Segment::Integrity::Destroyed;
            return true;
        }
    }
    return false;
}

void Bunker::restore() noexcept {
    for (Segment& segment : segments) {
        segment.integrity = Segment::Integrity::Strong;
    }
}

std::size_t Bunker::get_size() const noexcept {
    return total_segments;
}

Bunker::Segment::Integrity Bunker::get_segment_integrity(const std::size_t index) const noexcept {
    assert(index < total_segments);
    return segments[index].integrity;
}

Coordinate Bunker::get_segment_position(const std::size_t index) const noexcept {
    assert(index < total_segments);
    return segments[index].position;
}

std::uint8_t Bunker::get_width() const noexcept {
    return width;
}

std::uint8_t Bunker::get_height() const noexcept {
    return height;
}
