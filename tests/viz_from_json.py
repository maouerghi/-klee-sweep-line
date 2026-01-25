"""
VISUALIZER FROM C++ RESULTS
===========================

Reads JSON output from C++ test runner and creates visualization

Usage:
    python viz_from_json.py results/simple.json
    python viz_from_json.py results/complex.json --interactive
"""

import json
import sys
import matplotlib.pyplot as plt
import matplotlib.patches as patches
from matplotlib.animation import FuncAnimation
from matplotlib.widgets import Button
import numpy as np

class JSONVisualizer:
    """Visualize algorithm execution from JSON results"""
    
    def __init__(self, json_file):
        """Load JSON data"""
        with open(json_file, 'r') as f:
            self.data = json.load(f)
        
        self.rectangles = self.data['rectangles']
        self.events = self.data['events']
        self.sweep_steps = self.data['sweep_steps']
        self.union_area = self.data['union_area']
        self.filename = self.data['filename']
        
        self.current_step = 0
        
    def get_bounds(self):
        """Calculate plot bounds"""
        all_x = []
        all_y = []
        
        for rect in self.rectangles:
            all_x.extend([rect['x1'], rect['x2']])
            all_y.extend([rect['y1'], rect['y2']])
        
        x_min, x_max = min(all_x), max(all_x)
        y_min, y_max = min(all_y), max(all_y)
        
        x_range = x_max - x_min
        y_range = y_max - y_min
        
        margin = 0.1
        
        return (
            x_min - x_range * margin,
            x_max + x_range * margin,
            y_min - y_range * margin,
            y_max + y_range * margin
        )
    
    def animate_frame(self, frame):
        """Animate one frame"""
        self.ax_main.clear()
        self.ax_info.clear()
        
        # Set up axes
        bounds = self.get_bounds()
        self.ax_main.set_xlim(bounds[0], bounds[1])
        self.ax_main.set_ylim(bounds[2], bounds[3])
        self.ax_main.set_xlabel('X', fontsize=12)
        self.ax_main.set_ylabel('Y', fontsize=12)
        self.ax_main.grid(True, alpha=0.3)
        
        # Draw all rectangles
        colors = plt.cm.tab20(np.linspace(0, 1, len(self.rectangles)))
        
        for i, rect in enumerate(self.rectangles):
            width = rect['x2'] - rect['x1']
            height = rect['y2'] - rect['y1']
            
            rect_patch = patches.Rectangle(
                (rect['x1'], rect['y1']), width, height,
                linewidth=2, edgecolor=colors[i], facecolor=colors[i],
                alpha=0.3, label=f"R{i+1}" if i < 10 else ""
            )
            self.ax_main.add_patch(rect_patch)
        
        if frame < len(self.sweep_steps):
            step = self.sweep_steps[frame]
            
            # Draw sweep line
            self.ax_main.axvline(
                x=step['x'], color='red', linewidth=3,
                linestyle='--', label='Sweep Line', zorder=100
            )
            
            # Highlight area contribution
            if step['width'] > 0 and step['height'] > 0:
                contrib_rect = patches.Rectangle(
                    (step['prev_x'], bounds[2]),
                    step['width'], step['height'],
                    facecolor='yellow', alpha=0.4,
                    label='Area Contribution'
                )
                self.ax_main.add_patch(contrib_rect)
            
            # Title
            self.ax_main.set_title(
                f"Step {frame + 1}/{len(self.sweep_steps)} - x = {step['x']}",
                fontsize=14, fontweight='bold'
            )
            
            # Info panel
            self.ax_info.axis('off')
            
            info_text = f"""
SWEEP LINE ALGORITHM

File: {self.filename}
Rectangles: {len(self.rectangles)}

Step {frame + 1}/{len(self.sweep_steps)}

Current Event:
  Position: x = {step['x']}
  Type: {step['event_type'].upper()}

Area Calculation:
  Width: {step['x']} - {step['prev_x']} = {step['width']}
  Height: {step['height']}
  Contribution: {step['width']} × {step['height']} = {step['area_contrib']}

Running Total:
  Area So Far: {step['total_area']}

Final Result:
  Union Area: {self.union_area}
  
Progress: {frame + 1}/{len(self.sweep_steps)} events
"""
            
            self.ax_info.text(
                0.05, 0.95, info_text,
                fontsize=10, verticalalignment='top',
                family='monospace',
                bbox=dict(boxstyle='round', facecolor='wheat', alpha=0.5)
            )
            
        else:
            # Final frame
            self.ax_main.set_title(
                f"✅ COMPLETE! Union Area = {self.union_area}",
                fontsize=14, fontweight='bold', color='green'
            )
            
            self.ax_info.axis('off')
            final_text = f"""
 ALGORITHM COMPLETE!

File: {self.filename}
Rectangles: {len(self.rectangles)}

Union Area: {self.union_area}

Total Steps: {len(self.sweep_steps)}
Computation Time: {self.data['computation_time_ms']:.2f} ms

All events processed successfully!
"""
            
            self.ax_info.text(
                0.05, 0.95, final_text,
                fontsize=11, verticalalignment='top',
                family='monospace',
                bbox=dict(boxstyle='round', facecolor='lightgreen', alpha=0.7)
            )
        
        if frame < len(self.sweep_steps):
            self.ax_main.legend(loc='upper right', fontsize=8)
    
    def animate(self, interval=1500):
        """Run animation"""
        self.fig, (self.ax_main, self.ax_info) = plt.subplots(
            1, 2, figsize=(16, 8)
        )
        
        self.fig.suptitle(
            f'Klee\'s Measure Problem - {self.filename}',
            fontsize=16, fontweight='bold'
        )
        
        anim = FuncAnimation(
            self.fig,
            self.animate_frame,
            frames=len(self.sweep_steps) + 5,
            interval=interval,
            repeat=True
        )
        
        plt.tight_layout()
        plt.show()
        
        return anim

class InteractiveJSONVisualizer:
    """Interactive version with step controls"""
    
    def __init__(self, json_file):
        with open(json_file, 'r') as f:
            self.data = json.load(f)
        
        self.rectangles = self.data['rectangles']
        self.sweep_steps = self.data['sweep_steps']
        self.union_area = self.data['union_area']
        self.filename = self.data['filename']
        
        self.current_step = 0
        self.playing = False
        
        # Create figure
        self.fig = plt.figure(figsize=(18, 10))
        gs = self.fig.add_gridspec(3, 3, hspace=0.3, wspace=0.3)
        
        self.ax_main = self.fig.add_subplot(gs[:, :2])
        self.ax_info = self.fig.add_subplot(gs[0, 2])
        self.ax_progress = self.fig.add_subplot(gs[1, 2])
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
        
        self.btn_prev.on_clicked(lambda e: self.previous_step())
        self.btn_next.on_clicked(lambda e: self.next_step())
        self.btn_play.on_clicked(lambda e: self.toggle_play())
        self.btn_reset.on_clicked(lambda e: self.reset())
        
        self.timer = None
        
        self.fig.suptitle(
            f'Interactive Klee\'s Algorithm - {self.filename}',
            fontsize=16, fontweight='bold'
        )
        
        self.draw()
    
    def get_bounds(self):
        all_x = []
        all_y = []
        for rect in self.rectangles:
            all_x.extend([rect['x1'], rect['x2']])
            all_y.extend([rect['y1'], rect['y2']])
        
        x_min, x_max = min(all_x), max(all_x)
        y_min, y_max = min(all_y), max(all_y)
        x_range = x_max - x_min
        y_range = y_max - y_min
        margin = 0.1
        
        return (
            x_min - x_range * margin, x_max + x_range * margin,
            y_min - y_range * margin, y_max + y_range * margin
        )
    
    def reset(self):
        self.current_step = 0
        self.draw()
    
    def next_step(self):
        if self.current_step < len(self.sweep_steps):
            self.current_step += 1
            self.draw()
    
    def previous_step(self):
        if self.current_step > 0:
            self.current_step -= 1
            self.draw()
    
    def toggle_play(self):
        self.playing = not self.playing
        self.btn_play.label.set_text('Pause' if self.playing else 'Play')
        
        if self.playing:
            self.timer = self.fig.canvas.new_timer(interval=1000)
            self.timer.add_callback(self.auto_advance)
            self.timer.start()
        else:
            if self.timer:
                self.timer.stop()
    
    def auto_advance(self):
        if self.playing and self.current_step < len(self.sweep_steps):
            self.next_step()
        else:
            self.playing = False
            self.btn_play.label.set_text('Play')
            if self.timer:
                self.timer.stop()
    
    def draw(self):
        # Clear
        self.ax_main.clear()
        self.ax_info.clear()
        self.ax_progress.clear()
        self.ax_area.clear()
        
        # Main plot
        bounds = self.get_bounds()
        self.ax_main.set_xlim(bounds[0], bounds[1])
        self.ax_main.set_ylim(bounds[2], bounds[3])
        self.ax_main.set_xlabel('X', fontsize=12)
        self.ax_main.set_ylabel('Y', fontsize=12)
        self.ax_main.grid(True, alpha=0.3)
        
        # Draw rectangles
        colors = plt.cm.tab20(np.linspace(0, 1, len(self.rectangles)))
        for i, rect in enumerate(self.rectangles):
            width = rect['x2'] - rect['x1']
            height = rect['y2'] - rect['y1']
            rect_patch = patches.Rectangle(
                (rect['x1'], rect['y1']), width, height,
                linewidth=2, edgecolor=colors[i], facecolor=colors[i],
                alpha=0.3
            )
            self.ax_main.add_patch(rect_patch)
        
        if self.current_step < len(self.sweep_steps):
            step = self.sweep_steps[self.current_step]
            
            # Sweep line
            self.ax_main.axvline(
                x=step['x'], color='red', linewidth=3,
                linestyle='--', label='Sweep Line', zorder=100
            )
            
            self.ax_main.set_title(
                f"Step {self.current_step + 1}/{len(self.sweep_steps)} - x = {step['x']}",
                fontsize=14, fontweight='bold'
            )
            
            # Info
            self.ax_info.axis('off')
            info_text = f"""Step {self.current_step + 1}/{len(self.sweep_steps)}

Event: {step['event_type'].upper()}
Position: x = {step['x']}

Area Calculation:
  Width: {step['width']}
  Height: {step['height']}
  Contribution: {step['area_contrib']}

Total: {step['total_area']}
"""
            self.ax_info.text(0.1, 0.9, info_text, fontsize=10,
                            verticalalignment='top', family='monospace',
                            bbox=dict(boxstyle='round', facecolor='wheat', alpha=0.5))
        else:
            self.ax_main.set_title(
                f" COMPLETE! Area = {self.union_area}",
                fontsize=14, fontweight='bold', color='green'
            )
        
        # Progress bar
        self.ax_progress.axis('off')
        self.ax_progress.set_title('Progress', fontsize=10, fontweight='bold')
        progress = self.current_step / len(self.sweep_steps) if self.sweep_steps else 0
        self.ax_progress.barh([0], [progress], height=0.5, color='green', alpha=0.7)
        self.ax_progress.barh([0], [1-progress], left=[progress], height=0.5, color='lightgray', alpha=0.3)
        self.ax_progress.set_xlim(0, 1)
        self.ax_progress.set_ylim(-0.5, 0.5)
        self.ax_progress.text(0.5, -0.3, f"{self.current_step}/{len(self.sweep_steps)}",
                             ha='center', fontsize=10)
        
        # Area graph
        if self.current_step > 0:
            steps = [s['step'] for s in self.sweep_steps[:self.current_step]]
            areas = [s['total_area'] for s in self.sweep_steps[:self.current_step]]
            
            self.ax_area.plot(steps, areas, 'b-o', linewidth=2, markersize=4)
            self.ax_area.set_xlabel('Step', fontsize=10)
            self.ax_area.set_ylabel('Area', fontsize=10)
            self.ax_area.set_title('Area Accumulation', fontsize=10, fontweight='bold')
            self.ax_area.grid(True, alpha=0.3)
        
        plt.draw()
    
    def show(self):
        plt.show()

def main():
    if len(sys.argv) < 2:
        print("Usage: python viz_from_json.py <json_file> [--interactive]")
        print("Example: python viz_from_json.py results/simple.json")
        print("         python viz_from_json.py results/complex.json --interactive")
        sys.exit(1)
    
    json_file = sys.argv[1]
    interactive = '--interactive' in sys.argv
    
    print(f"Loading results from {json_file}...")
    
    if interactive:
        print("Starting interactive visualization...")
        print("Use buttons to control: Previous, Next, Play, Reset")
        viz = InteractiveJSONVisualizer(json_file)
        viz.show()
    else:
        print("Starting animated visualization...")
        viz = JSONVisualizer(json_file)
        viz.animate(interval=1500)

if __name__ == "__main__":
    main()