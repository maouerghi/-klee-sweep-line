###  Module 0 Checkpoint

Before moving to Module 1, ensure you can answer:

1. **Q**: Why is `x1 < x2` required (not `x1 <= x2`)?
   **A**: To exclude degenerate rectangles (lines or points)

2. **Q**: Why cast to `long long` in area calculation?
   **A**: Two `int` values multiplied can overflow; cast prevents this

3. **Q**: Do adjacent rectangles (sharing an edge) count as overlapping?
   **A**: No, they must share interior points, not just boundaries

4. **Q**: What happens if you create Rectangle(10, 0, 0, 10)?
   **A**: isValid() returns false; coordinates are inverted

5. **Q**: Why is the overlaps() check symmetric?
   **A**: If A overlaps B, then B overlaps A (commutative property)
