#!/bin/bash

# Voronoi Diagram Demo Script
# This script builds and runs the Voronoi diagram visualization

echo "=== Voronoi Diagram Visualizer Demo ==="
echo

# Check for required dependencies
echo "Checking dependencies..."
if ! command -v cmake &> /dev/null; then
    echo "❌ CMake not found. Please install: sudo apt install cmake"
    exit 1
fi

if ! pkg-config --exists sdl2; then
    echo "❌ SDL2 not found. Please install: sudo apt install libsdl2-dev"
    exit 1
fi

if ! pkg-config --exists SDL2_ttf; then
    echo "❌ SDL2_ttf not found. Please install: sudo apt install libsdl2-ttf-dev"
    exit 1
fi

echo "✅ All dependencies found!"
echo

# Build the project
echo "Building Voronoi Diagram Visualizer..."
mkdir -p build
cd build

if cmake ..; then
    echo "✅ CMake configuration successful"
else
    echo "❌ CMake configuration failed"
    exit 1
fi

if make; then
    echo "✅ Build successful"
else
    echo "❌ Build failed"
    exit 1
fi

# Setup assets
echo "Setting up assets..."
mkdir -p assets
if [ ! -f "assets/font.ttf" ]; then
    if [ -f "/usr/share/fonts/truetype/ubuntu/Ubuntu-R.ttf" ]; then
        cp /usr/share/fonts/truetype/ubuntu/Ubuntu-R.ttf assets/font.ttf
        echo "✅ Font copied successfully"
    else
        echo "⚠️  Default Ubuntu font not found, trying alternative..."
        # Try other common font locations
        for font in "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf" \
                   "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf" \
                   "/System/Library/Fonts/Arial.ttf"; do
            if [ -f "$font" ]; then
                cp "$font" assets/font.ttf
                echo "✅ Font copied from: $font"
                break
            fi
        done
        
        if [ ! -f "assets/font.ttf" ]; then
            echo "❌ No suitable font found. Please manually copy a TTF font to build/assets/font.ttf"
            exit 1
        fi
    fi
else
    echo "✅ Font already exists"
fi

echo
echo "=== Starting Voronoi Diagram Visualizer ==="
echo
echo "Instructions:"
echo "• Click on the white canvas (right side) to add points"
echo "• Use the buttons on the left panel to control visualization"
echo "• Try 'Enable Step Mode' for animated visualization"
echo "• Press ESC to exit"
echo

# Run the application
if [ -f "./voronoi_diagram" ]; then
    ./voronoi_diagram
else
    echo "❌ Executable not found!"
    exit 1
fi
