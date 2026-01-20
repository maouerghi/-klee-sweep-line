# MODULE 0: GEOMETRY FOUNDATIONS



##  What is Built

A robust `Rectangle` structure that serves as the foundation for the sweep line algorithm.


##  Theory

### Rectangle Representation

```
Coordinate System:
  (x2,y2) ────┐
     │        │
     │  Rect  │
     │        │
  (x1,y1) ────┘
```

**Key Properties:**
- `(x1, y1)` = bottom-left corner
- `(x2, y2)` = top-right corner
- **Invariant**: `x1 < x2` AND `y1 < y2`

### Why Strict Inequality?

**Question**: Why `x1 < x2` and not `x1 <= x2`?

**Answer**: To exclude degenerate cases:
- **Point**: `x1 == x2 && y1 == y2` → zero area, no value
- **Line**: `x1 == x2 || y1 == y2` → zero area, complicates algorithm
- **Valid Rectangle**: `x1 < x2 && y1 < y2` → positive area, clean

### Integer Overflow Problem

**Problem**:
```cpp
int area = (x2 - x1) * (y2 - y1);  // WRONG!
```

If coordinates are up to 10^9:
- Width × Height = 10^9 × 10^9 = 10^18
- `int` max ≈ 2 × 10^9
- **Result**: Overflow! Wrong answer!

**Solution**:
```cpp
long long area = static_cast<long long>(x2 - x1) * (y2 - y1);  // CORRECT!
```

- Cast to `long long` BEFORE multiplication
- `long long` max ≈ 9 × 10^18
- Safe for all valid inputs

---

##  Implementation

### Rectangle Structure

```cpp
struct Rectangle {
    int x1, y1;  // Bottom-left
    int x2, y2;  // Top-right
    
    // Constructor with validation
    Rectangle(int x1, int y1, int x2, int y2);
    
    // Check validity
    bool isValid() const;
    
    // Calculate area (overflow-safe)
    long long area() const;
    
    // Dimensions
    int width() const;
    int height() const;
    
    // Overlap detection
    bool overlaps(const Rectangle& other) const;
    
    // Utilities
    void print() const;
    bool operator==(const Rectangle& other) const;
};
```

### Overlap Detection Algorithm

**Question**: When do two rectangles overlap?

**Answer**: When they share **interior points** (not just edges).

**Non-overlapping cases** (any of these):
1. `this.x2 <= other.x1` → this is completely left
2. `other.x2 <= this.x1` → other is completely left  
3. `this.y2 <= other.y1` → this is completely below
4. `other.y2 <= this.y1` → other is completely below

**Overlap** = NOT non-overlapping:
```cpp
bool overlaps(const Rectangle& other) const {
    return !(x2 <= other.x1 || other.x2 <= x1 ||
             y2 <= other.y1 || other.y2 <= y1);
}
```

### Edge Cases Handled

 **Adjacent Rectangles**: Share edge → NO overlap
```
[Rect1][Rect2]  → overlaps() returns false
```

 **Corner Touching**: Share only corner → NO overlap
```
[Rect1]
       [Rect2]  → overlaps() returns false
```

 **Containment**: One inside other → YES overlap
```
[   Rect1   ]
  [Rect2]       → overlaps() returns true
```

---

##  Tests

### Test Coverage

| Test | Description | Purpose |
|------|-------------|---------|
| 1 | Basic creation | Verify constructor works |
| 2 | Area calculation | Test area formula |
| 3 | Large coordinates | Prevent overflow |
| 4 | Invalid detection | Reject degenerate cases |
| 5 | Dimensions | Width and height correct |
| 6 | Overlap - clear | Basic overlap logic |
| 7 | Overlap - edges | Edge case handling |
| 8 | Overlap - containment | Inclusion cases |
| 9 | Equality | Comparison operator |
| 10 | Negative coords | Handle negative values |

### Running Tests

```bash
# From project root
cd klee-sweep-line

# Compile
g++ -std=c++17 -Wall -Wextra -I./include -o tests/test_geometry tests/test_geometry.cpp

# Run
./tests/test_geometry
```

**Expected Output**:
```
      MODULE 0: GEOMETRY - TEST SUITE          


 TEST 1: Basic Rectangle Creation
    PASSED

... (10 tests)

TEST SUMMARY
Tests passed: 10 / 10

 ALL TESTS PASSED! Module 0 complete!
  Ready for Module 1 (Events)
```

---

##  Checkpoint Questions

Before moving to Module 1, answer these:

### Q1: Why use strict inequality (`x1 < x2`) instead of `x1 <= x2`?

**Answer**: To exclude degenerate rectangles (points, lines) that have zero area and complicate the algorithm.

---

### Q2: Why cast to `long long` in area calculation?


**Answer**: To prevent integer overflow. Area can be up to 10^18, which exceeds int's ~2×10^9 limit.

---

### Q3: Do two rectangles sharing only an edge count as overlapping?


**Answer**: No. Overlap requires sharing interior points, not just boundaries.


### Q5: What happens if you try: `Rectangle(10, 10, 0, 0)`?

**Correct Answer**: Throws `std::invalid_argument` exception because coordinates are inverted (x1 >= x2, y1 >= y2).

---

##  Connection to Technion Tutorial

From Tutorial Page 32 "Area of union of Rectangles":

> **Problem**: What is the total area covered by a set of rectangles?

Our Rectangle structure provides:
-  Valid rectangle representation
-  Area calculation
-  Foundation for next modules


---

##  Complexity Analysis

| Operation | Time Complexity | Space Complexity |
|-----------|----------------|------------------|
| Construction | O(1) | O(1) |
| isValid() | O(1) | O(1) |
| area() | O(1) | O(1) |
| overlaps() | O(1) | O(1) |

**All operations are constant time!** 

---

##  Key Takeaways

1. **Validation is crucial** - Check inputs early
2. **Overflow prevention** - Use appropriate data types
3. **Edge cases matter** - Adjacent vs overlapping
4. **Documentation helps** - Comments explain "why"
5. **Test thoroughly** - 10 tests catch many bugs

---



