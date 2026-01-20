"""
MODULE 5: VISUALIZATION - BONUS MODULE
======================================

Python visualization of the sweep line algorithm
Shows the algorithm executing step-by-step with animations!

Requirements:
    pip install matplotlib numpy

Usage:
    python visualizer.py
"""

import matplotlib.pyplot as plt
import matplotlib.patches as patches
from matplotlib.animation import FuncAnimation
import numpy as np
from typing import List, Tuple

class Rectangle:
    """Rectangle class matching C++ implementation"""
    def __init__(self, x1: int, y1: int, x2: int, y2: int):
        self.x1 = x1
        self.y1 = y1
        self.x2 = x2
        self.y2 = y2
    
    def area(self) -> int:
        return (self.x2 - self.x1) * (self.y2 - self.y1)
    
    def __repr__(self):
        return f"Rectangle[({self.x1},{self.y1}),({self.x2},{self.y2})]"

class Event:
    """Event class matching C++ implementation"""
    def __init__(self, x: int, y1: int, y2: int, delta: int):
        self.x = x
        self.y1 = y1
        self.y2 = y2
        self.delta = delta
    
    def __lt__(self, other):
        if self.x != other.x:
            return self.x < other.x
        return self.delta < other.delta
    
    def __repr__(self):
        d = "+1" if self.delta > 0 else "-1"
        return f"Event[x={self.x}, y=[{self.y1},{self.y2}), δ={d}]"

class CoordinateCompressor:
    """Coordinate compressor matching C++ implementation"""
    def __init__(self):
        self.coords = []
        self.coord_to_index = {}
    
    def add_coordinate(self, coord: int):
        self.coords.append(coord)
    
    def compress(self):
        self.coords = sorted(set(self.coords))
        self.coord_to_index = {c: i for i, c in enumerate(self.coords)}
    
    def get_index(self, coord: int) -> int:
        return self.coord_to_index[coord]
    
    def get_coordinate(self, index: int) -> int:
        return self.coords[index]
    
    def get_length(self, index: int) -> int:
        return self.coords[index + 1] - self.coords[index]
    
    def size(self) -> int:
        return len(self.coords)

class SegmentTree:
    """Simplified segment tree for visualization"""
    def __init__(self, compressor: CoordinateCompressor):
        self.comp = compressor
        self.n = compressor.size() - 1
        self.count = [0] * (4 * self.n)
        self.total = [0] * (4 * self.n)
    
    def _push_up(self, node: int, start: int, end: int):
        if self.count[node] > 0:
            self.total[node] = self.comp.get_coordinate(end + 1) - self.comp.get_coordinate(start)
        elif start == end:
            self.total[node] = 0
        else:
            self.total[node] = self.total[2 * node] + self.total[2 * node + 1]
    
    def _update(self, node: int, start: int, end: int, l: int, r: int, delta: int):
        if r < start or end < l:
            return
        
        if l <= start and end <= r:
            self.count[node] += delta
            self._push_up(node, start, end)
            return
        
        mid = (start + end) // 2
        self._update(2 * node, start, mid, l, r, delta)
        self._update(2 * node + 1, mid + 1, end, l, r, delta)
        self._push_up(node, start, end)
    
    def update(self, l: int, r: int, delta: int):
        if self.n == 0 or l >= r:
            return
        self._update(1, 0, self.n - 1, l, r - 1, delta)
    
    def query(self) -> int:
        if self.n == 0:
            return 0
        return self.total[1]

class SweepLineVisualizer:
    """Main visualization class"""
    
    def __init__(self, rectangles: List[Rectangle]):
        self.rectangles = rectangles
        self.events = self._generate_events()
        self.comp = self._build_compressor()
        self.tree = SegmentTree(self.comp)
        
        # Visualization state
        self.current_event_idx = 0
        self.total_area = 0
        self.prev_x = self.events[0].x if self.events else 0
        self.area_contributions = []
        
        # Set up plot
        self.fig, (self.ax_main, self.ax_info) = plt.subplots(1, 2, figsize=(16, 8))
        self.fig.suptitle('Klee\'s Measure Problem - Sweep Line Algorithm', fontsize=16, fontweight='bold')
        
    def _generate_events(self) -> List[Event]:
        events = []
        for rect in self.rectangles:
            events.append(Event(rect.x1, rect.y1, rect.y2, +1))
            events.append(Event(rect.x2, rect.y1, rect.y2, -1))
        return sorted(events)
    
    def _build_compressor(self) -> CoordinateCompressor:
        comp = CoordinateCompressor()
        for event in self.events:
            comp.add_coordinate(event.y1)
            comp.add_coordinate(event.y2)
        comp.compress()
        return comp
    
    def _get_plot_bounds(self):
        """Calculate plot bounds"""
        all_x = [r.x1 for r in self.rectangles] + [r.x2 for r in self.rectangles]
        all_y = [r.y1 for r in self.rectangles] + [r.y2 for r in self.rectangles]
        
        x_min, x_max = min(all_x), max(all_x)
        y_min, y_max = min(all_y), max(all_y)
        
        margin_x = (x_max - x_min) * 0.1
        margin_y = (y_max - y_min) * 0.1
        
        return (x_min - margin_x, x_max + margin_x, 
                y_min - margin_y, y_max + margin_y)
    
    def _draw_rectangles(self, ax, alpha=0.3):
        """Draw all rectangles"""
        colors = plt.cm.Set3(np.linspace(0, 1, len(self.rectangles)))
        
        for i, rect in enumerate(self.rectangles):
            width = rect.x2 - rect.x1
            height = rect.y2 - rect.y1
            
            rect_patch = patches.Rectangle(
                (rect.x1, rect.y1), width, height,
                linewidth=2, edgecolor=colors[i], facecolor=colors[i],
                alpha=alpha, label=f'R{i+1}'
            )
            ax.add_patch(rect_patch)
    
    def _draw_sweep_line(self, ax, x_pos):
        """Draw the vertical sweep line"""
        bounds = self._get_plot_bounds()
        ax.axvline(x=x_pos, color='red', linewidth=3, linestyle='--', 
                   label='Sweep Line', alpha=0.8, zorder=100)
    
    def _draw_covered_intervals(self, ax, x_pos):
        """Draw currently covered y-intervals"""
        # This is a simplified visualization
        # In reality, we'd need to track exact coverage
        pass
    
    def animate_frame(self, frame):
        """Animate one frame"""
        self.ax_main.clear()
        self.ax_info.clear()
        
        # Set up main axis
        bounds = self._get_plot_bounds()
        self.ax_main.set_xlim(bounds[0], bounds[1])
        self.ax_main.set_ylim(bounds[2], bounds[3])
        self.ax_main.set_xlabel('X', fontsize=12)
        self.ax_main.set_ylabel('Y', fontsize=12)
        self.ax_main.grid(True, alpha=0.3)
        self.ax_main.set_aspect('equal')
        
        # Draw rectangles
        self._draw_rectangles(self.ax_main, alpha=0.3)
        
        if frame < len(self.events):
            event = self.events[frame]
            
            # Calculate area contribution
            width = event.x - self.prev_x
            height = self.tree.query()
            area_contrib = width * height
            self.total_area += area_contrib
            
            if area_contrib > 0:
                self.area_contributions.append({
                    'x1': self.prev_x,
                    'x2': event.x,
                    'height': height,
                    'area': area_contrib
                })
            
            # Draw sweep line
            self._draw_sweep_line(self.ax_main, event.x)
            
            # Highlight active region
            if width > 0 and height > 0:
                active_rect = patches.Rectangle(
                    (self.prev_x, 0), width, height,
                    linewidth=0, facecolor='yellow', alpha=0.5,
                    label='Area Contribution'
                )
                self.ax_main.add_patch(active_rect)
            
            # Update segment tree
            y1_idx = self.comp.get_index(event.y1)
            y2_idx = self.comp.get_index(event.y2)
            self.tree.update(y1_idx, y2_idx, event.delta)
            
            self.prev_x = event.x
            
            # Info panel
            self.ax_info.axis('off')
            
            info_text = f"""
SWEEP LINE ALGORITHM - Step {frame + 1}/{len(self.events)}

Current Event:
  Position: x = {event.x}
  Y-interval: [{event.y1}, {event.y2})
  Type: {'ENTER (+1)' if event.delta > 0 else 'EXIT (-1)'}

Area Calculation:
  Width: {event.x} - {self.prev_x} = {width}
  Height: {height}
  Contribution: {width} × {height} = {area_contrib}

Running Total:
  Total Area: {self.total_area}

Coverage After Update:
  Current Height: {self.tree.query()}

Progress: {frame + 1}/{len(self.events)} events processed
"""
            
            self.ax_info.text(0.1, 0.9, info_text, 
                            fontsize=11, verticalalignment='top',
                            family='monospace',
                            bbox=dict(boxstyle='round', facecolor='wheat', alpha=0.5))
            
            self.ax_main.legend(loc='upper left', fontsize=10)
            self.ax_main.set_title(f'Step {frame + 1}: Processing Event at x={event.x}', 
                                  fontsize=14, fontweight='bold')
        
        else:
            # Final frame
            self._draw_rectangles(self.ax_main, alpha=0.5)
            
            self.ax_main.set_title(f' COMPLETE! Union Area = {self.total_area}', 
                                  fontsize=14, fontweight='bold', color='green')
            
            # Show all area contributions
            for contrib in self.area_contributions:
                rect_patch = patches.Rectangle(
                    (contrib['x1'], 0), 
                    contrib['x2'] - contrib['x1'], 
                    contrib['height'],
                    linewidth=1, edgecolor='green', facecolor='lightgreen',
                    alpha=0.3
                )
                self.ax_main.add_patch(rect_patch)
            
            self.ax_info.axis('off')
            final_text = f"""
 ALGORITHM COMPLETE

Total Union Area: {self.total_area}

Area Contributions:
"""
            for i, contrib in enumerate(self.area_contributions):
                final_text += f"\n  [{contrib['x1']},{contrib['x2']}) × {contrib['height']} = {contrib['area']}"
            
            final_text += f"\n\nTotal: {sum(c['area'] for c in self.area_contributions)}"
            
            self.ax_info.text(0.1, 0.9, final_text,
                            fontsize=11, verticalalignment='top',
                            family='monospace',
                            bbox=dict(boxstyle='round', facecolor='lightgreen', alpha=0.7))
    
    def animate(self, interval=1000, save_path=None):
        """Run the animation"""
        anim = FuncAnimation(
            self.fig, 
            self.animate_frame,
            frames=len(self.events) + 5,  # Extra frames to show final result
            interval=interval,
            repeat=True
        )
        
        if save_path:
            anim.save(save_path, writer='pillow', fps=1)
            print(f"Animation saved to {save_path}")
        
        plt.tight_layout()
        plt.show()
        
        return anim

def main():
    """Main demo"""
    print("=" * 60)
    print("KLEE'S MEASURE PROBLEM - VISUALIZATION")
    print("=" * 60)
    print()
    
    # Example: Two overlapping rectangles
    rectangles = [
        Rectangle(0, 0, 10, 10),
        Rectangle(5, 5, 15, 15)
    ]
    
    print(f"Rectangles: {len(rectangles)}")
    for i, rect in enumerate(rectangles):
        print(f"  R{i+1}: {rect} - Area: {rect.area()}")
    print()
    
    print("Starting visualization...")
    print("Press Ctrl+C to stop")
    print()
    
    # Create and run visualizer
    viz = SweepLineVisualizer(rectangles)
    viz.animate(interval=2000)  # 2 seconds per frame

if __name__ == "__main__":
    main()