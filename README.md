# Voronoi Diagram Visualizer

A interactive Voronoi diagram visualization tool built using C++ and SDL2 with a custom UI framework.

## Features

### Core Functionality
- **Interactive Canvas**: Click anywhere on the right-side canvas to add new points
- **Real-time Visualization**: Voronoi regions are calculated and displayed immediately
- **Step-by-step Animation**: Enable step mode to see how the diagram is built progressively
- **Control Panel**: Left-side panel with various control buttons

### UI Layout
- **Left Panel**: Contains control buttons and status information
- **Right Canvas**: Large rectangular drawing area for Voronoi diagram interaction

### Control Buttons
1. **Add Random Point**: Adds a random point to the canvas
2. **Clear All**: Removes all points and clears the diagram
3. **Enable/Disable Step Mode**: Toggle between real-time and step-by-step modes
4. **Next Step**: Advance one step in the step-by-step visualization
5. **Previous Step**: Go back one step in the visualization
6. **Reset Animation**: Reset to the beginning of the step-by-step process
7. **Auto Animate**: Automatically play through the step-by-step animation

## Building and Running

### Prerequisites
- CMake 3.10 or higher
- SDL2 development libraries
- SDL2_ttf development libraries
- C++17 compatible compiler

### Ubuntu/Debian Installation
```bash
sudo apt update
sudo apt install cmake libsdl2-dev libsdl2-ttf-dev build-essential
```

### Building
```bash
git clone --recursive <your-repository-url>
cd voronoi_diagram
mkdir build && cd build
cmake ..
make
```

### Running
```bash
cd build
./voronoi_diagram
```

## Usage Instructions

### Adding Points
- **Method 1**: Click anywhere on the white canvas area (right side) to add a point
- **Method 2**: Click the "Add Random Point" button to add a randomly positioned point

### Visualization Modes

#### Real-time Mode (Default)
- Voronoi regions are calculated and displayed immediately as you add points
- Each point gets a unique color for its region
- Region boundaries (edges) are shown in dark gray

#### Step-by-step Mode
1. Click "Enable Step Mode" to switch to step-by-step visualization
2. Use "Next Step" and "Previous Step" to manually control the animation
3. Click "Auto Animate" to automatically play through the steps
4. Use "Reset Animation" to start over from the beginning

### Controls
- **ESC key**: Exit the application
- **Mouse click**: Add point to canvas (when clicking on canvas area)
- **UI buttons**: Use the left panel buttons for various controls

## Technical Details

### Architecture
- **VoronoiApplication**: Main application class managing the overall program
- **VoronoiCanvas**: Custom UI component handling the drawing canvas and user interaction
- **VoronoiDiagram**: Core algorithm class for Voronoi calculation and rendering
- **UI Framework**: Custom SDL2-based UI system for buttons, labels, and layout management

### Voronoi Algorithm
- Uses a simple pixel-based approach for region calculation
- For each pixel, finds the closest point and assigns the pixel to that point's region
- Step-by-step mode calculates the diagram row by row for visualization effect
- Edge detection identifies boundaries between different regions

### Rendering
- Regions: Rendered using colored pixels based on closest point
- Points: Displayed as filled circles with black borders
- Edges: Shown as dark gray lines between regions
- UI: Managed by the custom UI framework with proper event handling

## Customization

### Adding Features
- Modify `VoronoiDiagram.h/cpp` to change the calculation algorithm
- Edit `VoronoiCanvas.h/cpp` to add new interaction methods
- Update `VoronoiApplication.h/cpp` to add new UI controls

### Visual Styling
- Point colors are randomly generated in `VoronoiDiagram.cpp`
- UI colors can be modified in the UI framework's theme system
- Canvas background and border colors are configurable in `VoronoiCanvas.cpp`

## Dependencies

This project uses a custom UI framework (ui_framework) which provides:
- SDL2 wrapper and management
- Component-based UI system
- Button, label, and container components
- Event handling and focus management
- Layout and rendering systems

## License

This project is for educational and demonstration purposes.
