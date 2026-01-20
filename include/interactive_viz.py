"""
INTERACTIVE VISUALIZATION
=========================

Interactive step-by-step visualization with controls

Requirements:
    pip install matplotlib numpy

Usage:
    python interactive_viz.py
    
Controls:
    - Click "Next" to advance one step
    - Click "Previous" to go back
    - Click "Play" to auto-play
    - Click "Reset" to start over
"""

import matplotlib.pyplot as plt
import matplotlib.patches as patches
from matplotlib.widgets import Button
import numpy as np
from typing import List
import sys

# Import from visualizer.py
try:
    from visualizer import Rectangle, Event, CoordinateCompressor, SegmentTree
except:
    # If visualizer.py not in path, define classes here
    class Rectangle:
        def __init__(self, x1, y1, x2, y2):
            self.x1, self.y1, self.x2, self.y2 = x1, y1, x2, y2
        def area(self):
            return (self.x2 - self.x1) * (self.y2 - self.y1)

class InteractiveSweepLine:
    """Interactive visualization with step controls"""
    
    def __init__(self, rectangles: List[Rectangle]):
        self.rectangles = rectangles
        self.events = self._generate_events()
        self.comp = self._build_compressor()
        self.tree = SegmentTree(self.comp)
        
        self.current_step = 0
        self.total_area = 0
        self.prev_x = self.events[0].x if self.events else 0
        self.area_history = []
        self.playing = False
        
        # Create figure
        self.fig = plt.figure(figsize=(18, 10))
        gs = self.fig.add_gridspec(3, 3, hspace=0.3, wspace=0.3)
        
        self.ax_main = self.fig.add_subplot(gs[:, :2])
        self.ax_info = self.fig.add_subplot(gs[0, 2])
        self.ax_events = self.fig.add_subplot(gs[1, 2])
        self.ax_area = self.fig.add_subplot(gs[2, 2])
        
        # Buttons
        self.ax_prev = plt.axes([0.1, 0.02, 0.1, 0.04])
        self.ax_next = plt.axes([0.21, 0.02, 0.1, 0.04])
        self.ax_play = plt.axes([0.32, 0.02, 0.1, 0.04])
        self.ax_reset = plt.axes([0.43, 0.02, 0.1, 0.04])
        
        self.btn_prev = Button(self.ax_prev, 'Previous')
        self.btn_next = Button(self.ax_next, 'Next')
        self.btn_play = Button(self.ax_play, 'Play')
        self.btn_reset = Button(self.ax_reset, 'Reset')
        
        self.btn_prev.on_clicked(self.previous_step)
        self.btn_next.on_clicked(self.next_step)
        self.btn_play.on_clicked(self.toggle_play)
        self.btn_reset.on_clicked(self.reset)
        
        self.timer = None
        
        self.fig.suptitle('Interactive Klee\'s Measure Problem Visualization', 
                         fontsize=16, fontweight='bold')
        
        self.draw()
    
    def _generate_events(self):
        events = []
        for rect in self.rectangles:
            events.append(Event(rect.x1, rect.y1, rect.y2, +1))
            events.append(Event(rect.x2, rect.y1, rect.y2, -1))
        return sorted(events)
    
    def _build_compressor(self):
        comp = CoordinateCompressor()
        for event in self.events:
            comp.add_coordinate(event.y1)
            comp.add_coordinate(event.y2)
        comp.compress()
        return comp
    
    def reset(self, event=None):
        """Reset to beginning"""
        self.current_step = 0
        self.total_area = 0
        self.prev_x = self.events[0].x if self.events else 0
        self.area_history = []
        self.tree = SegmentTree(self.comp)
        self.draw()
    
    def next_step(self, event=None):
        """Advance one step"""
        if self.current_step < len(self.events):
            event_obj = self.events[self.current_step]
            
            # Calculate area
            width = event_obj.x - self.prev_x
            height = self.tree.query()
            area = width * height
            self.total_area += area
            
            self.area_history.append({
                'step': self.current_step,
                'width': width,
                'height': height,
                'area': area,
                'total': self.total_area
            })
            
            # Update tree
            y1 = self.comp.get_index(event_obj.y1)
            y2 = self.comp.get_index(event_obj.y2)
            self.tree.update(y1, y2, event_obj.delta)
            
            self.prev_x = event_obj.x
            self.current_step += 1
            
            self.draw()
    
    def previous_step(self, event=None):
        """Go back one step"""
        if self.current_step > 0:
            # This is complex - for now just reset and replay
            target = self.current_step - 1
            self.reset()
            for _ in range(target):
                self.next_step()
    
    def toggle_play(self, event=None):
        """Toggle auto-play"""
        self.playing = not self.playing
        self.btn_play.label.set_text('Pause' if self.playing else 'Play')
        
        if self.playing:
            self.timer = self.fig.canvas.new_timer(interval=1500)
            self.timer.add_callback(self.auto_advance)
            self.timer.start()
        else:
            if self.timer:
                self.timer.stop()
    
    def auto_advance(self):
        """Auto-advance for play mode"""
        if self.playing and self.current_step < len(self.events):
            self.next_step()
        else:
            self.playing = False
            self.btn_play.label.set_text('Play')
            if self.timer:
                self.timer.stop()
    
    def draw(self):
        """Draw current state"""
        # Clear axes
        self.ax_main.clear()
        self.ax_info.clear()
        self.ax_events.clear()
        self.ax_area.clear()
        
        # Main plot
        bounds = self._get_plot_bounds()
        self.ax_main.set_xlim(bounds[0], bounds[1])
        self.ax_main.set_ylim(bounds[2], bounds[3])
        self.ax_main.set_xlabel('X', fontsize=12)
        self.ax_main.set_ylabel('Y', fontsize=12)
        self.ax_main.grid(True, alpha=0.3)
        self.ax_main.set_aspect('equal')
        
        # Draw rectangles
        colors = plt.cm.Set3(np.linspace(0, 1, len(self.rectangles)))
        for i, rect in enumerate(self.rectangles):
            width = rect.x2 - rect.x1
            height = rect.y2 - rect.y1
            rect_patch = patches.Rectangle(
                (rect.x1, rect.y1), width, height,
                linewidth=2, edgecolor=colors[i], facecolor=colors[i],
                alpha=0.3, label=f'R{i+1}'
            )
            self.ax_main.add_patch(rect_patch)
        
        # Draw sweep line
        if self.current_step < len(self.events):
            x_pos = self.events[self.current_step].x
            self.ax_main.axvline(x=x_pos, color='red', linewidth=3, 
                               linestyle='--', label='Sweep Line', zorder=100)
            
            self.ax_main.set_title(
                f'Step {self.current_step}/{len(self.events)} - x = {x_pos}',
                fontsize=14, fontweight='bold'
            )
        else:
            self.ax_main.set_title(
                f' COMPLETE! Union Area = {self.total_area}',
                fontsize=14, fontweight='bold', color='green'
            )
        
        self.ax_main.legend(fontsize=10)
        
        # Info panel
        self.ax_info.axis('off')
        if self.current_step < len(self.events):
            event = self.events[self.current_step]
            info = f"""Step {self.current_step + 1}/{len(self.events)}

Event:
  x = {event.x}
  y = [{event.y1}, {event.y2})
  Type: {'ENTER' if event.delta > 0 else 'EXIT'}

Coverage:
  Height: {self.tree.query()}
  
Total Area: {self.total_area}
"""
        else:
            info = f"""COMPLETE!

Total Area: {self.total_area}

All events processed
"""
        
        self.ax_info.text(0.1, 0.9, info, fontsize=10, verticalalignment='top',
                         family='monospace',
                         bbox=dict(boxstyle='round', facecolor='wheat', alpha=0.5))
        
        # Events list
        self.ax_events.axis('off')
        self.ax_events.set_title('Events', fontsize=10, fontweight='bold')
        
        events_text = ""
        for i, event in enumerate(self.events[:10]):  # Show first 10
            marker = "→ " if i == self.current_step else "  "
            style = "★ " if i < self.current_step else ""
            delta_str = "+1" if event.delta > 0 else "-1"
            events_text += f"{marker}{style}{i}: x={event.x}, δ={delta_str}\n"
        
        if len(self.events) > 10:
            events_text += f"... ({len(self.events) - 10} more)"
        
        self.ax_events.text(0.05, 0.95, events_text, fontsize=8, 
                           verticalalignment='top', family='monospace')
        
        # Area graph
        if self.area_history:
            steps = [h['step'] for h in self.area_history]
            totals = [h['total'] for h in self.area_history]
            
            self.ax_area.plot(steps, totals, 'b-o', linewidth=2, markersize=4)
            self.ax_area.set_xlabel('Step', fontsize=10)
            self.ax_area.set_ylabel('Total Area', fontsize=10)
            self.ax_area.set_title('Area Accumulation', fontsize=10, fontweight='bold')
            self.ax_area.grid(True, alpha=0.3)
        
        plt.draw()
    
    def _get_plot_bounds(self):
        all_x = [r.x1 for r in self.rectangles] + [r.x2 for r in self.rectangles]
        all_y = [r.y1 for r in self.rectangles] + [r.y2 for r in self.rectangles]
        
        x_min, x_max = min(all_x), max(all_x)
        y_min, y_max = min(all_y), max(all_y)
        
        margin = 0.1
        x_margin = (x_max - x_min) * margin
        y_margin = (y_max - y_min) * margin
        
        return (x_min - x_margin, x_max + x_margin,
                y_min - y_margin, y_max + y_margin)
    
    def show(self):
        """Show the visualization"""
        plt.show()

def main():
    """Demo with different examples"""
    print("=" * 60)
    print("INTERACTIVE KLEE'S MEASURE PROBLEM VISUALIZATION")
    print("=" * 60)
    print()
    print("Choose an example:")
    print("  1. Two overlapping rectangles (classic)")
    print("  2. Three adjacent rectangles")
    print("  3. Complex pattern (5 rectangles)")
    print("  4. Custom input")
    print()
    
    choice = input("Enter choice (1-4): ").strip()
    
    if choice == "1":
        rectangles = [
            Rectangle(0, 0, 10, 10),
            Rectangle(5, 5, 15, 15)
        ]
    elif choice == "2":
        rectangles = [
            Rectangle(0, 0, 10, 10),
            Rectangle(5, 0, 15, 10),
            Rectangle(10, 0, 20, 10)
        ]
    elif choice == "3":
        rectangles = [
            Rectangle(0, 0, 10, 10),
            Rectangle(5, 5, 15, 15),
            Rectangle(10, 10, 20, 20),
            Rectangle(15, 0, 25, 10),
            Rectangle(0, 15, 10, 25)
        ]
    else:
        print("\nEnter rectangles (x1 y1 x2 y2), one per line. Empty line to finish:")
        rectangles = []
        while True:
            line = input().strip()
            if not line:
                break
            coords = list(map(int, line.split()))
            if len(coords) == 4:
                rectangles.append(Rectangle(*coords))
    
    if not rectangles:
        print("No rectangles entered. Using default example.")
        rectangles = [
            Rectangle(0, 0, 10, 10),
            Rectangle(5, 5, 15, 15)
        ]
    
    print(f"\nVisualizing {len(rectangles)} rectangles...")
    print("Use buttons to control: Previous, Next, Play, Reset")
    print()
    
    viz = InteractiveSweepLine(rectangles)
    viz.show()

if __name__ == "__main__":
    main()