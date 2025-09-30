cmake_minimum_required(VERSION 3.10)
project(VoronoiDiagram VERSION 1.0.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)

# Include UI Framework
add_subdirectory(extracted_libs/ui_framework)

# Include directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/extracted_libs/ui_framework/include)

# Source files
set(SOURCES
    src/main.cpp
    src/VoronoiCanvas.cpp
    src/VoronoiDiagram.cpp
    src/VoronoiApplication.cpp
)

# Create executable
add_executable(voronoi_diagram ${SOURCES})

# Link libraries
target_link_libraries(voronoi_diagram UIFramework SDL2::SDL2 SDL2_ttf::SDL2_ttf)

# Create directories
file(MAKE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src)
file(MAKE_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include)
