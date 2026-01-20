/**
 * MODULE 2: COORDINATE COMPRESSION TESTS
 * 
 * Test suite for CoordinateCompressor
 * Validates all functionality before moving to Module 3
 */

#include <iostream>
#include <cassert>
#include <vector>
#include "geometry.hpp"
#include "event.hpp"
#include "compressor.hpp"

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
 * TEST 1: Basic Compression
 */
void test_basic_compression() {
    TEST("Basic Compression");
    
    CoordinateCompressor comp;
    comp.addCoordinate(5);
    comp.addCoordinate(100);
    comp.addCoordinate(1000);
    comp.compress();
    
    // Check mappings
    assert(comp.getIndex(5) == 0);
    assert(comp.getIndex(100) == 1);
    assert(comp.getIndex(1000) == 2);
    
    std::cout << "    5 → 0, 100 → 1, 1000 → 2" << std::endl;
    
    // Reverse mappings
    assert(comp.getCoordinate(0) == 5);
    assert(comp.getCoordinate(1) == 100);
    assert(comp.getCoordinate(2) == 1000);
    
    std::cout << "    Reverse mappings correct" << std::endl;
    
    PASS();
}

/**
 * TEST 2: Duplicate Handling
 */
void test_duplicate_handling() {
    TEST("Duplicate Handling");
    
    CoordinateCompressor comp;
    comp.addCoordinate(5);
    comp.addCoordinate(5);   // Duplicate
    comp.addCoordinate(100);
    comp.addCoordinate(5);   // Another duplicate
    comp.addCoordinate(100); // Duplicate
    comp.compress();
    
    // Should have only 2 unique coordinates
    assert(comp.size() == 2);
    std::cout << "    Duplicates removed: 5 coords → 2 unique" << std::endl;
    
    assert(comp.getIndex(5) == 0);
    assert(comp.getIndex(100) == 1);
    
    PASS();
}

/**
 * TEST 3: Unsorted Input Handling
 */
void test_unsorted_input() {
    TEST("Unsorted Input Handling");
    
    CoordinateCompressor comp;
    // Add in random order
    comp.addCoordinate(1000);
    comp.addCoordinate(5);
    comp.addCoordinate(500);
    comp.addCoordinate(10);
    comp.compress();
    
    // Should be sorted: 5 < 10 < 500 < 1000
    assert(comp.getIndex(5) == 0);
    assert(comp.getIndex(10) == 1);
    assert(comp.getIndex(500) == 2);
    assert(comp.getIndex(1000) == 3);
    
    std::cout << "    Coordinates sorted: 5→0, 10→1, 500→2, 1000→3" << std::endl;
    
    PASS();
}

/**
 * TEST 4: Interval Lengths
 */
void test_interval_lengths() {
    TEST("Interval Lengths");
    
    CoordinateCompressor comp;
    comp.addCoordinate(5);
    comp.addCoordinate(100);
    comp.addCoordinate(1000);
    comp.compress();
    
    // Interval [0,1): [5, 100)
    assert(comp.getLength(0) == 95);
    std::cout << "    Length(0) = 95 (100 - 5)" << std::endl;
    
    // Interval [1,2): [100, 1000)
    assert(comp.getLength(1) == 900);
    std::cout << "    Length(1) = 900 (1000 - 100)" << std::endl;
    
    PASS();
}

/**
 * TEST 5: Negative Coordinates
 */
void test_negative_coordinates() {
    TEST("Negative Coordinates");
    
    CoordinateCompressor comp;
    comp.addCoordinate(-100);
    comp.addCoordinate(-10);
    comp.addCoordinate(0);
    comp.addCoordinate(50);
    comp.compress();
    
    assert(comp.getIndex(-100) == 0);
    assert(comp.getIndex(-10) == 1);
    assert(comp.getIndex(0) == 2);
    assert(comp.getIndex(50) == 3);
    
    std::cout << "    Handles negative coordinates correctly" << std::endl;
    
    // Check lengths
    assert(comp.getLength(0) == 90);   // -10 - (-100)
    assert(comp.getLength(1) == 10);   // 0 - (-10)
    assert(comp.getLength(2) == 50);   // 50 - 0
    
    std::cout << "    Interval lengths correct for negative coords" << std::endl;
    
    PASS();
}

/**
 * TEST 6: Error Handling - Query Before Compress
 */
void test_error_query_before_compress() {
    TEST("Error Handling - Query Before Compress");
    
    CoordinateCompressor comp;
    comp.addCoordinate(5);
    
    // Should throw when querying before compress()
    try {
        comp.getIndex(5);
        assert(false);  // Should not reach here
    } catch (const std::runtime_error& e) {
        std::cout << "    Correctly throws when getIndex() before compress()" << std::endl;
    }
    
    try {
        comp.getCoordinate(0);
        assert(false);
    } catch (const std::runtime_error& e) {
        std::cout << "    Correctly throws when getCoordinate() before compress()" << std::endl;
    }
    
    PASS();
}

/**
 * TEST 7: Error Handling - Invalid Coordinate
 */
void test_error_invalid_coordinate() {
    TEST("Error Handling - Invalid Coordinate");
    
    CoordinateCompressor comp;
    comp.addCoordinate(5);
    comp.addCoordinate(100);
    comp.compress();
    
    // Query non-existent coordinate
    try {
        comp.getIndex(50);  // Not added!
        assert(false);
    } catch (const std::out_of_range& e) {
        std::cout << "    Correctly throws for non-existent coordinate" << std::endl;
    }
    
    PASS();
}

/**
 * TEST 8: Error Handling - Invalid Index
 */
void test_error_invalid_index() {
    TEST("Error Handling - Invalid Index");
    
    CoordinateCompressor comp;
    comp.addCoordinate(5);
    comp.addCoordinate(100);
    comp.compress();
    
    // Query out-of-range index
    try {
        comp.getCoordinate(10);  // Only have 0, 1
        assert(false);
    } catch (const std::out_of_range& e) {
        std::cout << "    Correctly throws for out-of-range index" << std::endl;
    }
    
    // getLength on last index
    try {
        comp.getLength(1);  // No interval after last
        assert(false);
    } catch (const std::out_of_range& e) {
        std::cout << "    Correctly throws for getLength() on last index" << std::endl;
    }
    
    PASS();
}

/**
 * TEST 9: Build from Events
 */
void test_build_from_events() {
    TEST("Build Compressor from Events");
    
    // Create events
    std::vector<Event> events = {
        Event(0, 5, 100, +1),
        Event(5, 100, 1000, +1),
        Event(10, 5, 1000, -1)
    };
    
    // Build compressor
    auto comp = buildCompressorFromEvents(events);
    
    // Should have unique y-coordinates: 5, 100, 1000
    assert(comp.size() == 3);
    std::cout << "    Extracted 3 unique y-coordinates from events" << std::endl;
    
    assert(comp.getIndex(5) == 0);
    assert(comp.getIndex(100) == 1);
    assert(comp.getIndex(1000) == 2);
    std::cout << "    Mappings: 5→0, 100→1, 1000→2" << std::endl;
    
    PASS();
}

/**
 * TEST 10: Large Coordinate Range
 */
void test_large_range() {
    TEST("Large Coordinate Range");
    
    CoordinateCompressor comp;
    comp.addCoordinate(0);
    comp.addCoordinate(999999999);  // 10^9 - very large!
    comp.compress();
    
    assert(comp.size() == 2);
    assert(comp.getIndex(0) == 0);
    assert(comp.getIndex(999999999) == 1);
    assert(comp.getLength(0) == 999999999);
    
    std::cout << "    Handles huge coordinate range (10^9)" << std::endl;
    std::cout << "    Memory: O(n) not O(MAX_COORD)!" << std::endl;
    
    PASS();
}

/**
 * TEST 11: Clear and Reuse
 */
void test_clear_and_reuse() {
    TEST("Clear and Reuse");
    
    CoordinateCompressor comp;
    comp.addCoordinate(5);
    comp.addCoordinate(100);
    comp.compress();
    
    assert(comp.size() == 2);
    
    // Clear
    comp.clear();
    
    // Reuse
    comp.addCoordinate(10);
    comp.addCoordinate(20);
    comp.addCoordinate(30);
    comp.compress();
    
    assert(comp.size() == 3);
    assert(comp.getIndex(10) == 0);
    assert(comp.getIndex(20) == 1);
    assert(comp.getIndex(30) == 2);
    
    std::cout << "    Can clear and reuse compressor" << std::endl;
    
    PASS();
}

/**
 * TEST 12: Real Example - Rectangle Events
 */
void test_real_example() {
    TEST("Real Example - Rectangle Events");
    
    // Create rectangles
    std::vector<Rectangle> rects = {
        Rectangle(0, 0, 10, 10),
        Rectangle(5, 5, 15, 15)
    };
    
    // Generate events
    auto events = generateAndSortEvents(rects);
    
    // Build compressor
    auto comp = buildCompressorFromEvents(events);
    
    std::cout << "   Coordinates extracted: ";
    for (int i = 0; i < comp.size(); ++i) {
        std::cout << comp.getCoordinate(i) << " ";
    }
    std::cout << std::endl;
    
    // Should have: 0, 5, 10, 15
    assert(comp.size() == 4);
    assert(comp.getIndex(0) == 0);
    assert(comp.getIndex(5) == 1);
    assert(comp.getIndex(10) == 2);
    assert(comp.getIndex(15) == 3);
    
    std::cout << "    Full pipeline: Rectangles → Events → Compression" << std::endl;
    
    PASS();
}

/**
 * Main test runner
 */
int main() {
    std::cout << "  MODULE 2: COMPRESSION - TEST SUITE         " << std::endl;
    
    // Run all tests
    test_basic_compression();
    test_duplicate_handling();
    test_unsorted_input();
    test_interval_lengths();
    test_negative_coordinates();
    test_error_query_before_compress();
    test_error_invalid_coordinate();
    test_error_invalid_index();
    test_build_from_events();
    test_large_range();
    test_clear_and_reuse();
    test_real_example();
    
    // Summary
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << " TEST SUMMARY" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    std::cout << "Tests passed: " << tests_passed << " / " << tests_total << std::endl;
    
    if (tests_passed == tests_total) {
        std::cout << "\n ALL TESTS PASSED! Module 2 complete!" << std::endl;
        std::cout << "\n  Ready for Module 3 (Segment Tree)" << std::endl;
        std::cout << "\n  WARNING: Module 3 is the HARDEST part!" << std::endl;
        std::cout << "  \n  Take your time and understand it thoroughly." << std::endl;
        return 0;
    } else {
        std::cout << "\n SOME TESTS FAILED" << std::endl;
        return 1;
    }
}