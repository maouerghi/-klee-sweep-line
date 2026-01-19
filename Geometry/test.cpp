#include <iostream>
#include <vector>
#include <cassert>


// ============================================================
// STEP 0.2: Test Suite for Module 0
// ============================================================

void testRectangleBasics() {
    std::cout << "\n=== TEST 0.1: Rectangle Creation ===" << std::endl;
    
    Rectangle r1(0, 0, 10, 10);
    assert(r1.isValid());
    assert(r1.area() == 100);
    std::cout << "✓ Valid rectangle created with correct area" << std::endl;
    
    Rectangle r2(5, 5, 5, 5);  // Point
    assert(!r2.isValid());
    std::cout << "✓ Point detected as invalid" << std::endl;
    
    Rectangle r3(10, 0, 0, 10);  // Inverted
    assert(!r3.isValid());
    std::cout << " Inverted rectangle detected" << std::endl;
}

void testRectangleOverlap() {
    std::cout << "\n=== TEST 0.2: Rectangle Overlap ===" << std::endl;
    
    // Test 1: Clear overlap
    Rectangle r1(0, 0, 10, 10);
    Rectangle r2(5, 5, 15, 15);
    assert(r1.overlaps(r2));
    assert(r2.overlaps(r1));  // Symmetric
    std::cout << " Detects overlapping rectangles" << std::endl;
    
    // Test 2: Disjoint
    Rectangle r3(0, 0, 5, 5);
    Rectangle r4(10, 10, 15, 15);
    assert(!r3.overlaps(r4));
    std::cout << "✓ Detects disjoint rectangles" << std::endl;
    
    // Test 3: Adjacent (share edge, no overlap)
    Rectangle r5(0, 0, 5, 10);
    Rectangle r6(5, 0, 10, 10);
    assert(!r5.overlaps(r6));
    std::cout << " Adjacent rectangles not counted as overlapping" << std::endl;
    
    // Test 4: One contained in another
    Rectangle r7(0, 0, 20, 20);
    Rectangle r8(5, 5, 10, 10);
    assert(r7.overlaps(r8));
    std::cout << " Detects containment as overlap" << std::endl;
}

void testEdgeCases() {
    std::cout << "\n=== TEST 0.3: Edge Cases ===" << std::endl;
    
    // Very large coordinates
    Rectangle r1(0, 0, 100000, 100000);
    long long area = r1.area();
    assert(area == 10000000000LL);  // Would overflow int!
    std::cout << " Handles large coordinates (no overflow)" << std::endl;
    
    // Thin rectangles
    Rectangle r2(0, 0, 100, 1);
    assert(r2.isValid());
    assert(r2.area() == 100);
    std::cout << " Handles thin rectangles" << std::endl;
}

// ============================================================
// STEP 0.3: Main Testing Function
// ============================================================

int main() {
    std::cout << "  MODULE 0: Geometry Foundations" << std::endl;
   
    
    testRectangleBasics();
    testRectangleOverlap();
    testEdgeCases();
    
    std::cout << "\n" << std::string(50, '=') << std::endl;
    std::cout << "✅ MODULE 0 COMPLETE - All tests passed!" << std::endl;
    std::cout << std::string(50, '=') << std::endl;
    
    return 0;
}
