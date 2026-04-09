#!/bin/bash

echo "-----------------------------------"
echo "Running C++ Benchmark..."
# Using the 'time' command for simple duration output
time ./cpp output.txt ans.txt input.txt $@

echo ""
echo "-----------------------------------"
echo "Running Rust Benchmark..."
time ./rust

echo "-----------------------------------"