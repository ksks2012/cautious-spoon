#pragma once
#include <vector>
#include <cmath>
#include <limits>
#include <SDL2/SDL.h>

/**
 * Represents a point in 2D space for Voronoi diagram
 */
struct Point {
    double x, y;
    SDL_Color color;  // Color for this point's region
    
    Point(double x = 0, double y = 0) : x(x), y(y) {
        // Generate random color for each point
        color = {
            static_cast<Uint8>(rand() % 156 + 100),  // R: 100-255
            static_cast<Uint8>(rand() % 156 + 100),  // G: 100-255
            static_cast<Uint8>(rand() % 156 + 100),  // B: 100-255
            255                                       // A: fully opaque
        };
    }
    
    double distanceTo(const Point& other) const {
        double dx = x - other.x;
        double dy = y - other.y;
        return sqrt(dx * dx + dy * dy);
    }
};

/**
 * Edge for Voronoi diagram visualization
 */
struct Edge {
    Point start, end;
    Edge(const Point& s, const Point& e) : start(s), end(e) {}
};

/**
 * Voronoi Diagram calculation and rendering class
 */
class VoronoiDiagram {
public:
    VoronoiDiagram();
    ~VoronoiDiagram() = default;
    
    // Point management
    void addPoint(double x, double y);
    void clearPoints();
    const std::vector<Point>& getPoints() const { return points_; }
    
    // Diagram calculation
    void calculateDiagram(int width, int height);
    void calculateStep(int width, int height, int step);  // For step-by-step visualization
    
    // Rendering
    void renderRegions(SDL_Renderer* renderer, int width, int height);
    void renderPoints(SDL_Renderer* renderer);
    void renderEdges(SDL_Renderer* renderer);
    void renderStepByStep(SDL_Renderer* renderer, int width, int height, int currentStep);
    
    // Step management for animation
    void resetSteps();
    int getTotalSteps() const { return totalSteps_; }
    bool isStepCalculationComplete() const { return stepCalculationComplete_; }
    
private:
    std::vector<Point> points_;
    std::vector<Edge> edges_;
    std::vector<std::vector<SDL_Color>> regionColors_;  // For pixel-based rendering
    
    int totalSteps_;
    int currentCalculationStep_;
    bool stepCalculationComplete_;
    
    // Helper functions
    void calculateVoronoiRegions(int width, int height);
    void calculateVoronoiEdges();
    Point findClosestPoint(double x, double y) const;
    void generateRandomColors();
    bool colorsEqual(const SDL_Color& a, const SDL_Color& b) const;
};
