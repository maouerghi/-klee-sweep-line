# MODULE 5: VISUALIZATION


---

##  What This Module Does

Creates **beautiful, interactive visualizations** of the sweep line algorithm in action

-  Animated sweep line moving left to right
-  Real-time area calculation
-  Color-coded rectangles
-  Step-by-step controls
-  Area accumulation graph

---

##  Installation

### Requirements

```bash
pip install matplotlib numpy
```

### Files

1. **`visualizer.py`** - Animated visualization (auto-play)
2. **`interactive_viz.py`** - Interactive with controls

---

### Option 1: Animated Version

```bash
python visualizer.py
```

**Features**:
- Auto-plays through all steps
- 2 seconds per frame
- Shows final result

**Example Output**:
```
==========================================
KLEE'S MEASURE PROBLEM - VISUALIZATION
==========================================

Rectangles: 2
  R1: Rectangle[(0,0),(10,10)] - Area: 100
  R2: Rectangle[(5,5),(15,15)] - Area: 100

Starting visualization...
```

### Option 2: Interactive Version

```bash
python interactive_viz.py
```

**Features**:
- Step forward/backward
- Play/Pause
- Reset
- Area graph
- Event list

**Controls**:
- **Next**: Advance one step
- **Previous**: Go back one step
- **Play**: Auto-play mode
- **Reset**: Start over

---

##  Examples

### Example 1: Two Overlapping Rectangles

```python
rectangles = [
    Rectangle(0, 0, 10, 10),
    Rectangle(5, 5, 15, 15)
]

viz = SweepLineVisualizer(rectangles)
viz.animate()
```

**Shows**:
- R1 enters at x=0
- R2 enters at x=5 (overlap begins)
- R1 exits at x=10
- R2 exits at x=15
- **Final area: 175**

### Example 2: Three Adjacent Rectangles

```python
rectangles = [
    Rectangle(0, 0, 10, 10),
    Rectangle(5, 0, 15, 10),
    Rectangle(10, 0, 20, 10)
]

viz = SweepLineVisualizer(rectangles)
viz.animate()
```

**Shows**:
- Formation of continuous strip
- **Final area: 200**

---

##  What You See

### Main View

```
┌─────────────────────────────────────┐
│                                     │
│  [R1]     [R2]                      │
│    └───────┘                        │
│       ↑                             │
│   Sweep Line                        │
│                                     │
└─────────────────────────────────────┘
```

**Features**:
- Color-coded rectangles
- Red dashed sweep line
- Yellow highlight for current area
- Grid for precision

### Info Panel

```
SWEEP LINE ALGORITHM - Step 2/4

Current Event:
  Position: x = 5
  Y-interval: [5, 15)
  Type: ENTER (+1)

Area Calculation:
  Width: 5 - 0 = 5
  Height: 10
  Contribution: 5 × 10 = 50

Running Total:
  Total Area: 50

Coverage After Update:
  Current Height: 15
```

### Area Graph (Interactive Only)

```
Area
  ↑
  │     ╱─────
  │    ╱
  │   ╱
  │  ╱
  └──────────→ Step
```

Shows area accumulation over time!

---

## 🔧 Customization

### Change Animation Speed

```python
viz.animate(interval=1000)  # 1 second per frame
viz.animate(interval=3000)  # 3 seconds per frame
```

### Save Animation

```python
viz.animate(save_path="algorithm.gif")
```

### Custom Rectangles

```python
rectangles = [
    Rectangle(x1, y1, x2, y2),
    Rectangle(x1, y1, x2, y2),
    # ... more rectangles
]

viz = SweepLineVisualizer(rectangles)
viz.animate()
```

---

##  Code Structure

### Class Hierarchy

```
SweepLineVisualizer
├── _generate_events()      # Create events from rectangles
├── _build_compressor()     # Build coordinate compressor
├── _draw_rectangles()      # Draw all rectangles
├── _draw_sweep_line()      # Draw vertical line
├── animate_frame()         # Animate one step
└── animate()               # Run full animation

InteractiveSweepLine
├── All of above, plus:
├── next_step()             # Manual step forward
├── previous_step()         # Manual step backward
├── toggle_play()           # Play/pause
├── reset()                 # Reset to start
└── draw()                  # Redraw current state
```

---

##  Visual Features

### Color Coding

- **Rectangles**: Different colors (Set3 colormap)
- **Sweep Line**: Red dashed line
- **Area Contribution**: Yellow highlight
- **Completed**: Green overlay

### Panels

1. **Main Plot** (left, large)
   - Shows all rectangles
   - Sweep line position
   - Current area contribution

2. **Info Panel** (top right)
   - Current event details
   - Area calculation
   - Running total

3. **Event List** (middle right)
   - All events
   - Current position marked
   - Processed events starred

4. **Area Graph** (bottom right)
   - Area vs. step
   - Shows accumulation

---

##  Testing

### Test Different Scenarios

```python
# Single rectangle
viz = SweepLineVisualizer([Rectangle(0, 0, 10, 10)])

# Disjoint
viz = SweepLineVisualizer([
    Rectangle(0, 0, 5, 5),
    Rectangle(10, 10, 15, 15)
])

# Complete overlap
viz = SweepLineVisualizer([
    Rectangle(0, 0, 20, 20),
    Rectangle(5, 5, 10, 10)
])

# Many rectangles
rectangles = [Rectangle(i*5, i*5, i*5+10, i*5+10) for i in range(5)]
viz = SweepLineVisualizer(rectangles)
```

---


### Save Animation as GIF

```python
viz = SweepLineVisualizer(rectangles)
viz.animate(save_path="sweep_line.gif")
```

### Customize Colors

```python
# In visualizer.py, modify:
colors = plt.cm.Viridis(np.linspace(0, 1, len(rectangles)))
# Or: plt.cm.Pastel1, plt.cm.Dark2, etc.
```

### Add Labels

```python
# In _draw_rectangles():
ax.text(rect.x1, rect.y2, f'R{i+1}', 
        fontsize=12, fontweight='bold')
```







