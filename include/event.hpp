/**
 * MODULE 1: EVENT SYSTEM
 * 
 * Purpose: Define Event structure for sweep line algorithm
 * Following: Technion Tutorial Page 33 "Events: begin and end of a rectangle"
 * 
 * Key Concepts:
 * - Events mark x-coordinates where sweep line needs to process
 * - Left edge (begin): delta = +1 (add rectangle to active set)
 * - Right edge (end): delta = -1 (remove rectangle from active set)
 * - Events must be sorted left-to-right
 */

#ifndef EVENT_HPP
#define EVENT_HPP

#include <iostream>
#include <vector>
#include <algorithm>
#include "geometry.hpp"

/**
 * Event Structure
 * 
 * Represents a vertical edge of a rectangle
 * 
 * Visual:
 *        x
 *        ↓
 *     y2 ├─ ← Top of interval
 *        │
 *        │  Event affects this y-interval
 *        │
 *     y1 ├─ ← Bottom of interval
 * 
 * Fields:
 * - x: X-coordinate where event occurs
 * - y1, y2: Y-interval [y1, y2) affected by this event
 * - delta: +1 for left edge (entering), -1 for right edge (leaving)
 */
struct Event {
    int x;        // X-coordinate of the vertical edge
    int y1, y2;   // Y-interval [y1, y2) affected
    int delta;    // +1 (left edge) or -1 (right edge)
    
    // Default constructor
    Event() : x(0), y1(0), y2(0), delta(0) {}
    
    // Parameterized constructor
    Event(int x, int y1, int y2, int delta) 
        : x(x), y1(y1), y2(y2), delta(delta) {}
    
    /**
     * Comparison operator for sorting events
     * 
     * Sorting Rules (in order of priority):
     * 1. Primary: Sort by x-coordinate (left to right)
     * 2. Tie-breaking: If same x, removals (-1) before additions (+1)
     * 
     * Why tie-breaking matters?
     * When two rectangles share a vertical edge:
     *   [Rect1][Rect2]
     *           ↑ same x
     * 
     * We must:
     * 1. Remove Rect1 first (delta = -1)
     * 2. Add Rect2 second (delta = +1)
     * 
     * This prevents double-counting the shared edge
     * 
     * Example:
     * Events at x=5:
     *   Event(5, 0, 10, -1) < Event(5, 0, 10, +1)  → true
     *   Removal happens before addition
     */
    bool operator<(const Event& other) const {
        if (x != other.x) {
            return x < other.x;  // Primary: sort by x-coordinate
        }
        // Tie-breaking: -1 < +1, so removals come first
        return delta < other.delta;
    }
    
    /**
     * Equality operator
     */
    bool operator==(const Event& other) const {
        return x == other.x && y1 == other.y1 && 
               y2 == other.y2 && delta == other.delta;
    }
    
    /**
     * Print event for debugging
     */
    void print() const {
        std::cout << "Event[x=" << x 
                  << ", y=[" << y1 << "," << y2 << ")"
                  << ", delta=" << (delta > 0 ? "+1" : "-1") 
                  << "]";
    }
    
    /**
     * Check if event is valid
     */
    bool isValid() const {
        return y1 < y2 && (delta == +1 || delta == -1);
    }
};

/**
 * Generate events from a list of rectangles
 * 
 * For each rectangle:
 * - Left edge (x1) → Event with delta = +1 (entering)
 * - Right edge (x2) → Event with delta = -1 (leaving)
 * 
 * Example:
 *   Rectangle(0, 0, 10, 10)
 *   
 *   Generates:
 *   1. Event(0, 0, 10, +1)   ← Left edge at x=0
 *   2. Event(10, 0, 10, -1)  ← Right edge at x=10
 * 
 * Visual:
 *     x=0                    x=10
 *      ↓                      ↓
 *   10 ├────────────────────┤
 *      │    Rectangle       │
 *      │                    │
 *    0 ├────────────────────┤
 *    Event(+1)            Event(-1)
 * 
 * @param rectangles: Vector of rectangles
 * @return: Vector of events (unsorted)
 * 
 * Time Complexity: O(n) where n = number of rectangles
 * Space Complexity: O(n) for 2n events
 */
std::vector<Event> generateEvents(const std::vector<Rectangle>& rectangles) {
    std::vector<Event> events;
    events.reserve(2 * rectangles.size());  // Optimization: pre-allocate
    
    for (const auto& rect : rectangles) {
        // Left edge: sweep line enters rectangle
        events.emplace_back(rect.x1, rect.y1, rect.y2, +1);
        
        // Right edge: sweep line exits rectangle
        events.emplace_back(rect.x2, rect.y1, rect.y2, -1);
    }
    
    return events;
}

/**
 * Sort events in place
 * 
 * Uses the Event::operator< for comparison
 * 
 * Time Complexity: O(n log n) where n = number of events
 */
void sortEvents(std::vector<Event>& events) {
    std::sort(events.begin(), events.end());
}

/**
 * Generate and sort events (convenience function)
 * 
 * Combines generateEvents() and sortEvents()
 * 
 * @param rectangles: Vector of rectangles
 * @return: Sorted vector of events
 */
std::vector<Event> generateAndSortEvents(const std::vector<Rectangle>& rectangles) {
    auto events = generateEvents(rectangles);
    sortEvents(events);
    return events;
}

/**
 * Print all events (for debugging)
 */
void printEvents(const std::vector<Event>& events) {
    std::cout << "Events (" << events.size() << " total):" << std::endl;
    for (size_t i = 0; i < events.size(); ++i) {
        std::cout << "  " << i << ": ";
        events[i].print();
        std::cout << std::endl;
    }
}

#endif // EVENT_HPP