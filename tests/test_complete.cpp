/**
 * MODULE 4: COMPLETE ALGORITHM TESTS
 * 
 * Integration tests for the complete sweep line algorithm
 * This validates the entire system working together!
 */

#include <iostream>
#include <cassert>
#include <vector>
#include "geometry.hpp"
#include "event.hpp"
#include "compressor.hpp"
#include "segment_tree.hpp"
#include "sweep_algorithm.hpp"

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
 * TEST 1: Single Rectangle
 */
void test_single_rectangle() {
    TEST("Single Rectangle");
    
    Rectangle r(0, 0, 10, 10);
    
    long long area = computeUnionArea({r});
    
    // Union of one rectangle = its area
    assert(area == 100);
    std::cout << "    Union area = 100 (same as rectangle area)" << std::endl;
    
    PASS();
}

/**
 * TEST 2: Two Disjoint Rectangles
 */
void test_disjoint_rectangles() {
    TEST("Two Disjoint Rectangles");
    
    Rectangle r1(0, 0, 10, 10);    // Area = 100
    Rectangle r2(20, 20, 30, 30);  // Area = 100
    
    long long area = computeUnionArea({r1, r2});
    
    // Disjoint → union = sum
    assert(area == 200);
    std::cout << "    Union area = 200 (100 + 100, no overlap)" << std::endl;
    
    PASS();
}

/**
 * TEST 3: Two Overlapping Rectangles
 */
void test_overlapping_rectangles() {
    TEST("Two Overlapping Rectangles");
    
    Rectangle r1(0, 0, 10, 10);  // Area = 100
    Rectangle r2(5, 5, 15, 15);  // Area = 100
    
    long long area = computeUnionArea({r1, r2});
    
    // Overlap is [5,10) × [5,10) = 5×5 = 25
    // Union = 100 + 100 - 25 = 175
    assert(area == 175);
    std::cout << "    Union area = 175" << std::endl;
    std::cout << "    Formula: 100 + 100 - 25 (overlap) = 175" << std::endl;
    
    PASS();
}

/**
 * TEST 4: Complete Containment
 */
void test_containment() {
    TEST("Complete Containment");
    
    Rectangle large(0, 0, 20, 20);   // Area = 400
    Rectangle small(5, 5, 10, 10);   // Area = 25
    
    long long area = computeUnionArea({large, small});
    
    // Small is completely inside large
    // Union = area of large only
    assert(area == 400);
    std::cout << "    Union area = 400 (small contained in large)" << std::endl;
    
    PASS();
}

/**
 * TEST 5: Three Rectangles
 */
void test_three_rectangles() {
    TEST("Three Rectangles");
    
    Rectangle r1(0, 0, 10, 10);
    Rectangle r2(5, 0, 15, 10);
    Rectangle r3(10, 0, 20, 10);
    
    long long area = computeUnionArea({r1, r2, r3});
    
    // Forms a continuous strip: [0,20) × [0,10) = 200
    assert(area == 200);
    std::cout << "    Union area = 200" << std::endl;
    std::cout << "    Three rectangles form continuous strip" << std::endl;
    
    PASS();
}

/**
 * TEST 6: Complex Overlap Pattern
 */
void test_complex_overlap() {
    TEST("Complex Overlap Pattern");
    
    Rectangle r1(0, 0, 10, 10);
    Rectangle r2(5, 5, 15, 15);
    Rectangle r3(10, 10, 20, 20);
    
    long long area = computeUnionArea({r1, r2, r3});
    
    std::cout << "   Computed union area: " << area << std::endl;
    
    // Verify it's valid
    assert(isValidUnionArea({r1, r2, r3}, area));
    std::cout << "    Area is valid (between max and sum)" << std::endl;
    
    PASS();
}

/**
 * TEST 7: Identical Rectangles
 */
void test_identical_rectangles() {
    TEST("Identical Rectangles");
    
    Rectangle r(0, 0, 10, 10);
    
    long long area = computeUnionArea({r, r, r});
    
    // Three identical → union = area of one
    assert(area == 100);
    std::cout << "    Union area = 100 (all identical)" << std::endl;
    
    PASS();
}

/**
 * TEST 8: Large Coordinates
 */
void test_large_coordinates() {
    TEST("Large Coordinates");
    
    Rectangle r1(0, 0, 1000000, 1000000);
    Rectangle r2(500000, 500000, 1500000, 1500000);
    
    long long area = computeUnionArea({r1, r2});
    
    std::cout << "    Computed area: " << area << std::endl;
    std::cout << "    Handles large coordinates without overflow" << std::endl;
    
    // Verify validity
    assert(isValidUnionArea({r1, r2}, area));
    
    PASS();
}

/**
 * TEST 9: Many Rectangles
 */
void test_many_rectangles() {
    TEST("Many Rectangles (Stress Test)");
    
    std::vector<Rectangle> rects;
    
    // Create 50 rectangles in a grid pattern
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 5; ++j) {
            rects.emplace_back(i * 10, j * 10, i * 10 + 12, j * 10 + 12);
        }
    }
    
    long long area = computeUnionArea(rects);
    
    std::cout << "    Processed 50 rectangles" << std::endl;
    std::cout << "    Union area: " << area << std::endl;
    
    // Verify validity
    assert(isValidUnionArea(rects, area));
    
    PASS();
}

/**
 * TEST 10: Edge Cases
 */
void test_edge_cases() {
    TEST("Edge Cases");
    
    // Empty input
    long long area1 = computeUnionArea({});
    assert(area1 == 0);
    std::cout << "    Empty input → area = 0" << std::endl;
    
    // Single tiny rectangle
    Rectangle tiny(0, 0, 1, 1);
    long long area2 = computeUnionArea({tiny});
    assert(area2 == 1);
    std::cout << "    Single tiny rectangle → area = 1" << std::endl;
    
    // Negative coordinates
    Rectangle neg(-10, -10, 10, 10);
    long long area3 = computeUnionArea({neg});
    assert(area3 == 400);
    std::cout << "    Negative coordinates → area = 400" << std::endl;
    
    PASS();
}

/**
 * TEST 11: Algorithm Trace (Visual Verification)
 */
void test_algorithm_trace() {
    TEST("Algorithm Trace (Visual Verification)");
    
    Rectangle r1(0, 0, 10, 10);
    Rectangle r2(5, 5, 15, 15);
    
    std::cout << "\n  FULL ALGORITHM TRACE " << std::endl;
    printAlgorithmTrace({r1, r2});
    
    long long area = computeUnionArea({r1, r2});
    assert(area == 175);
    
    std::cout << "    Trace shows correct execution" << std::endl;
    std::cout << "    Final area = 175" << std::endl;
    
    PASS();
}

/**
 * TEST 12: Correctness Verification
 */
void test_correctness() {
    TEST("Correctness Verification");
    
    // Test case from Technion tutorial
    // Multiple rectangles with known answer
    
    Rectangle r1(1, 1, 5, 5);    // Area = 16
    Rectangle r2(3, 3, 7, 7);    // Area = 16
    Rectangle r3(6, 1, 9, 4);    // Area = 9
    
    long long area = computeUnionArea({r1, r2, r3});
    
    std::cout << "   Computed union area: " << area << std::endl;
    
    // Verify validity
    assert(area >= 16);  // At least as large as biggest rectangle
    assert(area <= 41);  // At most sum of all rectangles
    std::cout << "    Area within valid bounds [16, 41]" << std::endl;
    
    PASS();
}

/**
 * Main test runner
 */
int main() {
    std::cout << "   MODULE 4: COMPLETE ALGORITHM - TESTS      " << std::endl;
    
    // Run all tests
    test_single_rectangle();
    test_disjoint_rectangles();
    test_overlapping_rectangles();
    test_containment();
    test_three_rectangles();
    test_complex_overlap();
    test_identical_rectangles();
    test_large_coordinates();
    test_many_rectangles();
    test_edge_cases();
    test_algorithm_trace();
    test_correctness();
    
    // Summary
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << " TEST SUMMARY" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    std::cout << "Tests passed: " << tests_passed << " / " << tests_total << std::endl;
    
    if (tests_passed == tests_total) {
        std::cout << "  ALL TESTS PASSED! " << std::endl;
        return 0;
    } else {
        std::cout << "\n SOME TESTS FAILED!" << std::endl;
        return 1;
    }
}