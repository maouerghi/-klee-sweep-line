# MODULE 1: EVENT SYSTEM

---

##  What is Built

An event system that transforms rectangles into sweep line events, enabling the O(n log n) algorithm.

---

##  Theory

### The Sweep Line Paradigm

From Technion :

> **Order**: left to right  
> **Events**: begin and end of a rectangle  
> **Status**: active rectangles

**Key Insight**: Instead of checking all O(n²) rectangle pairs, we process rectangles as the sweep line moves left-to-right!

### What is an Event?

An **event** marks an x-coordinate where something changes:

```
Rectangle (0, 0, 10, 10):

    x=0                    x=10
     ↓                      ↓
  10 ├────────────────────┤
     │    Rectangle       │
   0 ├────────────────────┤
   
  Event 1:              Event 2:
  x=0, y=[0,10)        x=10, y=[0,10)
  delta=+1             delta=-1
  (ENTER)              (EXIT)
```

### Event Structure

```cpp
struct Event {
    int x;        // Where event occurs
    int y1, y2;   // Y-interval affected [y1, y2)
    int delta;    // +1 (enter) or -1 (exit)
};
```

### Why Delta?

**Delta = +1**: Sweep line **enters** rectangle (left edge)
- Add this rectangle to "active set"
- Increase coverage

**Delta = -1**: Sweep line **exits** rectangle (right edge)
- Remove this rectangle from "active set"
- Decrease coverage

**Between events**: Active set doesn't change!
- Same rectangles intersect sweep line
- Same y-coverage
- Easy to calculate area contribution

---

##  Implementation

### Event Generation

**For each rectangle**:
```cpp
// Left edge (entering)
Event(rect.x1, rect.y1, rect.y2, +1)

// Right edge (leaving)
Event(rect.x2, rect.y1, rect.y2, -1)
```

**Result**: 2n events for n rectangles

**Time**: O(n)

### Event Sorting

**Primary rule**: Sort by x-coordinate (left to right)

```cpp
bool operator<(const Event& other) const {
    if (x != other.x) {
        return x < other.x;  // Left to right
    }
    // Tie-breaking...
}
```

**Time**: O(n log n)

### Tie-Breaking Rule

**Problem**: What if two events have same x-coordinate?

```
Rectangle 1: (0, 0, 5, 10)   → Right edge at x=5
Rectangle 2: (5, 0, 10, 10)  → Left edge at x=5

         [Rect1][Rect2]
                ↑ same x!
```

**Solution**: Process **removals (-1) before additions (+1)**

```cpp
return delta < other.delta;  // -1 < +1
```

**Why?** Prevents double-counting the shared edge!

1. Remove Rect1 (delta = -1)
2. Then add Rect2 (delta = +1)
3. No overlap at boundary

---

##  Tests

### Test Coverage

| Test | Description | Key Learning |
|------|-------------|--------------|
| 1 | Event creation | Basic structure works |
| 2 | Single rectangle | Generates 2 events |
| 3 | Multiple rectangles | 2n events total |
| 4 | Sorting by x | Left-to-right order |
| 5 | Tie-breaking | Removals before additions |
| 6 | Overlapping rects | Correct event order |
| 7 | Comparison operator | Sorting logic |
| 8 | Validation | Invalid event detection |
| 9 | Stress test | 100 rectangles work |
| 10 | Equality | Comparison correctness |

### Running Tests

```bash
# From project root
cd klee-sweep-line

# Compile
g++ -std=c++17 -Wall -Wextra -I./include \
    -o tests/test_event tests/test_event.cpp

# Run
./tests/test_event
```

**Expected Output**:
```
       MODULE 1: EVENTS - TEST SUITE         


 TEST 5: Tie-Breaking: Removals Before Additions
   Events at x=5:
     Event[x=5, y=[0,10), delta=-1]
     Event[x=5, y=[0,10), delta=+1]
    Removal (-1) processed before addition (+1)
    Prevents double-counting shared edge
    PASSED

... (10 tests pass)

 ALL TESTS PASSED! Module 1 complete!
  Ready for Module 2 (Coordinate Compression)
```

---

##  Checkpoint Questions

### Q1: How many events does a rectangle generate?


**Answer**: Exactly 2 - one for the left edge (+1) and one for the right edge (-1).

---

### Q2: Why sort events by x-coordinate?

**Answer**: Because the sweep line moves left-to-right. We process events in the order we encounter them.

---

### Q3: Why process removals (-1) before additions (+1) at the same x?

**Answer**: To avoid double-counting when rectangles share a vertical edge. Remove the old before adding the new.

---

### Q4: What does delta represent?

**Answer**: 
- delta = +1: Sweep line enters rectangle (add to active set)
- delta = -1: Sweep line exits rectangle (remove from active set)

---

### Q5: Draw the events for Rectangle(0, 0, 10, 5)

```

**Correct Answer**:
```
Event 1: x=0, y=[0,5), delta=+1   (left edge)
Event 2: x=10, y=[0,5), delta=-1  (right edge)
```

---

##  Visual Example

### Example: Two Overlapping Rectangles

```
Rectangles:
  R1: (0, 0, 10, 10)
  R2: (5, 5, 15, 15)

Events (sorted):
  1. Event(x=0, y=[0,10), δ=+1)   → R1 enters
  2. Event(x=5, y=[5,15), δ=+1)   → R2 enters
  3. Event(x=10, y=[0,10), δ=-1)  → R1 exits
  4. Event(x=15, y=[5,15), δ=-1)  → R2 exits

Sweep line progression:
    
 15 ┤        ┌─────────┐
    │        │   R2    │
 10 ┤  ┌─────┼─────┐   │
    │  │  R1 │/////│   │  ← Overlap region
  5 ┤  │     └─────┼───┘
    │  │           │
  0 ┤  └───────────┘
    └──┴─────┴─────┴───┴──→ x
       0     5    10  15

At x=0:  R1 active
At x=5:  R1, R2 active (overlap begins)
At x=10: R2 active (overlap ends)
At x=15: Nothing active
```

---

##Connection to Technion Tutorial



> **Events**: begin and end of a rectangle  
> **Order**: scan from left to right

Our implementation:
-  Events mark rectangle boundaries
-  Sorted left-to-right
-  Delta encodes begin (+1) vs end (-1)
-  Ready for next step (maintaining "active rectangles")

**Next (Module 2)**: Coordinate Compression
- Problem: Y-coordinates can be huge (10^9)
- Solution: Map to small range [0, n)

---

##Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| Generate events | O(n) | O(n) |
| Sort events | O(n log n) | O(1) |
| **Total so far** | **O(n log n)** | **O(n)** |

Where n = number of rectangles

---

## Key Takeaways

1. **Events = Rectangle edges** - 2 per rectangle
2. **Delta encodes type** - +1 (enter) vs -1 (exit)
3. **Sorting is critical** - Left-to-right processing
4. **Tie-breaking matters** - Prevents double-counting
5. **Between events** - Active set stable → easy area calculation

---
