/**
 * MODULE 4: SWEEP LINE ALGORITHM - FINAL INTEGRATION
 * 
 * Purpose: Compute area of union of rectangles
 * Following: Technion Tutorial Page 32-34 "Area of union of Rectangles"
 * 
 * Algorithm:
 * 1. Generate events from rectangles (Module 1)
 * 2. Compress y-coordinates (Module 2)
 * 3. Sweep left to right, maintaining coverage (Module 3)
 * 4. Sum area contributions: width × height
 * 
 * Time Complexity: O(n log n)
 * Space Complexity: O(n)
 * 
 * Where n = number of rectangles
 */

#ifndef SWEEP_ALGORITHM_HPP
#define SWEEP_ALGORITHM_HPP

#include <vector>
#include "geometry.hpp"
#include "event.hpp"
#include "compressor.hpp"
#include "segment_tree.hpp"

/**
 * Compute area of union of rectangles
 * 
 * This is the main algorithm - everything comes together here!
 * 
 * @param rectangles: Vector of rectangles
 * @return: Total area covered by union
 * 
 * Example:
 *   Rectangle r1(0, 0, 10, 10);  // Area = 100
 *   Rectangle r2(5, 5, 15, 15);  // Area = 100
 *   
 *   computeUnionArea({r1, r2}) → 175
 *   
 *   Because: Union area = 100 + 100 - 25 (overlap) = 175
 * 
 * Algorithm Steps:
 * 
 * Step 1: Generate and sort events
 *   - Each rectangle → 2 events (left edge, right edge)
 *   - Sort by x-coordinate
 * 
 * Step 2: Compress y-coordinates
 *   - Extract all y-values
 *   - Map to compact range [0, n)
 * 
 * Step 3: Sweep left to right
 *   - For each event:
 *     a. Calculate area since last event: width × current_height
 *     b. Update coverage based on event delta
 *     c. Query new height from segment tree
 * 
 * Visual:
 *   
 *   Events at x: 0     5     10    15
 *                ↓     ↓     ↓     ↓
 *   Height:     10    15    10     0
 *              
 *   Areas:
 *     [0,5):   5 × 10 = 50
 *     [5,10):  5 × 15 = 75
 *     [10,15): 5 × 10 = 50
 *   
 *   Total: 50 + 75 + 50 = 175 ✓
 */
long long computeUnionArea(const std::vector<Rectangle>& rectangles) {
    // Handle empty input
    if (rectangles.empty()) {
        return 0;
    }
    
    // STEP 1: Generate and sort events
    auto events = generateAndSortEvents(rectangles);
    
    if (events.empty()) {
        return 0;
    }
    
    // STEP 2: Compress y-coordinates
    auto comp = buildCompressorFromEvents(events);
    
    // STEP 3: Build segment tree
    SegmentTree tree(&comp);
    
    // STEP 4: Sweep left to right
    long long total_area = 0;
    int prev_x = events[0].x;  // Start at first event
    
    for (const auto& event : events) {
        // Calculate area contribution since last event
        int width = event.x - prev_x;
        int height = tree.query();  // Current covered y-length
        
        long long area_contribution = static_cast<long long>(width) * height;
        total_area += area_contribution;
        
        // Update segment tree with this event
        int y1_compressed = comp.getIndex(event.y1);
        int y2_compressed = comp.getIndex(event.y2);
        tree.update(y1_compressed, y2_compressed, event.delta);
        
        // Move to next event
        prev_x = event.x;
    }
    
    return total_area;
}

/**
 * Compute area of single rectangle
 * 
 * Helper function for simple case
 */
inline long long rectangleArea(const Rectangle& rect) {
    return rect.area();
}

/**
 * Check if algorithm result is correct (for testing)
 * 
 * Verifies that union area ≤ sum of individual areas
 * and union area ≥ max individual area
 */
inline bool isValidUnionArea(const std::vector<Rectangle>& rectangles, long long union_area) {
    if (rectangles.empty()) {
        return union_area == 0;
    }
    
    // Union area should be ≥ largest individual rectangle
    long long max_area = 0;
    long long sum_area = 0;
    
    for (const auto& rect : rectangles) {
        long long area = rect.area();
        max_area = std::max(max_area, area);
        sum_area += area;
    }
    
    // Union area must be: max_individual ≤ union ≤ sum_all
    return union_area >= max_area && union_area <= sum_area;
}

/**
 * Print algorithm execution details (for debugging)
 */
void printAlgorithmTrace(const std::vector<Rectangle>& rectangles) {
    std::cout << "\n=== ALGORITHM TRACE ===" << std::endl;
    std::cout << "Input: " << rectangles.size() << " rectangles" << std::endl;
    
    // Show rectangles
    std::cout << "\nRectangles:" << std::endl;
    for (size_t i = 0; i < rectangles.size(); ++i) {
        std::cout << "  " << i << ": ";
        rectangles[i].print();
        std::cout << std::endl;
    }
    
    // Generate events
    auto events = generateAndSortEvents(rectangles);
    std::cout << "\nEvents (" << events.size() << " total):" << std::endl;
    for (size_t i = 0; i < events.size(); ++i) {
        std::cout << "  " << i << ": ";
        events[i].print();
        std::cout << std::endl;
    }
    
    // Compress coordinates
    auto comp = buildCompressorFromEvents(events);
    std::cout << "\nCompressed coordinates (" << comp.size() << " unique):" << std::endl;
    for (int i = 0; i < comp.size(); ++i) {
        std::cout << "  " << i << " → " << comp.getCoordinate(i);
        if (i < comp.size() - 1) {
            std::cout << " (length: " << comp.getLength(i) << ")";
        }
        std::cout << std::endl;
    }
    
    // Sweep
    SegmentTree tree(&comp);
    long long total_area = 0;
    int prev_x = events[0].x;
    
    std::cout << "\nSweep line progression:" << std::endl;
    for (size_t i = 0; i < events.size(); ++i) {
        const auto& event = events[i];
        
        // Calculate area
        int width = event.x - prev_x;
        int height = tree.query();
        long long area = static_cast<long long>(width) * height;
        total_area += area;
        
        std::cout << "  Event " << i << " at x=" << event.x;
        if (area > 0) {
            std::cout << " → Area: [" << prev_x << "," << event.x << ") × " 
                      << height << " = " << area;
        }
        std::cout << std::endl;
        
        // Update tree
        int y1_idx = comp.getIndex(event.y1);
        int y2_idx = comp.getIndex(event.y2);
        tree.update(y1_idx, y2_idx, event.delta);
        
        std::cout << "    Coverage after update: " << tree.query() << std::endl;
        
        prev_x = event.x;
    }
    
    std::cout << "\nTotal union area: " << total_area << std::endl;
}

#endif // SWEEP_ALGORITHM_HPP