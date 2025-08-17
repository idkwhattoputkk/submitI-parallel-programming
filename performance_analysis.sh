#!/bin/bash

echo "Parallel Programming Assignment: Pi Estimation Performance Analysis"
echo "================================================================"
echo

# Compile all programs
echo "Compiling programs..."
make clean
make all

if [ $? -ne 0 ]; then
    echo "Compilation failed!"
    exit 1
fi

echo "Compilation successful!"
echo

# Test parameters
TOSSES_VALUES=(1000 10000 100000 1000000)
THREAD_VALUES=(1 2 4 8)

echo "Performance Analysis Results"
echo "============================"
echo

# Test Taylor Series with different upper bounds
echo "1. Taylor Series Method Performance"
echo "-----------------------------------"
for upper_bound in "${TOSSES_VALUES[@]}"; do
    echo "Upper bound: $upper_bound"
    ./taylorpi $upper_bound | grep -E "(Estimated π|CPU Time|Wall Time|Relative Error)"
    echo
done

# Test Monte Carlo with different toss counts
echo "2. Single-threaded Monte Carlo Performance"
echo "------------------------------------------"
for tosses in "${TOSSES_VALUES[@]}"; do
    echo "Tosses: $tosses"
    ./montepi $tosses | grep -E "(Estimated π|CPU Time|Wall Time|Relative Error)"
    echo
done

# Test Multi-threaded Monte Carlo scalability
echo "3. Multi-threaded Monte Carlo Scalability"
echo "------------------------------------------"
for tosses in "${TOSSES_VALUES[@]}"; do
    echo "Tosses: $tosses"
    for threads in "${THREAD_VALUES[@]}"; do
        echo "  Threads: $threads"
        ./carlopi $threads $tosses | grep -E "(Estimated π|CPU Time|Wall Time|Relative Error)"
        echo
    done
done

# Performance comparison summary
echo "4. Performance Comparison Summary"
echo "--------------------------------"
echo "Comparing single-threaded vs multi-threaded (4 threads) with 1M tosses:"
echo

echo "Single-threaded Monte Carlo:"
SINGLE_OUTPUT=$(./montepi 1000000)
echo "$SINGLE_OUTPUT" | grep -E "(CPU Time|Wall Time)"
SINGLE_CPU=$(echo "$SINGLE_OUTPUT" | grep "CPU Time" | awk '{print $3}')
SINGLE_WALL=$(echo "$SINGLE_OUTPUT" | grep "Wall Time" | awk '{print $3}')

echo
echo "Multi-threaded Monte Carlo (4 threads):"
MULTI_OUTPUT=$(./carlopi 4 1000000)
echo "$MULTI_OUTPUT" | grep -E "(CPU Time|Wall Time)"
MULTI_CPU=$(echo "$MULTI_OUTPUT" | grep "CPU Time" | awk '{print $3}')
MULTI_WALL=$(echo "$MULTI_OUTPUT" | grep "Wall Time" | awk '{print $3}')

echo
echo "Speedup Analysis:"
echo "Wall time speedup: $(echo "scale=2; $SINGLE_WALL / $MULTI_WALL" | bc -l)x"
echo "CPU time ratio: $(echo "scale=2; $MULTI_CPU / $SINGLE_CPU" | bc -l)x"

echo
echo "Performance analysis complete!" 