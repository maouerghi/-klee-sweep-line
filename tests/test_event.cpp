/**
 * MODULE 1: EVENT SYSTEM TESTS
 * 
 * Test suite for Event structure and event generation
 * Validates all functionality before moving to Module 2
 */

#include <iostream>
#include <cassert>
#include <vector>
#include <algorithm>
#include "geometry.hpp"
#include "event.hpp"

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
 * TEST 1: Event Creation
 */
void test_event_creation() {
    TEST("Event Creation");
    
    Event e(5, 0, 10, +1);
    
    assert(e.x == 5);
    assert(e.y1 == 0);
    assert(e.y2 == 10);
    assert(e.delta == +1);
    assert(e.isValid());
    
    PASS();
}

/**
 * TEST 2: Single Rectangle → 2 Events
 */
void test_single_rectangle_events() {
    TEST("Single Rectangle → 2 Events");
    
    Rectangle r(0, 0, 10, 10);
    auto events = generateEvents({r});
    
    // Should generate exactly 2 events
    assert(events.size() == 2);
    std::cout << "    Generated 2 events" << std::endl;
    
    // Sort them
    sortEvents(events);
    
    // First event: left edge
    assert(events[0].x == 0);
    assert(events[0].y1 == 0);
    assert(events[0].y2 == 10);
    assert(events[0].delta == +1);
    std::cout << "    Left edge: x=0, y=[0,10), delta=+1" << std::endl;
    
    // Second event: right edge
    assert(events[1].x == 10);
    assert(events[1].y1 == 0);
    assert(events[1].y2 == 10);
    assert(events[1].delta == -1);
    std::cout << "    Right edge: x=10, y=[0,10), delta=-1" << std::endl;
    
    PASS();
}

/**
 * TEST 3: Multiple Rectangles → 2n Events
 */
void test_multiple_rectangles_events() {
    TEST("Multiple Rectangles → 2n Events");
    
    std::vector<Rectangle> rects = {
        Rectangle(0, 0, 5, 10),
        Rectangle(10, 5, 15, 15),
        Rectangle(20, 0, 25, 20)
    };
    
    auto events = generateEvents(rects);
    
    // Should generate 2 events per rectangle
    assert(events.size() == 6);
    std::cout << "    Generated 6 events (2 × 3 rectangles)" << std::endl;
    
    PASS();
}

/**
 * TEST 4: Event Sorting by X-coordinate
 */
void test_event_sorting_by_x() {
    TEST("Event Sorting by X-coordinate");
    
    std::vector<Rectangle> rects = {
        Rectangle(10, 0, 15, 10),  // x: 10, 15
        Rectangle(0, 0, 5, 10),    // x: 0, 5
        Rectangle(5, 0, 10, 10)    // x: 5, 10
    };
    
    auto events = generateAndSortEvents(rects);
    
    // After sorting, x-coordinates should be in order
    std::cout << "   Event x-coordinates: ";
    for (const auto& e : events) {
        std::cout << e.x << " ";
    }
    std::cout << std::endl;
    
    // Verify order: 0, 5, 5, 10, 10, 15
    assert(events[0].x == 0);
    assert(events[1].x == 5);
    assert(events[2].x == 5);
    assert(events[3].x == 10);
    assert(events[4].x == 10);
    assert(events[5].x == 15);
    
    std::cout << "    Events sorted correctly by x-coordinate" << std::endl;
    
    PASS();
}

/**
 * TEST 5: Tie-Breaking (Removals Before Additions)
 */
void test_tiebreaking() {
    TEST("Tie-Breaking: Removals Before Additions");
    
    // Two rectangles sharing a vertical edge at x=5
    Rectangle r1(0, 0, 5, 10);   // Right edge at x=5
    Rectangle r2(5, 0, 10, 10);  // Left edge at x=5
    
    auto events = generateAndSortEvents({r1, r2});
    
    std::cout << "   Events at x=5:" << std::endl;
    
    // Find events at x=5
    int idx_at_5 = -1;
    for (size_t i = 0; i < events.size(); ++i) {
        if (events[i].x == 5) {
            if (idx_at_5 == -1) idx_at_5 = i;
            std::cout << "     ";
            events[i].print();
            std::cout << std::endl;
        }
    }
    
    // At x=5, removal (-1) should come before addition (+1)
    assert(events[idx_at_5].delta == -1);
    assert(events[idx_at_5 + 1].delta == +1);
    
    std::cout << "    Removal (-1) processed before addition (+1)" << std::endl;
    std::cout << "    Prevents double-counting shared edge" << std::endl;
    
    PASS();
}

/**
 * TEST 6: Overlapping Rectangles
 */
void test_overlapping_rectangles() {
    TEST("Overlapping Rectangles");
    
    Rectangle r1(0, 0, 10, 10);
    Rectangle r2(5, 5, 15, 15);
    
    auto events = generateAndSortEvents({r1, r2});
    
    assert(events.size() == 4);
    
    std::cout << "   Generated events:" << std::endl;
    for (size_t i = 0; i < events.size(); ++i) {
        std::cout << "     " << i << ": ";
        events[i].print();
        std::cout << std::endl;
    }
    
    // Verify order
    assert(events[0].x == 0);   // r1 left
    assert(events[1].x == 5);   // r2 left
    assert(events[2].x == 10);  // r1 right
    assert(events[3].x == 15);  // r2 right
    
    std::cout << "    Events ordered correctly for overlapping rectangles" << std::endl;
    
    PASS();
}

/**
 * TEST 7: Event Comparison Operator
 */
void test_event_comparison() {
    TEST("Event Comparison Operator");
    
    Event e1(5, 0, 10, -1);  // x=5, removal
    Event e2(5, 0, 10, +1);  // x=5, addition
    Event e3(10, 0, 10, +1); // x=10, addition
    
    // Same x: removal < addition
    assert(e1 < e2);
    std::cout << "    Event(x=5, δ=-1) < Event(x=5, δ=+1)" << std::endl;
    
    // Different x: smaller x comes first
    assert(e1 < e3);
    assert(e2 < e3);
    std::cout << "    Event(x=5) < Event(x=10)" << std::endl;
    
    PASS();
}

/**
 * TEST 8: Event Validation
 */
void test_event_validation() {
    TEST("Event Validation");
    
    Event valid(5, 0, 10, +1);
    assert(valid.isValid());
    std::cout << "    Valid event: y1 < y2, delta ∈ {-1, +1}" << std::endl;
    
    Event invalid_y(5, 10, 10, +1);  // y1 == y2
    assert(!invalid_y.isValid());
    std::cout << "    Invalid: y1 == y2" << std::endl;
    
    Event invalid_delta(5, 0, 10, 0);  // delta = 0
    assert(!invalid_delta.isValid());
    std::cout << "    Invalid: delta = 0" << std::endl;
    
    PASS();
}

/**
 * TEST 9: Many Rectangles
 */
void test_many_rectangles() {
    TEST("Many Rectangles (Stress Test)");
    
    std::vector<Rectangle> rects;
    for (int i = 0; i < 100; ++i) {
        rects.emplace_back(i * 10, i * 5, i * 10 + 8, i * 5 + 3);
    }
    
    auto events = generateAndSortEvents(rects);
    
    assert(events.size() == 200);
    std::cout << "    Generated 200 events (100 rectangles)" << std::endl;
    
    // Verify sorting
    for (size_t i = 1; i < events.size(); ++i) {
        assert(!(events[i] < events[i - 1]));  // Not out of order
    }
    std::cout << "    All events sorted correctly" << std::endl;
    
    PASS();
}

/**
 * TEST 10: Event Equality
 */
void test_event_equality() {
    TEST("Event Equality");
    
    Event e1(5, 0, 10, +1);
    Event e2(5, 0, 10, +1);
    Event e3(5, 0, 10, -1);
    
    assert(e1 == e2);
    assert(!(e1 == e3));
    
    PASS();
}

/**
 * Main test runner
 */
int main() {
    std::cout << "       MODULE 1: EVENTS - TEST SUITE         " << std::endl;
    // Run all tests
    test_event_creation()
    test_single_rectangle_events();
    test_multiple_rectangles_events();
    test_event_sorting_by_x();
    test_tiebreaking();
    test_overlapping_rectangles();
    test_event_comparison();
    test_event_validation();
    test_many_rectangles();
    test_event_equality();
    
    // Summary
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << " TEST SUMMARY" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    std::cout << "Tests passed: " << tests_passed << " / " << tests_total << std::endl;
    
    if (tests_passed == tests_total) {
        std::cout << "\n ALL TESTS PASSED! Module 1 complete!" << std::endl;
        std::cout << "\n  Ready for Module 2 (Coordinate Compression)" << std::endl;
        return 0;
    } else {
        std::cout << "\n SOME TESTS FAILED!" << std::endl;
        return 1;
    }
}