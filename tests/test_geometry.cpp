/**
 * MODULE 0: GEOMETRY TESTS
 * 
 * Test suite for Rectangle structure
 * Validates all functionality before moving to Module 1
*/

#include <iostream>
#include <cassert>
#include <stdexcept>
#include "geometry.hpp"

// Test counter
int tests_passed = 0;
int tests_total = 0;

// Helper macro for tests
#define TEST(name) \
    tests_total++; \
    std::cout << "\n TEST " << tests_total << ": " << name << std::endl;

#define PASS() \
    tests_passed++; \
    std::cout << "    PASSED" << std::endl;

/**
 * TEST 1: Basic Rectangle Creation
 */
void test_basic_creation() {
    TEST("Basic Rectangle Creation");
    
    Rectangle r(0, 0, 10, 10);
    
    assert(r.x1 == 0);
    assert(r.y1 == 0);
    assert(r.x2 == 10);
    assert(r.y2 == 10);
    assert(r.isValid());
    
    PASS();
}

/**
 * TEST 2: Rectangle Area Calculation
 */
void test_area_calculation() {
    TEST("Rectangle Area Calculation");
    
    Rectangle r1(0, 0, 10, 10);
    assert(r1.area() == 100);
    
    Rectangle r2(0, 0, 5, 20);
    assert(r2.area() == 100);
    
    Rectangle r3(-5, -5, 5, 5);
    assert(r3.area() == 100);
    
    PASS();
}

/**
 * TEST 3: Large Coordinates (Overflow Prevention)
 */
void test_large_coordinates() {
    TEST("Large Coordinates - No Overflow");
    
    // This would overflow if we used int!
    Rectangle r(0, 0, 100000, 100000);
    long long expected_area = 10000000000LL;  // 10^10
    
    assert(r.area() == expected_area);
    std::cout << "   Area: " << r.area() << " (correct, no overflow)" << std::endl;
    
    PASS();
}

/**
 * TEST 4: Invalid Rectangle Detection
 */
void test_invalid_rectangles() {
    TEST("Invalid Rectangle Detection");
    
    // Test 4a: Point (x1 == x2, y1 == y2)
    try {
        Rectangle point(5, 5, 5, 5);
        assert(false);  // Should not reach here
    } catch (const std::invalid_argument& e) {
        std::cout << "    Correctly rejected point" << std::endl;
    }
    
    // Test 4b: Vertical line (x1 == x2)
    try {
        Rectangle vline(5, 0, 5, 10);
        assert(false);  // Should not reach here
    } catch (const std::invalid_argument& e) {
        std::cout << "    Correctly rejected vertical line" << std::endl;
    }
    
    // Test 4c: Horizontal line (y1 == y2)
    try {
        Rectangle hline(0, 5, 10, 5);
        assert(false);  // Should not reach here
    } catch (const std::invalid_argument& e) {
        std::cout << "    Correctly rejected horizontal line" << std::endl;
    }
    
    // Test 4d: Inverted coordinates
    try {
        Rectangle inverted(10, 10, 0, 0);
        assert(false);  // Should not reach here
    } catch (const std::invalid_argument& e) {
        std::cout << "    Correctly rejected inverted rectangle" << std::endl;
    }
    
    PASS();
}

/**
 * TEST 5: Width and Height
 */
void test_dimensions() {
    TEST("Width and Height");
    
    Rectangle r(0, 0, 10, 20);
    assert(r.width() == 10);
    assert(r.height() == 20);
    
    Rectangle r2(-5, -10, 5, 10);
    assert(r2.width() == 10);
    assert(r2.height() == 20);
    
    PASS();
}

/**
 * TEST 6: Rectangle Overlap - Clear Cases
 */
void test_overlap_clear() {
    TEST("Rectangle Overlap - Clear Cases");
    
    // Two overlapping rectangles
    Rectangle r1(0, 0, 10, 10);
    Rectangle r2(5, 5, 15, 15);
    assert(r1.overlaps(r2));
    assert(r2.overlaps(r1));  // Symmetric
    std::cout << "    Detects overlapping rectangles" << std::endl;
    
    // Two disjoint rectangles
    Rectangle r3(0, 0, 5, 5);
    Rectangle r4(10, 10, 15, 15);
    assert(!r3.overlaps(r4));
    assert(!r4.overlaps(r3));  // Symmetric
    std::cout << "    Detects disjoint rectangles" << std::endl;
    
    PASS();
}

/**
 * TEST 7: Rectangle Overlap - Edge Cases
 */
void test_overlap_edges() {
    TEST("Rectangle Overlap - Edge Cases");
    
    // Adjacent horizontally (share vertical edge)
    Rectangle r1(0, 0, 5, 10);
    Rectangle r2(5, 0, 10, 10);
    assert(!r1.overlaps(r2));
    std::cout << "    Adjacent rectangles (vertical edge) don't overlap" << std::endl;
    
    // Adjacent vertically (share horizontal edge)
    Rectangle r3(0, 0, 10, 5);
    Rectangle r4(0, 5, 10, 10);
    assert(!r3.overlaps(r4));
    std::cout << "    Adjacent rectangles (horizontal edge) don't overlap" << std::endl;
    
    // Share only a corner
    Rectangle r5(0, 0, 5, 5);
    Rectangle r6(5, 5, 10, 10);
    assert(!r5.overlaps(r6));
    std::cout << "    Rectangles sharing only corner don't overlap" << std::endl;
    
    PASS();
}

/**
 * TEST 8: Rectangle Overlap - Containment
 */
void test_overlap_containment() {
    TEST("Rectangle Overlap - Containment");
    
    // r2 completely inside r1
    Rectangle r1(0, 0, 20, 20);
    Rectangle r2(5, 5, 10, 10);
    assert(r1.overlaps(r2));
    assert(r2.overlaps(r1));
    std::cout << "    Containment detected as overlap" << std::endl;
    
    // Identical rectangles
    Rectangle r3(0, 0, 10, 10);
    Rectangle r4(0, 0, 10, 10);
    assert(r3.overlaps(r4));
    std::cout << "    Identical rectangles overlap" << std::endl;
    
    PASS();
}

/**
 * TEST 9: Equality Operator
 */
void test_equality() {
    TEST("Equality Operator");
    
    Rectangle r1(0, 0, 10, 10);
    Rectangle r2(0, 0, 10, 10);
    Rectangle r3(0, 0, 10, 11);
    
    assert(r1 == r2);
    assert(!(r1 == r3));
    
    PASS();
}

/**
 * TEST 10: Negative Coordinates
 */
void test_negative_coordinates() {
    TEST("Negative Coordinates");
    
    Rectangle r(-10, -10, 10, 10);
    assert(r.isValid());
    assert(r.area() == 400);
    assert(r.width() == 20);
    assert(r.height() == 20);
    
    PASS();
}

/**
 * Main test runner
 */
int main() {

    std::cout << "       MODULE 0: GEOMETRY - TEST SUITE          " << std::endl;
  
    
    // Run all tests
    test_basic_creation();
    test_area_calculation();
    test_large_coordinates();
    test_invalid_rectangles();
    test_dimensions();
    test_overlap_clear();
    test_overlap_edges();
    test_overlap_containment();
    test_equality();
    test_negative_coordinates();
    
    // Summary
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << " TEST SUMMARY" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    std::cout << "Tests passed: " << tests_passed << " / " << tests_total << std::endl;
    
    if (tests_passed == tests_total) {
        std::cout << "\n ALL TESTS PASSED! Module 0 complete!" << std::endl;
        std::cout << "\n  Ready for Module 1 (Events)" << std::endl;
        return 0;
    } else {
        std::cout << "\n SOME TESTS FAILED" << std::endl;
        return 1;
    }
}