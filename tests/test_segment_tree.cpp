/**
 * MODULE 3: SEGMENT TREE TESTS
 * 
 * Test suite for SegmentTree coverage tracking
 * This is the most complex module - tests are critical!
 */

#include <iostream>
#include <cassert>
#include <vector>
#include "geometry.hpp"
#include "event.hpp"
#include "compressor.hpp"
#include "segment_tree.hpp"

// Test counter
int tests_passed = 0;
int tests_total = 0;

// Helper macros
#define TEST(name) \
    tests_total++; \
    std::cout << "\n TEST " << tests_total << ": " << name << std::endl;

#define PASS() \
    tests_passed++; \
    std::cout << "    PASSED" << std::endl;

/**
 * TEST 1: Single Interval Coverage
 */
void test_single_interval() {
    TEST("Single Interval Coverage");
    
    // Coordinates: {0, 10, 20, 30}
    // Intervals: [0,1)=[0,10), [1,2)=[10,20), [2,3)=[20,30)
    CoordinateCompressor comp;
    comp.addCoordinate(0);
    comp.addCoordinate(10);
    comp.addCoordinate(20);
    comp.addCoordinate(30);
    comp.compress();
    
    SegmentTree tree(&comp);
    
    // Initially: nothing covered
    assert(tree.query() == 0);
    std::cout << "    Initially: covered = 0" << std::endl;
    
    // Cover interval [0, 1): [0, 10)
    tree.update(0, 1, +1);
    assert(tree.query() == 10);
    std::cout << "   After covering [0,10): covered = 10" << std::endl;
    
    // Remove coverage
    tree.update(0, 1, -1);
    assert(tree.query() == 0);
    std::cout << "    After removing: covered = 0" << std::endl;
    
    PASS();
}

/**
 * TEST 2: Multiple Intervals
 */
void test_multiple_intervals() {
    TEST("Multiple Intervals");
    
    CoordinateCompressor comp;
    comp.addCoordinate(0);
    comp.addCoordinate(10);
    comp.addCoordinate(20);
    comp.addCoordinate(30);
    comp.compress();
    
    SegmentTree tree(&comp);
    
    // Cover [0, 2): [0, 20)
    tree.update(0, 2, +1);
    assert(tree.query() == 20);
    std::cout << "    Covering [0,20): covered = 20" << std::endl;
    
    // Cover [1, 3): [10, 30)
    tree.update(1, 3, +1);
    // Now [0,10) has count=1, [10,20) has count=2, [20,30) has count=1
    // Total = 10 + 10 + 10 = 30
    assert(tree.query() == 30);
    std::cout << "   After adding [10,30): covered = 30" << std::endl;
    
    PASS();
}

/**
 * TEST 3: Overlapping Coverage
 */
void test_overlapping_coverage() {
    TEST("Overlapping Coverage");
    
    CoordinateCompressor comp;
    comp.addCoordinate(0);
    comp.addCoordinate(5);
    comp.addCoordinate(10);
    comp.addCoordinate(15);
    comp.compress();
    
    SegmentTree tree(&comp);
    
    // Add first rectangle: [0, 2) = [0, 10)
    tree.update(0, 2, +1);
    assert(tree.query() == 10);
    std::cout << "   First rectangle [0,10): covered = 10" << std::endl;
    
    // Add second rectangle: [1, 3) = [5, 15)
    tree.update(1, 3, +1);
    // Union is [0, 15) = 15
    assert(tree.query() == 15);
    std::cout << "    Second rectangle [5,15): union = 15" << std::endl;
    
    // Remove first: [0, 2)
    tree.update(0, 2, -1);
    // Only [5, 15) remains = 10
    assert(tree.query() == 10);
    std::cout << "    After removing first: covered = 10" << std::endl;
    
    // Remove second: [1, 3)
    tree.update(1, 3, -1);
    assert(tree.query() == 0);
    std::cout << "   After removing second: covered = 0" << std::endl;
    
    PASS();
}

/**
 * TEST 4: Complete Overlap (One Inside Another)
 */
void test_complete_overlap() {
    TEST("Complete Overlap");
    
    CoordinateCompressor comp;
    comp.addCoordinate(0);
    comp.addCoordinate(5);
    comp.addCoordinate(10);
    comp.addCoordinate(15);
    comp.compress();
    
    SegmentTree tree(&comp);
    
    // Large rectangle: [0, 3) = [0, 15)
    tree.update(0, 3, +1);
    assert(tree.query() == 15);
    std::cout << "    Large rectangle [0,15): covered = 15" << std::endl;
    
    // Small rectangle inside: [1, 2) = [5, 10)
    tree.update(1, 2, +1);
    // Still 15 (small is inside large)
    assert(tree.query() == 15);
    std::cout << "    Adding contained [5,10): still = 15" << std::endl;
    
    // Remove small
    tree.update(1, 2, -1);
    assert(tree.query() == 15);
    std::cout << "   Removing small: still = 15 (large remains)" << std::endl;
    
    // Remove large
    tree.update(0, 3, -1);
    assert(tree.query() == 0);
    std::cout << "    Removing large: covered = 0" << std::endl;
    
    PASS();
}

/**
 * TEST 5: Non-Overlapping Intervals
 */
void test_non_overlapping() {
    TEST("Non-Overlapping Intervals");
    
    CoordinateCompressor comp;
    comp.addCoordinate(0);
    comp.addCoordinate(10);
    comp.addCoordinate(20);
    comp.addCoordinate(30);
    comp.compress();
    
    SegmentTree tree(&comp);
    
    // Cover [0, 1): [0, 10)
    tree.update(0, 1, +1);
    assert(tree.query() == 10);
    
    // Cover [2, 3): [20, 30)
    tree.update(2, 3, +1);
    // Total = 10 + 10 = 20
    assert(tree.query() == 20);
    std::cout << "   Two disjoint intervals: 10 + 10 = 20" << std::endl;
    
    PASS();
}

/**
 * TEST 6: Real Example with Events
 */
void test_real_example() {
    TEST("Real Example with Events");
    
    // Two rectangles: (0,0,10,10) and (5,5,15,15)
    Rectangle r1(0, 0, 10, 10);
    Rectangle r2(5, 5, 15, 15);
    
    auto events = generateAndSortEvents({r1, r2});
    auto comp = buildCompressorFromEvents(events);
    
    std::cout << "   Y-coordinates: ";
    for (int i = 0; i < comp.size(); ++i) {
        std::cout << comp.getCoordinate(i) << " ";
    }
    std::cout << std::endl;
    
    SegmentTree tree(&comp);
    
    // Process events in order
    std::cout << "   Processing events:" << std::endl;
    
    for (const auto& e : events) {
        std::cout << "     x=" << e.x << ", y=[" << e.y1 << "," << e.y2 << "), delta=" << e.delta;
        
        int idx1 = comp.getIndex(e.y1);
        int idx2 = comp.getIndex(e.y2);
        
        tree.update(idx1, idx2, e.delta);
        
        std::cout << " → covered = " << tree.query() << std::endl;
    }
    
    // At end, should be back to 0
    assert(tree.query() == 0);
    std::cout << "   Final state: covered = 0 (all removed)" << std::endl;
    
    PASS();
}

/**
 * TEST 7: Large Compressed Coordinates
 */
void test_large_coordinates() {
    TEST("Large Compressed Coordinates");
    
    CoordinateCompressor comp;
    comp.addCoordinate(0);
    comp.addCoordinate(1000000);
    comp.addCoordinate(999999999);
    comp.compress();
    
    SegmentTree tree(&comp);
    
    // Cover [0, 1): [0, 1000000)
    tree.update(0, 1, +1);
    assert(tree.query() == 1000000);
    std::cout << "   Handles large interval [0, 1000000)" << std::endl;
    
    // Cover [1, 2): [1000000, 999999999)
    tree.update(1, 2, +1);
    assert(tree.query() == 999999999);
    std::cout << "   Total coverage: 999999999" << std::endl;
    
    PASS();
}

/**
 * TEST 8: Stress Test - Many Updates
 */
void test_stress_many_updates() {
    TEST("Stress Test - Many Updates");
    
    CoordinateCompressor comp;
    for (int i = 0; i <= 100; i += 10) {
        comp.addCoordinate(i);
    }
    comp.compress();
    
    SegmentTree tree(&comp);
    
    // Add many rectangles
    for (int i = 0; i < 5; ++i) {
        tree.update(i, i + 2, +1);
    }
    
    int covered = tree.query();
    std::cout << "   After 5 updates: covered = " << covered << std::endl;
    
    // Remove them
    for (int i = 0; i < 5; ++i) {
        tree.update(i, i + 2, -1);
    }
    
    assert(tree.query() == 0);
    std::cout << "    After removing all: covered = 0" << std::endl;
    
    PASS();
}

/**
 * TEST 9: Edge Case - Single Point
 */
void test_single_point() {
    TEST("Edge Case - Single Point");
    
    CoordinateCompressor comp;
    comp.addCoordinate(0);
    comp.addCoordinate(10);
    comp.compress();
    
    SegmentTree tree(&comp);
    
    // Cover [0, 1): [0, 10)
    tree.update(0, 1, +1);
    assert(tree.query() == 10);
    
    std::cout << "    Single interval works correctly" << std::endl;
    
    PASS();
}

/**
 * TEST 10: Union Area Simulation
 */
void test_union_area_simulation() {
    TEST("Union Area Simulation");
    
    // Rectangle 1: (0, 0, 10, 10)
    // Rectangle 2: (5, 5, 15, 15)
    
    Rectangle r1(0, 0, 10, 10);
    Rectangle r2(5, 5, 15, 15);
    
    auto events = generateAndSortEvents({r1, r2});
    auto comp = buildCompressorFromEvents(events);
    SegmentTree tree(&comp);
    
    long long total_area = 0;
    int prev_x = events[0].x;
    
    std::cout << "   Simulating sweep:" << std::endl;
    
    for (const auto& e : events) {
        // Calculate area contribution
        int dx = e.x - prev_x;
        int height = tree.query();
        long long area = static_cast<long long>(dx) * height;
        total_area += area;
        
        if (area > 0) {
            std::cout << "     [" << prev_x << "," << e.x << ") × " << height << " = " << area << std::endl;
        }
        
        // Update tree
        int idx1 = comp.getIndex(e.y1);
        int idx2 = comp.getIndex(e.y2);
        tree.update(idx1, idx2, e.delta);
        
        prev_x = e.x;
    }
    
    std::cout << "   Total area = " << total_area << std::endl;
    
    // Expected: r1 area + r2 area - overlap
    // r1 = 100, r2 = 100, overlap = 25
    // Union = 100 + 100 - 25 = 175
    assert(total_area == 175);
    std::cout << "    Computed union area correctly: 175" << std::endl;
    
    PASS();
}

/**
 * Main test runner
 */
int main() {
    std::cout << "   MODULE 3: SEGMENT TREE - TEST SUITE       " << std::endl;
    
    // Run all tests
    test_single_interval();
    test_multiple_intervals();
    test_overlapping_coverage();
    test_complete_overlap();
    test_non_overlapping();
    test_real_example();
    test_large_coordinates();
    test_stress_many_updates();
    test_single_point();
    test_union_area_simulation();
    
    // Summary
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << " TEST SUMMARY" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    std::cout << "Tests passed: " << tests_passed << " / " << tests_total << std::endl;
    
    if (tests_passed == tests_total) {
        std::cout << "\n ALL TESTS PASSED! Module 3 CONQUERED!" << std::endl;
        return 0;
    } else {
        std::cout << "\n SOME TESTS FAILED!" << std::endl;
        return 1;
    }
}