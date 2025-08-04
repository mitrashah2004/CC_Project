#!/bin/bash

# Create build directory if it doesn't exist
mkdir -p build

# Navigate to build directory
cd build

# Generate build files with CMake
cmake ..

# Build the project
cmake --build .

# Copy executable to root directory
cp wizuall ..

echo "Build completed. Executable 'wizuall' is in the project root directory." 