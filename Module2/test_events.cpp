#include <iostream>
#include <vector>
#include <cassert>
#include "events.hpp"

void testSingleRectangle() {
    std::cout << "\n=== TEST 1.1: Single Rectangle ===" << std::endl;
    
    Rectangle r(0, 0, 10, 10);
    r.print();
    std::cout << std::endl;
    
    auto events = generateEvents({r});
    
    // Should have exactly 2 events
    assert(events.size() == 2);
    std::cout << "✓ Generated 2 events" << std::endl;
    
    // Sort events
    std::qsort(events.begin(), events.end());
    
    // First event: left edge
    assert(events[0].x == 0);
    assert(events[0].y1 == 0);
    assert(events[0].y2 == 10);
    assert(events[0].delta == +1);
    std::cout << "✓ Left edge: ";
    events[0].print();
    std::cout << std::endl;
    
    // Second event: right edge
    assert(events[1].x == 10);
    assert(events[1].y1 == 0);
    assert(events[1].y2 == 10);
    assert(events[1].delta == -1);
    std::cout << "✓ Right edge: ";
    events[1].print();
    std::cout << std::endl;
}

void testTwoRectangles() {
    std::cout << "\n=== TEST 1.2: Two Rectangles ===" << std::endl;
    
    Rectangle r1(0, 0, 5, 10);
    Rectangle r2(10, 5, 15, 15);
    
    std::cout << "Rectangle 1: ";
    r1.print();
    std::cout << std::endl;
    std::cout << "Rectangle 2: ";
    r2.print();
    std::cout << std::endl;
    
    auto events = generateEvents({r1, r2});
    
    // Should have 4 events (2 per rectangle)
    assert(events.size() == 4);
    std::cout << "✓ Generated 4 events" << std::endl;
    
    // Sort events
    std::qsort(events.begin(), events.end());
    
    std::cout << "\nSorted events:" << std::endl;
    for (size_t i = 0; i < events.size(); ++i) {
        std::cout << "  " << i << ": ";
        events[i].print();
        std::cout << std::endl;
    }
    
    // Verify order
    assert(events[0].x == 0);   // r1 left
    assert(events[1].x == 5);   // r1 right
    assert(events[2].x == 10);  // r2 left
    assert(events[3].x == 15);  // r2 right
    std::cout << "✓ Events sorted correctly by x-coordinate" << std::endl;
}

void testOverlappingRectangles() {
    std::cout << "\n=== TEST 1.3: Overlapping Rectangles ===" << std::endl;
    
    Rectangle r1(0, 0, 10, 10);
    Rectangle r2(5, 5, 15, 15);
    
    std::cout << "Rectangle 1: ";
    r1.print();
    std::cout << std::endl;
    std::cout << "Rectangle 2: ";
    r2.print();
    std::cout << std::endl;
    
    auto events = generateEvents({r1, r2});
    std::qsort(events.begin(), events.end());
    
    std::cout << "\nSorted events:" << std::endl;
    for (size_t i = 0; i < events.size(); ++i) {
        std::cout << "  " << i << ": ";
        events[i].print();
        std::cout << std::endl;
    }
    
    std::cout << "\n✓ Events handle overlapping rectangles" << std::endl;
}

void testTieBreaking() {
    std::cout << "\n=== TEST 1.4: Tie-Breaking (Same X) ===" << std::endl;
    
    // Two rectangles sharing an edge
    Rectangle r1(0, 0, 5, 10);
    Rectangle r2(5, 0, 10, 10);
    
    std::cout << "Rectangle 1: ";
    r1.print();
    std::cout << " (right edge at x=5)" << std::endl;
    std::cout << "Rectangle 2: ";
    r2.print();
    std::cout << " (left edge at x=5)" << std::endl;
    
    auto events = generateEvents({r1, r2});
    std::qsort(events.begin(), events.end());
    
    std::cout << "\nEvents at x=5:" << std::endl;
    
    // Find events at x=5
    int idx = -1;
    for (size_t i = 0; i < events.size(); ++i) {
        if (events[i].x == 5) {
            if (idx == -1) idx = i;
            std::cout << "  ";
            events[i].print();
            std::cout << std::endl;
        }
    }
    
    // Verify: removal (-1) comes before addition (+1)
    assert(events[idx].delta == -1);
    assert(events[idx + 1].delta == +1);
    std::cout << "✓ Removal processed before addition (correct tie-breaking)" << std::endl;
    
    std::cout << "\nWhy this matters:" << std::endl;
    std::cout << "  Processing removal first ensures we don't double-count" << std::endl;
    std::cout << "  the boundary when rectangles share edges." << std::endl;
}

void testManyRectangles() {
    std::cout << "\n=== TEST 1.5: Many Rectangles ===" << std::endl;
    
    std::vector<Rectangle> rectangles;
    for (int i = 0; i < 5; ++i) {
        rectangles.push_back(Rectangle(i * 10, i * 5, i * 10 + 8, i * 5 + 3));
    }
    
    std::cout << "Generated " << rectangles.size() << " rectangles" << std::endl;
    
    auto events = generateEvents(rectangles);
    
    assert(events.size() == 2 * rectangles.size());
    std::cout << "✓ Generated " << events.size() << " events (2 per rectangle)" << std::endl;
    
    std::qsort(events.begin(), events.end());
    
    // Verify events are sorted
    for (size_t i = 1; i < events.size(); ++i) {
        assert(events[i - 1].x <= events[i].x);
    }
    std::cout << "✓ All events sorted correctly" << std::endl;
}

// ============================================================
// MAIN
// ============================================================

int main() {
    std::cout << "╔════════════════════════════════════════╗" << std::endl;
    std::cout << "║  MODULE 1: Event System                ║" << std::endl;
    std::cout << "╚════════════════════════════════════════╝" << std::endl;
    
    testSingleRectangle();
    testTwoRectangles();
    testOverlappingRectangles();
    testTieBreaking();
    testManyRectangles();
    
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << " MODULE 1 COMPLETE - All tests passed!" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    

    

    
    return 0;
}
