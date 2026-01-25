#!/bin/bash

# BATCH TEST RUNNER
# Runs all test cases and generates JSON results

echo "======================================"
echo "KLEE'S ALGORITHM - BATCH TEST RUNNER"
echo "======================================"
echo ""

# Colors for output
GREEN='\033[0;32m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Create directories
mkdir -p results
mkdir -p examples

# Check if test_runner exists
if [ ! -f "./test_runner" ]; then
    echo "Error: test_runner not found!"
    echo "Please compile with:"
    echo "  g++ -std=c++17 -Wall -Wextra -I./include -o test_runner test_runner.cpp"
    exit 1
fi

# Array of test files
test_files=(
    "simple.txt"
    "complex.txt"
    "overlapping.txt"
    "grid.txt"
    "diagonal.txt"
    "stress.txt"
)

echo "Found test cases:"
for file in "${test_files[@]}"; do
    if [ -f "examples/$file" ]; then
        echo "  ✓ $file"
    else
        echo "  ✗ $file (missing)"
    fi
done
echo ""

# Run each test
total_tests=0
passed_tests=0

for file in "${test_files[@]}"; do
    input_file="examples/$file"
    output_file="results/${file%.txt}.json"
    
    if [ ! -f "$input_file" ]; then
        echo "Skipping $file (not found)"
        continue
    fi
    
    total_tests=$((total_tests + 1))
    
    echo -e "${BLUE}Running test: $file${NC}"
    
    # Run test
    ./test_runner "$input_file" > "$output_file" 2>&1
    
    if [ $? -eq 0 ]; then
        echo -e "${GREEN}  ✓ Success${NC}"
        
        # Extract info from JSON
        num_rects=$(grep "num_rectangles" "$output_file" | grep -o '[0-9]*')
        union_area=$(grep "union_area" "$output_file" | grep -o '[0-9]*')
        comp_time=$(grep "computation_time_ms" "$output_file" | grep -o '[0-9.]*')
        
        echo "    Rectangles: $num_rects"
        echo "    Union Area: $union_area"
        echo "    Time: ${comp_time} ms"
        echo "    Output: $output_file"
        
        passed_tests=$((passed_tests + 1))
    else
        echo "  ✗ Failed"
    fi
    
    echo ""
done

# Summary
echo "======================================"
echo "SUMMARY"
echo "======================================"
echo "Tests run: $total_tests"
echo -e "${GREEN}Passed: $passed_tests${NC}"

if [ $passed_tests -eq $total_tests ]; then
    echo ""
    echo " All tests passed!"
    echo ""
    echo "To visualize results:"
    echo "  python viz_from_json.py results/simple.json"
    echo "  python viz_from_json.py results/complex.json --interactive"
else
    echo ""
    echo " Some tests failed"
fi

echo ""
echo "Results saved in ./results/"