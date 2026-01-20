/**
 * MAIN DEMO PROGRAM
 * 
 * Demonstrates the complete Klee's Measure Problem algorithm
 */

#include <iostream>
#include <vector>
#include "sweep_algorithm.hpp"

int main() {
    std::cout << "    KLEE'S MEASURE PROBLEM - DEMO PROGRAM       " << std::endl;
    std::cout << "         Sweep Line Algorithm                   " << std::endl;
    
    // Example 1: Two overlapping rectangles
    std::cout << "EXAMPLE 1: Two Overlapping Rectangles" << std::endl;
    
    Rectangle r1(0, 0, 10, 10);
    Rectangle r2(5, 5, 15, 15);
    
    std::cout << "Rectangle 1: (0,0) to (10,10) - Area: " << r1.area() << std::endl;
    std::cout << "Rectangle 2: (5,5) to (15,15) - Area: " << r2.area() << std::endl;
    
    long long union_area = computeUnionArea({r1, r2});
    
    std::cout << "\nUnion Area: " << union_area << std::endl;
    std::cout << "Expected: 175 (100 + 100 - 25 overlap)" << std::endl;
    std::cout << "Status: " << (union_area == 175 ? " CORRECT" : " INCORRECT") << "\n" << std::endl;
    
    // Example 2: Three rectangles forming a strip
    std::cout << "\nEXAMPLE 2: Three Adjacent Rectangles" << std::endl;
    
    Rectangle s1(0, 0, 10, 10);
    Rectangle s2(5, 0, 15, 10);
    Rectangle s3(10, 0, 20, 10);
    
    std::cout << "Rectangle 1: (0,0) to (10,10)" << std::endl;
    std::cout << "Rectangle 2: (5,0) to (15,10)" << std::endl;
    std::cout << "Rectangle 3: (10,0) to (20,10)" << std::endl;
    
    long long strip_area = computeUnionArea({s1, s2, s3});
    
    std::cout << "\nUnion Area: " << strip_area << std::endl;
    std::cout << "Expected: 200 (continuous strip 20×10)" << std::endl;
    std::cout << "Status: " << (strip_area == 200 ? " CORRECT" : " INCORRECT") << "\n" << std::endl;
    
    // Example 3: Algorithm trace
    std::cout << "\nEXAMPLE 3: Algorithm Trace (Detailed)" << std::endl;
    
    printAlgorithmTrace({r1, r2});
    

    
    return 0;
}