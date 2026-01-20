# MODULE 3: SEGMENT TREE

---

##  What is Built

A specialized segment tree that:
1. Tracks coverage counts for y-intervals
2. Computes total covered length in O(1)
3. Handles range updates in O(log n)
4. Works with compressed coordinates

---

##  Theory

### The Problem

At each x-coordinate during the sweep, we need to answer:

**"What is the total y-length currently covered?"**

```
Active rectangles at x=5:
  R1 covers [0, 10)
  R2 covers [5, 15)
  
Union: [0, 15)
Total covered length: 15  ← Need this fast!
```

**Naïve approach**: Recompute union each time → O(n²)  
**better approach**: Segment tree → O(log n) updates, O(1) query! 

### Why Segment Tree?

**Operations needed**:
1. **Update**: Add/remove rectangle coverage on interval [y1, y2)
2. **Query**: Get total covered length

**Segment tree provides**:
- Updates: O(log n)
- Queries: O(1)  
- Total: O(n log n) for entire algorithm 

---

##  Implementation

### Core Idea

Each node stores:
```cpp
int count;  // How many rectangles COMPLETELY cover this interval
int total;  // Total covered length (in original coordinates)
```

### Key Algorithm: pushUp()

**This is the magic!**

```cpp
void pushUp(int node, int start, int end) {
    if (count[node] > 0) {
        // Completely covered
        total[node] = coord[end+1] - coord[start];
    } else if (start == end) {
        // Leaf with no coverage
        total[node] = 0;
    } else {
        // Partially covered - sum children
        total[node] = total[left_child] + total[right_child];
    }
}
```

**Why it works**:
- **count > 0**: Entire interval covered → use full length
- **count == 0**: Not fully covered → aggregate children

### Visual Example

```
Compressed coords: {0, 5, 10, 15}
Intervals: [0,1)=[0,5), [1,2)=[5,10), [2,3)=[10,15)

Tree structure:
           [0,2]
          /     \
      [0,1]     [2,2]
     /    \
  [0,0]  [1,1]

Update(1, 3, +1):  Cover [5, 15)

Effects:
  Node [1,1]: count=1, total=5  (covers [5,10))
  Node [2,2]: count=1, total=5  (covers [10,15))
  Node [0,1]: count=0, total=5  (child [1,1])
  Node [0,2]: count=0, total=10 (children: 5+5)
  
query() = total[root] = 10 
```

---

##  Detailed Walkthrough

### Example: Two Overlapping Rectangles

```
Rectangle 1: (0, 0, 10, 10)
Rectangle 2: (5, 5, 15, 15)

Y-coordinates: {0, 5, 10, 15}
Compressed indices: 0, 1, 2, 3
Intervals: [0,1)=[0,5), [1,2)=[5,10), [2,3)=[10,15)
```

**Event 1**: x=0, add R1 coverage [0,10) → compressed [0,2)
```
update(0, 2, +1)
  Covers [0,1) and [1,2)
  total = 5 + 5 = 10
```

**Event 2**: x=5, add R2 coverage [5,15) → compressed [1,3)
```
update(1, 3, +1)
  [1,2): count=2 now
  [2,3): count=1
  total = 5 + 5 + 5 = 15  (union of [0,15))
```

**Event 3**: x=10, remove R1 coverage [0,10)
```
update(0, 2, -1)
  [0,1): count=0, [1,2): count=1, [2,3): count=1
  total = 0 + 5 + 5 = 10  (only [5,15) remains)
```

**Event 4**: x=15, remove R2 coverage [5,15)
```
update(1, 3, -1)
  All counts = 0
  total = 0
```

---

##  Tests

### Test Coverage

| Test | Description | Key Insight |
|------|-------------|-------------|
| 1 | Single interval | Basic add/remove |
| 2 | Multiple intervals | Aggregation works |
| 3 | Overlapping | Union computed correctly |
| 4 | Complete overlap | Containment handled |
| 5 | Non-overlapping | Disjoint intervals sum |
| 6 | Real events | Full pipeline |
| 7 | Large coordinates | Handles 10^9 |
| 8 | Stress test | Many updates |
| 9 | Edge case | Single point |
| 10 | **Area simulation** | **Full algorithm preview!** |

### Test 10 is Special!

This test simulates the complete sweep line algorithm:

```cpp
// For each event:
int dx = e.x - prev_x;
int height = tree.query();  ← Segment tree!
area += dx * height;

// Update tree
tree.update(...);
```

**Result**: Correctly computes union area = 175! 🎉

### Running Tests

```bash
cd klee-sweep-line

g++ -std=c++17 -Wall -Wextra -I./include \
    -o tests/test_segment_tree tests/test_segment_tree.cpp

./tests/test_segment_tree
```

**Expected**:
```
 TEST 10: Union Area Simulation
   Simulating sweep:
     [0,5) × 10 = 50
     [5,10) × 15 = 75
     [10,15) × 10 = 50
   Total area = 175
    Computed union area correctly: 175
    PASSED

 ALL TESTS PASSED! Module 3 CONQUERED!
 You've mastered the hardest part!
```

---

##  Checkpoint Questions

### Q1: What does count[node] represent?

**Correct Answer**: The number of rectangles that **completely** cover the interval represented by this node.

---

### Q2: When count[node] > 0, what is total[node]?


**Answer**: The entire length of the interval in original coordinates, because the interval is completely covered.

---

### Q3: When count[node] == 0, how is total[node] computed?

**Correct Answer**: Sum of children's totals (for non-leaf nodes) or 0 (for leaf nodes).

---

### Q4: Why do we need the compressor reference?


**Answer**: To convert compressed indices to original coordinates when calculating interval lengths.

---

### Q5: What's the time complexity of query()?

**Answer**: O(1) - we just read total[root]

---

##  How Everything Connects

```
Module 0 (Geometry)
  ↓ Rectangles
Module 1 (Events)
  ↓ Events with y-coordinates
Module 2 (Compression)
  ↓ Compressed indices
Module 3 (Segment Tree) 
  ↓ Coverage tracking
Module 4 (Integration)
  → Complete area calculation!
```

---

##  Complexity Analysis

| Operation | Time | Why |
|-----------|------|-----|
| Constructor | O(n) | Build tree |
| update(l, r, delta) | O(log n) | Tree traversal |
| query() | O(1) | Read root |
| **Per event** | **O(log n)** | One update |
| **Total algorithm** | **O(n log n)** | n events × log n |

**This is optimal!** Can't do better than O(n log n). 🏆

---

##  Key Takeaways

1. **Coverage counter trick**: count[node] tracks complete coverage
2. **Two-case pushUp**: count > 0 vs count == 0
3. **Original coordinates**: Always use for lengths
4. **O(1) queries**: Total at root, updated on every change
5. **Compressed indices**: Essential for O(n) space

---

##  Common Pitfalls 

 **Forgetting to convert to original coordinates**
```cpp
// WRONG:
total = end - start;  // Compressed length!

// CORRECT:
total = coord[end] - coord[start];  // Original length!
```

 **Not handling count properly**
```cpp
// WRONG:
if (count > 1) ...  // Only checking > 1

// CORRECT:
if (count > 0) ...  // Any coverage counts!
```
 **Using half-open intervals inconsistently**
```cpp
// Our convention:
update(l, r, delta)  // Updates [l, r) - half-open!
```

---






