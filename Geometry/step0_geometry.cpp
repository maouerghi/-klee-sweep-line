#include <iostream>
#include <vector>
#include <cassert>


// ============================================================
// STEP 0.1: Rectangle Structure
// ============================================================


struct Rectangle {
    int x1, y1;  // Bottom-left corner
    int x2, y2;  // Top-right corner
    
    Rectangle(int x1, int y1, int x2, int y2) 
        : x1(x1), y1(y1), x2(x2), y2(y2) {}
    
    bool isValid() const {
        return x1 < x2 && y1 < y2;
    }
    
    long long area() const {
        return static_cast<long long>(x2 - x1) * (y2 - y1);
    
    }

    bool overlaps(const Rectangle& other) const {
        // Rectangles DON'T overlap if:
        // - One is completely to the left of the other
        // - One is completely to the right of the other
        // - One is completely below the other
        // - One is completely above the other
        
        return !(x2 <= other.x1 ||  // this is left of other
                 other.x2 <= x1 ||  // other is left of this
                 y2 <= other.y1 ||  // this is below other
                 other.y2 <= y1);   // other is below this
    }

    
    void print() const {
        std::cout << "Rect[(" << x1 << "," << y1 << "),(" 
                  << x2 << "," << y2 << ")]";
    }
};
