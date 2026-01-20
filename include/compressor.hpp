/**
 * MODULE 2: COORDINATE COMPRESSION
 * 
 * Purpose: Map sparse coordinates to dense range [0, n)
 * 
 * Problem:
 *   Y-coordinates can be up to 10^9
 *   Can't create array[10^9] - too much memory
 * 
 * Solution:
 *   Compress coordinates to smaller range
 *   Original: {5, 100, 1000, 999999999}
 *   Compressed: {0, 1, 2, 3}
 *   
 * Key Properties:
 *   - Preserves order: 5 < 100 → 0 < 1
 *   - Preserves relative distances (intervals)
 *   - Allows O(n) space instead of O(MAX_COORD)
 */

#ifndef COMPRESSOR_HPP
#define COMPRESSOR_HPP

#include <vector>
#include <algorithm>
#include <map>
#include <stdexcept>

/**
 * CoordinateCompressor Class
 * 
 * Usage:
 *   1. Add all coordinates: addCoordinate(y)
 *   2. Compress: compress()
 *   3. Query: getIndex(y), getCoordinate(idx), getLength(idx)
 * 
 * Example:
 *   CoordinateCompressor comp;
 *   comp.addCoordinate(5);
 *   comp.addCoordinate(100);
 *   comp.addCoordinate(1000);
 *   comp.compress();
 *   
 *   comp.getIndex(5)    → 0
 *   comp.getIndex(100)  → 1
 *   comp.getIndex(1000) → 2
 *   
 *   comp.getCoordinate(0) → 5
 *   comp.getCoordinate(1) → 100
 *   
 *   comp.getLength(0) → 95  (100 - 5)
 *   comp.getLength(1) → 900 (1000 - 100)
 */
class CoordinateCompressor {
private:
    std::vector<int> sorted_coords;     // Sorted unique coordinates
    std::map<int, int> coord_to_index;  // Original → Compressed
    bool is_compressed;                 // Have we called compress()?
    
public:
    /**
     * Constructor
     */
    CoordinateCompressor() : is_compressed(false) {}
    
    /**
     * Add a coordinate to be compressed
     * 
     * Call this for every y-coordinate that appears in events
     * Duplicates are automatically handled (stored only once)
     * 
     * @param coord: Coordinate to add
     * 
     * Example:
     *   comp.addCoordinate(5);
     *   comp.addCoordinate(100);
     *   comp.addCoordinate(5);  // Duplicate - ignored
     */
    void addCoordinate(int coord) {
        if (is_compressed) {
            throw std::runtime_error("Cannot add coordinates after compression");
        }
        sorted_coords.push_back(coord);
    }
    
    /**
     * Compress the coordinates
     * 
     * This must be called after all coordinates are added
     * and before any queries (getIndex, getCoordinate, getLength)
     * 
     * What it does:
     * 1. Sort coordinates
     * 2. Remove duplicates
     * 3. Create mapping: original → compressed index
     * 
     * Time Complexity: O(n log n) for sorting
     * Space Complexity: O(n) for mappings
     * 
     * Example:
     *   Before: sorted_coords = [5, 100, 5, 1000]
     *   After:  sorted_coords = [5, 100, 1000]
     *           coord_to_index = {5→0, 100→1, 1000→2}
     */
    void compress() {
        if (is_compressed) {
            return;  // Already compressed
        }
        
        // Sort coordinates
        std::sort(sorted_coords.begin(), sorted_coords.end());
        
        // Remove duplicates
        auto last = std::unique(sorted_coords.begin(), sorted_coords.end());
        sorted_coords.erase(last, sorted_coords.end());
        
        // Build mapping: coordinate → index
        coord_to_index.clear();
        for (size_t i = 0; i < sorted_coords.size(); ++i) {
            coord_to_index[sorted_coords[i]] = i;
        }
        
        is_compressed = true;
    }
    
    /**
     * Get compressed index for a coordinate
     * 
     * @param coord: Original coordinate
     * @return: Compressed index [0, n)
     * 
     * Example:
     *   Coordinates: {5, 100, 1000}
     *   getIndex(5)    → 0
     *   getIndex(100)  → 1
     *   getIndex(1000) → 2
     * 
     * Throws if:
     * - compress() not called yet
     * - coordinate not added
     */
    int getIndex(int coord) const {
        if (!is_compressed) {
            throw std::runtime_error("Must call compress() before getIndex()");
        }
        
        auto it = coord_to_index.find(coord);
        if (it == coord_to_index.end()) {
            throw std::out_of_range("Coordinate not found: " + std::to_string(coord));
        }
        
        return it->second;
    }
    
    /**
     * Get original coordinate from compressed index
     * 
     * @param index: Compressed index
     * @return: Original coordinate
     * 
     * Example:
     *   Coordinates: {5, 100, 1000}
     *   getCoordinate(0) → 5
     *   getCoordinate(1) → 100
     *   getCoordinate(2) → 1000
     * 
     * Throws if:
     * - compress() not called yet
     * - index out of range
     */
    int getCoordinate(int index) const {
        if (!is_compressed) {
            throw std::runtime_error("Must call compress() before getCoordinate()");
        }
        
        if (index < 0 || index >= static_cast<int>(sorted_coords.size())) {
            throw std::out_of_range("Index out of range: " + std::to_string(index));
        }
        
        return sorted_coords[index];
    }
    
    /**
     * Get the length of an interval
     * 
     * Returns the difference between consecutive coordinates
     * This is crucial for area calculation!
     * 
     * @param index: Compressed index
     * @return: Length of interval [index, index+1)
     * 
     * Example:
     *   Coordinates: {5, 100, 1000}
     *   
     *   Interval 0: [5, 100)
     *   getLength(0) → 100 - 5 = 95
     *   
     *   Interval 1: [100, 1000)
     *   getLength(1) → 1000 - 100 = 900
     * 
     * Visual:
     *   Index:  0      1        2
     *   Coord:  5      100      1000
     *          |---95---|---900---|
     *          ↑        ↑         ↑
     *       length(0) length(1)
     * 
     * Throws if:
     * - compress() not called yet
     * - index is last (no next interval)
     */
    int getLength(int index) const {
        if (!is_compressed) {
            throw std::runtime_error("Must call compress() before getLength()");
        }
        
        if (index < 0 || index >= static_cast<int>(sorted_coords.size()) - 1) {
            throw std::out_of_range("Invalid index for getLength(): " + std::to_string(index));
        }
        
        return sorted_coords[index + 1] - sorted_coords[index];
    }
    
    /**
     * Get number of unique coordinates
     * 
     * @return: Number of compressed coordinates
     */
    int size() const {
        if (!is_compressed) {
            throw std::runtime_error("Must call compress() before size()");
        }
        return sorted_coords.size();
    }
    
    /**
     * Clear all data and reset
     */
    void clear() {
        sorted_coords.clear();
        coord_to_index.clear();
        is_compressed = false;
    }
    
    /**
     * Print compression mapping (for debugging)
     */
    void print() const {
        if (!is_compressed) {
            std::cout << "Not compressed yet" << std::endl;
            return;
        }
        
        std::cout << "Coordinate Compression (" << sorted_coords.size() << " unique):" << std::endl;
        for (size_t i = 0; i < sorted_coords.size(); ++i) {
            std::cout << "  Index " << i << " → Coord " << sorted_coords[i];
            if (i < sorted_coords.size() - 1) {
                std::cout << " (length: " << getLength(i) << ")";
            }
            std::cout << std::endl;
        }
    }
};

/**
 * Helper function: Build compressor from event y-coordinates
 * 
 * Extracts all y1 and y2 values from events and builds compressor
 * 
 * @param events: Vector of events
 * @return: Compressed and ready-to-use compressor
 * 
 * Example:
 *   Event e1(0, 5, 100, +1);
 *   Event e2(10, 100, 1000, -1);
 *   
 *   auto comp = buildCompressor({e1, e2});
 *   // Compressor contains: {5, 100, 1000}
 */
#include "event.hpp"  // For Event structure

inline CoordinateCompressor buildCompressorFromEvents(const std::vector<Event>& events) {
    CoordinateCompressor comp;
    
    for (const auto& event : events) {
        comp.addCoordinate(event.y1);
        comp.addCoordinate(event.y2);
    }
    
    comp.compress();
    return comp;
}

#endif // COMPRESSOR_HPP