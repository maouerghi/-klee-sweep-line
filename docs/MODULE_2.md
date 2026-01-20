# MODULE 2: COORDINATE COMPRESSION
---

##  What You Built

A coordinate compression system that maps sparse, large coordinates to a dense, small range - enabling efficient memory usage in the segment tree.

---

##  Theory

### The Problem

**Question**: What if y-coordinates are huge?

```
Rectangles:
  (0, 5, 100, 10000000)
  (50, 10000000, 150, 999999999)

Y-coordinates: {5, 10000000, 999999999}
```

**Can't do this**:
```cpp
int coverage[999999999];  // 4 GB of memory! 
```

**Solution**: Compress coordinates!

### Coordinate Compression

**Idea**: We only care about **relative order**, not actual values.

**Transform**:
```
Original:    {5, 10000000, 999999999}
Compressed:  {0, 1, 2}

Mapping:
  5         → 0
  10000000  → 1
  999999999 → 2
```

**Now we can**:
```cpp
int coverage[3];  // Only 12 bytes! 
```

### What We Preserve

 **Order**: 5 < 10000000 → 0 < 1  
 **Intervals**: [5, 10000000) → [0, 1)  
 **Lengths**: 10000000 - 5 = 9999995  

 **Absolute positions**: Not needed!

---

## 💻 Implementation

### CoordinateCompressor Class

```cpp
class CoordinateCompressor {
    // 1. Add coordinates
    void addCoordinate(int coord);
    
    // 2. Compress (sort + deduplicate)
    void compress();
    
    // 3. Query
    int getIndex(int coord);        // Original → Compressed
    int getCoordinate(int index);   // Compressed → Original
    int getLength(int index);       // Interval length
};
```

### Usage Pattern

```cpp
CoordinateCompressor comp;

// Step 1: Add all coordinates
comp.addCoordinate(5);
comp.addCoordinate(100);
comp.addCoordinate(1000);

// Step 2: Compress
comp.compress();

// Step 3: Query
comp.getIndex(5);     // → 0
comp.getIndex(100);   // → 1
comp.getIndex(1000);  // → 2

comp.getCoordinate(0); // → 5
comp.getCoordinate(1); // → 100

comp.getLength(0);     // → 95 (100 - 5)
comp.getLength(1);     // → 900 (1000 - 100)
```

### Algorithm Details

**Step 1: Collect coordinates**
```cpp
void addCoordinate(int coord) {
    sorted_coords.push_back(coord);
}
```

**Step 2: Sort and deduplicate**
```cpp
void compress() {
    // Sort
    std::sort(sorted_coords.begin(), sorted_coords.end());
    
    // Remove duplicates
    auto last = std::unique(sorted_coords.begin(), sorted_coords.end());
    sorted_coords.erase(last, sorted_coords.end());
    
    // Build mapping
    for (size_t i = 0; i < sorted_coords.size(); ++i) {
        coord_to_index[sorted_coords[i]] = i;
    }
}
```

**Step 3: Query mappings**
```cpp
int getIndex(int coord) const {
    return coord_to_index.at(coord);
}

int getCoordinate(int index) const {
    return sorted_coords[index];
}

int getLength(int index) const {
    return sorted_coords[index + 1] - sorted_coords[index];
}
```

---

##  Visual Example

### Example: Three Coordinates

```
Original coordinates: {5, 100, 1000}

After compression:

Index:     0      1        2
Coord:     5      100      1000
          |--95--|---900---|
           ↑      ↑        ↑
        length(0) length(1)

Mappings:
  Original → Compressed:
    5    → 0
    100  → 1
    1000 → 2
  
  Compressed → Original:
    0 → 5
    1 → 100
    2 → 1000
  
  Interval lengths:
    [0,1): 100 - 5 = 95
    [1,2): 1000 - 100 = 900
```

### Why getLength() is Critical

When calculating area, we need actual lengths:

```
Event at x=10 covers y-interval [0, 1) in compressed space

But for area calculation:
  width = some x-distance
  height = getLength(0) = 95  ← Need original scale!
  area = width × 95  ← NOT width × 1
```

---

##  Tests

### Test Coverage

| Test | Description | Key Learning |
|------|-------------|--------------|
| 1 | Basic compression | Forward/backward mapping |
| 2 | Duplicate handling | Removes duplicates |
| 3 | Unsorted input | Sorts coordinates |
| 4 | Interval lengths | getLength() works |
| 5 | Negative coords | Handles negatives |
| 6 | Query before compress | Error handling |
| 7 | Invalid coordinate | Throws exception |
| 8 | Invalid index | Bounds checking |
| 9 | Build from events | Integration test |
| 10 | Large range | Handles 10^9 |
| 11 | Clear and reuse | Can reset |
| 12 | Real example | Full pipeline |

### Running Tests

```bash
# From project root
cd klee-sweep-line

# Compile
g++ -std=c++17 -Wall -Wextra -I./include \
    -o tests/test_compressor tests/test_compressor.cpp

# Run
./tests/test_compressor
```

**Expected Output**:
```
  MODULE 2: COMPRESSION - TEST SUITE           

🔍 TEST 10: Large Coordinate Range
    Handles huge coordinate range (10^9)
    Memory: O(n) not O(MAX_COORD)!
    PASSED

... (12/12 tests pass)

 ALL TESTS PASSED! Module 2 complete

```

---

##  Checkpoint Questions

### Q1: Why do we need coordinate compression?

**Answer**: Y-coordinates can be up to 10^9. Creating an array[10^9] would use too much memory (4 GB). Compression maps to small range [0, n).

---

### Q2: What properties does compression preserve?

**Answer**: Order (5 < 100 → 0 < 1) and relative distances (intervals). Absolute positions are NOT preserved.

---

### Q3: What does getLength(i) return?

**Answer**: The length of the interval [i, i+1) in original coordinate space. For compressed coords {5, 100, 1000}, getLength(0) = 95.

---

### Q4: Why call compress() before queries?

**Answer**: compress() sorts coordinates, removes duplicates, and builds the mapping. Without it, mappings don't exist.

---

### Q5: Given coords {100, 5, 100, 1000}, what's the compressed mapping?

**Answer**: 
```
After sort & deduplicate: {5, 100, 1000}
Mapping: 5→0, 100→1, 1000→2
```

---

##  Integration with Other Modules

### How it connects:

**Module 1 (Events)** → **Module 2 (Compression)** → **Module 3 (Segment Tree)**

```cpp
// Module 1: Generate events
auto events = generateAndSortEvents(rectangles);

// Module 2: Compress y-coordinates
auto comp = buildCompressorFromEvents(events);

// Module 3: Use compressed indices in segment tree
SegmentTree tree(comp.size());  // Size based on compression
```

### Why this order?

1. **Events** give us all y-coordinates
2. **Compression** maps them to small range
3. **Segment tree** uses compressed indices

---

##  Complexity Analysis

| Operation | Time | Space |
|-----------|------|-------|
| addCoordinate() | O(1) | O(n) |
| compress() | O(n log n) | O(n) |
| getIndex() | O(log n)* | O(1) |
| getCoordinate() | O(1) | O(1) |
| getLength() | O(1) | O(1) |

*Using map lookup. Can be O(1) with preprocessing.

**Total space**: O(n) instead of O(MAX_COORD) 

---

##  Key Takeaways

1. **Sparse → Dense**: Map large ranges to small indices
2. **Order matters**: Sorting preserves relationships
3. **Duplicates removed**: Each coordinate appears once
4. **Lengths preserved**: Original scale for area calculation
5. **Memory efficient**: O(n) instead of O(10^9)

---

