#ifndef EVENTS_HPP
#define EVENTS_HPP

#include <iostream>
#include <vector>
#include <cassert>
#include "../Geometry/geometry.hpp"
struct Event {
    int x;        // X-coordinate of the event
    int y1, y2;   // Y-interval [y1, y2) affected
    int delta;    // +1 for left edge, -1 for right edge
    
    Event(int x, int y1, int y2, int delta)
        : x(x), y1(y1), y2(y2), delta(delta) {}
    
    
    bool operator<(const Event& other) const {
        if (x != other.x) {
            return x < other.x;  // Primary: sort by x-coordinate
        }
        // Tie-breaking: process removals (-1) before additions (+1)
        return delta < other.delta;
    }
    
    void print() const {
        std::cout << "Event[x=" << x << ", y=[" << y1 << "," << y2 
                  << "), delta=" << (delta > 0 ? "+1" : "-1") << "]";
    }
};

std::vector<Event> generateEvents(const std::vector<Rectangle>& rectangles) {
    std::vector<Event> events;
    
    for (const auto& rect : rectangles) {
        // Left edge: sweep line enters rectangle
        events.push_back(Event(rect.x1, rect.y1, rect.y2, +1));
        
        // Right edge: sweep line exits rectangle  
        events.push_back(Event(rect.x2, rect.y1, rect.y2, -1));
    }
    
    return events;
}


















#endif