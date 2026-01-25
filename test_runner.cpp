/**
 * TEST RUNNER WITH FILE I/O
 * 
 * Reads test cases from files and outputs results in JSON format
 * for visualization
 * 
 * Usage:
 *   ./test_runner examples/simple.txt > results/simple.json
 *   ./test_runner examples/complex.txt > results/complex.json
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <chrono>
#include "geometry.hpp"
#include "event.hpp"
#include "compressor.hpp"
#include "segment_tree.hpp"
#include "sweep_algorithm.hpp"

/**
 * Read rectangles from file
 * Format: x1 y1 x2 y2 (one per line)
 * Lines starting with # are comments
 */
std::vector<Rectangle> readRectanglesFromFile(const std::string& filename) {
    std::vector<Rectangle> rectangles;
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        return rectangles;
    }
    
    std::string line;
    int line_num = 0;
    
    while (std::getline(file, line)) {
        line_num++;
        
        // Skip empty lines
        if (line.empty()) continue;
        
        // Skip comments
        if (line[0] == '#') continue;
        
        // Parse rectangle
        std::istringstream iss(line);
        int x1, y1, x2, y2;
        
        if (iss >> x1 >> y1 >> x2 >> y2) {
            try {
                rectangles.emplace_back(x1, y1, x2, y2);
            } catch (const std::exception& e) {
                std::cerr << "Warning: Invalid rectangle at line " << line_num 
                         << ": " << e.what() << std::endl;
            }
        }
    }
    
    file.close();
    return rectangles;
}

/**
 * Output results in JSON format for visualization
 */
void outputJSON(const std::vector<Rectangle>& rectangles, 
                long long union_area,
                double computation_time_ms,
                const std::string& filename) {
    
    std::cout << "{" << std::endl;
    std::cout << "  \"filename\": \"" << filename << "\"," << std::endl;
    std::cout << "  \"num_rectangles\": " << rectangles.size() << "," << std::endl;
    std::cout << "  \"union_area\": " << union_area << "," << std::endl;
    std::cout << "  \"computation_time_ms\": " << computation_time_ms << "," << std::endl;
    
    // Output rectangles
    std::cout << "  \"rectangles\": [" << std::endl;
    for (size_t i = 0; i < rectangles.size(); ++i) {
        const auto& r = rectangles[i];
        std::cout << "    {\"x1\": " << r.x1 << ", \"y1\": " << r.y1 
                  << ", \"x2\": " << r.x2 << ", \"y2\": " << r.y2 
                  << ", \"area\": " << r.area() << "}";
        if (i < rectangles.size() - 1) std::cout << ",";
        std::cout << std::endl;
    }
    std::cout << "  ]," << std::endl;
    
    // Generate and output events
    auto events = generateAndSortEvents(rectangles);
    std::cout << "  \"events\": [" << std::endl;
    for (size_t i = 0; i < events.size(); ++i) {
        const auto& e = events[i];
        std::cout << "    {\"x\": " << e.x << ", \"y1\": " << e.y1 
                  << ", \"y2\": " << e.y2 << ", \"delta\": " << e.delta << "}";
        if (i < events.size() - 1) std::cout << ",";
        std::cout << std::endl;
    }
    std::cout << "  ]," << std::endl;
    
    // Compression info
    auto comp = buildCompressorFromEvents(events);
    std::cout << "  \"compressed_coords\": [";
    for (int i = 0; i < comp.size(); ++i) {
        std::cout << comp.getCoordinate(i);
        if (i < comp.size() - 1) std::cout << ", ";
    }
    std::cout << "]," << std::endl;
    
    // Sweep simulation for detailed steps
    SegmentTree tree(&comp);
    long long area = 0;
    int prev_x = events.empty() ? 0 : events[0].x;
    
    std::cout << "  \"sweep_steps\": [" << std::endl;
    for (size_t i = 0; i < events.size(); ++i) {
        const auto& event = events[i];
        
        int width = event.x - prev_x;
        int height = tree.query();
        long long area_contrib = static_cast<long long>(width) * height;
        area += area_contrib;
        
        std::cout << "    {";
        std::cout << "\"step\": " << i << ", ";
        std::cout << "\"x\": " << event.x << ", ";
        std::cout << "\"prev_x\": " << prev_x << ", ";
        std::cout << "\"width\": " << width << ", ";
        std::cout << "\"height\": " << height << ", ";
        std::cout << "\"area_contrib\": " << area_contrib << ", ";
        std::cout << "\"total_area\": " << area << ", ";
        std::cout << "\"event_type\": \"" << (event.delta > 0 ? "enter" : "exit") << "\"";
        std::cout << "}";
        if (i < events.size() - 1) std::cout << ",";
        std::cout << std::endl;
        
        // Update tree
        int y1_idx = comp.getIndex(event.y1);
        int y2_idx = comp.getIndex(event.y2);
        tree.update(y1_idx, y2_idx, event.delta);
        
        prev_x = event.x;
    }
    std::cout << "  ]" << std::endl;
    
    std::cout << "}" << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: " << argv[0] << " <input_file>" << std::endl;
        std::cerr << "Example: " << argv[0] << " examples/simple.txt" << std::endl;
        return 1;
    }
    
    std::string filename = argv[1];
    
    // Read rectangles
    auto rectangles = readRectanglesFromFile(filename);
    
    if (rectangles.empty()) {
        std::cerr << "Error: No valid rectangles found in " << filename << std::endl;
        return 1;
    }
    
    // Compute union area with timing
    auto start = std::chrono::high_resolution_clock::now();
    long long union_area = computeUnionArea(rectangles);
    auto end = std::chrono::high_resolution_clock::now();
    
    double duration_ms = std::chrono::duration<double, std::milli>(end - start).count();
    
    // Output JSON
    outputJSON(rectangles, union_area, duration_ms, filename);
    
    return 0;
}