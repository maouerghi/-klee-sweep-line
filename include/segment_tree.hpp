/**
 * MODULE 3: SEGMENT TREE FOR COVERAGE TRACKING
 * 
 * Purpose: Track which y-intervals are covered by active rectangles
 * 
 * Problem:
 *   At each x-coordinate, we need to know:
 *   "What is the total y-length covered by active rectangles?"
 * 
 * Solution:
 *   Segment tree that:
 *   1. Handles range updates: "add/remove coverage on [y1, y2)"
 *   2. Computes total covered length
 * 
 * Key Insight:
 *   We use COMPRESSED coordinates
 *   Y-interval [y1, y2) → [compressed_y1, compressed_y2)
 */

#ifndef SEGMENT_TREE_HPP
#define SEGMENT_TREE_HPP

#include <vector>
#include <algorithm>
#include "compressor.hpp"

/**
 * SegmentTree for Coverage Tracking
 * 
 * This segment tree tracks coverage counters and computes total covered length
 */
class SegmentTree {
private:
    std::vector<int> count;       // Coverage counter for each node
    std::vector<int> total;       // Total covered length for each node
    const CoordinateCompressor* comp; 
    int n;                        // Number of leaf intervals
    
    /**
     * Push up: Update node based on children and coverage count
     */
    void pushUp(int node, int start, int end) {
        if (count[node] > 0) {
            // This interval is completely covered
            total[node] = comp->getCoordinate(end + 1) - comp->getCoordinate(start);
        } else if (start == end) {
            // Leaf node with no coverage
            total[node] = 0;
        } else {
            // Not covered, sum children
            total[node] = total[2 * node] + total[2 * node + 1];
        }
    }
    
    /**
     * Update range [l, r] by delta
     */
    void update(int node, int start, int end, int l, int r, int delta) {
        // No overlap
        if (r < start || end < l) {
            return;
        }
        
        // Complete overlap
        if (l <= start && end <= r) {
            count[node] += delta;
            pushUp(node, start, end);
            return;
        }
        
        // Partial overlap
        int mid = (start + end) / 2;
        update(2 * node, start, mid, l, r, delta);
        update(2 * node + 1, mid + 1, end, l, r, delta);
        
        pushUp(node, start, end);
    }
    
public:
    /**
     * Constructor
     */
    SegmentTree(const CoordinateCompressor* compressor) 
        : comp(compressor), n(compressor->size() - 1) {
        
        count.resize(4 * n, 0);
        total.resize(4 * n, 0);
    }
    
    /**
     * Update coverage on interval [l, r)
     * Note: We convert [l, r) to [l, r-1] for closed interval tree
     */
    void update(int l, int r, int delta) {
        if (n == 0 || l >= r) return;
        update(1, 0, n - 1, l, r - 1, delta);
    }
    
    /**
     * Query total covered length
     */
    int query() const {
        if (n == 0) return 0;
        return total[1];
    }
    
    /**
     * Get coverage count for debugging
     */
    int getCount() const {
        if (n == 0) return 0;
        return count[1];
    }
    
    /**
     * Print tree for debugging
     */
    void print() const {
        std::cout << "Segment Tree:" << std::endl;
        std::cout << "  Total covered: " << query() << std::endl;
        std::cout << "  Root count: " << getCount() << std::endl;
    }
};

#endif // SEGMENT_TREE_HPP