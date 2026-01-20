/**
 * MODULE 0: GEOMETRY FOUNDATIONS
 * 
 * Purpose: Define Rectangle structure - the foundation of our algorithm
 * Following: Technion Tutorial Page 32 "Area of union of Rectangles"
 * 
 * Key Concepts:
 * - Rectangle represented by bottom-left (x1,y1) and top-right (x2,y2)
 * - Validation ensures non-degenerate rectangles
 * - Safe area calculation (prevents integer overflow)
 */

#ifndef GEOMETRY_HPP
#define GEOMETRY_HPP

#include <iostream>
#include <stdexcept>

/**
 * Rectangle Structure
 * 
 * Coordinate System:
 *   (x2,y2) ────┐
 *      │        │
 *      │  Rect  │
 *      │        │
 *   (x1,y1) ────┘
 * 
 * Invariants:
 * - x1 < x2 (width > 0)
 * - y1 < y2 (height > 0)
 */
struct Rectangle {
    int x1, y1;  // Bottom-left corner
    int x2, y2;  // Top-right corner
    
    // Default constructor
    Rectangle() : x1(0), y1(0), x2(0), y2(0) {}
    
    // Parameterized constructor
    Rectangle(int x1, int y1, int x2, int y2) 
        : x1(x1), y1(y1), x2(x2), y2(y2) {
        // Automatically validate on construction
        if (!isValid()) {
            throw std::invalid_argument("Invalid rectangle: coordinates must satisfy x1 < x2 and y1 < y2");
        }
    }
    
    /**
     * Check if rectangle is valid
     * 
     * Valid means:
     * - x1 < x2 (NOT x1 <= x2, we exclude lines)
     * - y1 < y2 (NOT y1 <= y2, we exclude points)
     * 
     * Why strict inequality?
     * - Degenerate rectangles (lines, points) have zero area
     * - They complicate the algorithm without adding value
     * - Better to reject them upfront
     */
    bool isValid() const {
        return x1 < x2 && y1 < y2;
    }
    
    /**
     * Calculate rectangle area
     * 
     * Why use long long?
     * - Input coordinates can be up to 10^9
     * - Area = width × height could be up to 10^18
     * - int max is ~2×10^9, would overflow!
     * - long long max is ~9×10^18, safe
     * 
     * Example overflow:
     * - Rectangle(0, 0, 1000000000, 1000000000)
     * - Area = 10^9 × 10^9 = 10^18
     * - This MUST be long long
     */
    long long area() const {
        // Cast to long long BEFORE multiplication
        return static_cast<long long>(x2 - x1) * (y2 - y1);
    }
    
    /**
     * Get width of rectangle
     */
    int width() const {
        return x2 - x1;
    }
    
    /**
     * Get height of rectangle
     */
    int height() const {
        return y2 - y1;
    }
    
    /**
     * Check if this rectangle overlaps with another
     * 
     * Two rectangles overlap if they share interior points
     * (NOT just edges or corners)
     * 
     * Non-overlapping cases (any of these):
     * 1. This is completely to the left:  x2 <= other.x1
     * 2. This is completely to the right: x1 >= other.x2
     * 3. This is completely below:        y2 <= other.y1
     * 4. This is completely above:        y1 >= other.y2
     * 
     * Overlap = NOT non-overlapping
     */
    bool overlaps(const Rectangle& other) const {
        // Check if rectangles DON'T overlap, then negate
        return !(x2 <= other.x1 ||  // This is left of other
                 other.x2 <= x1 ||  // Other is left of this
                 y2 <= other.y1 ||  // This is below other
                 other.y2 <= y1);   // Other is below this
    }
    
    /**
     * Print rectangle for debugging
     */
    void print() const {
        std::cout << "Rectangle[(" << x1 << "," << y1 << "),(" 
                  << x2 << "," << y2 << ")] area=" << area();
    }
    
    /*
     * Equality operator
     */
    bool operator==(const Rectangle& other) const {
        return x1 == other.x1 && y1 == other.y1 && 
               x2 == other.x2 && y2 == other.y2;
    }
};

#endif // GEOMETRY_HPP