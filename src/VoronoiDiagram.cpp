#include "VoronoiDiagram.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>

VoronoiDiagram::VoronoiDiagram() 
    : totalSteps_(0), currentCalculationStep_(0), stepCalculationComplete_(false) {
    srand(static_cast<unsigned int>(time(nullptr)));
}

void VoronoiDiagram::addPoint(double x, double y) {
    points_.emplace_back(x, y);
    stepCalculationComplete_ = false;
}

void VoronoiDiagram::clearPoints() {
    points_.clear();
    edges_.clear();
    regionColors_.clear();
    resetSteps();
}

void VoronoiDiagram::calculateDiagram(int width, int height) {
    if (points_.empty()) return;
    
    calculateVoronoiRegions(width, height);
    calculateVoronoiEdges();
    stepCalculationComplete_ = true;
}

void VoronoiDiagram::calculateStep(int width, int height, int step) {
    if (points_.empty() || step < 0) return;
    
    // Initialize region colors if not done
    if (regionColors_.empty()) {
        regionColors_.resize(height, std::vector<SDL_Color>(width));
        totalSteps_ = height; // One step per row
    }
    
    // Calculate regions row by row for step-by-step visualization
    if (step < height) {
        for (int x = 0; x < width; ++x) {
            Point closest = findClosestPoint(x, step);
            regionColors_[step][x] = closest.color;
        }
        currentCalculationStep_ = step;
    }
    
    if (step >= height - 1) {
        calculateVoronoiEdges();
        stepCalculationComplete_ = true;
    }
}

void VoronoiDiagram::renderRegions(SDL_Renderer* renderer, int width, int height) {
    if (points_.empty() || regionColors_.empty()) return;
    
    // Create texture for efficient pixel rendering
    SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, 
                                           SDL_TEXTUREACCESS_STREAMING, width, height);
    if (!texture) return;
    
    void* pixels;
    int pitch;
    if (SDL_LockTexture(texture, nullptr, &pixels, &pitch) == 0) {
        Uint32* pixelBuffer = static_cast<Uint32*>(pixels);
        
        for (int y = 0; y < height && y < regionColors_.size(); ++y) {
            for (int x = 0; x < width && x < regionColors_[y].size(); ++x) {
                SDL_Color color = regionColors_[y][x];
                Uint32 pixelColor = (color.a << 24) | (color.r << 16) | (color.g << 8) | color.b;
                pixelBuffer[y * (pitch / 4) + x] = pixelColor;
            }
        }
        
        SDL_UnlockTexture(texture);
    }
    
    SDL_RenderCopy(renderer, texture, nullptr, nullptr);
    SDL_DestroyTexture(texture);
}

void VoronoiDiagram::renderPoints(SDL_Renderer* renderer) {
    for (const auto& point : points_) {
        // Draw point as filled circle
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Black border
        
        // Draw filled circle (simplified - using rectangles)
        int radius = 5;
        for (int dx = -radius; dx <= radius; ++dx) {
            for (int dy = -radius; dy <= radius; ++dy) {
                if (dx * dx + dy * dy <= radius * radius) {
                    SDL_RenderDrawPoint(renderer, 
                                      static_cast<int>(point.x) + dx, 
                                      static_cast<int>(point.y) + dy);
                }
            }
        }
        
        // Draw inner circle with point color
        SDL_SetRenderDrawColor(renderer, point.color.r, point.color.g, point.color.b, 255);
        radius = 3;
        for (int dx = -radius; dx <= radius; ++dx) {
            for (int dy = -radius; dy <= radius; ++dy) {
                if (dx * dx + dy * dy <= radius * radius) {
                    SDL_RenderDrawPoint(renderer, 
                                      static_cast<int>(point.x) + dx, 
                                      static_cast<int>(point.y) + dy);
                }
            }
        }
    }
}

void VoronoiDiagram::renderEdges(SDL_Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255); // Dark gray for edges
    
    for (const auto& edge : edges_) {
        SDL_RenderDrawLine(renderer, 
                          static_cast<int>(edge.start.x), static_cast<int>(edge.start.y),
                          static_cast<int>(edge.end.x), static_cast<int>(edge.end.y));
    }
}

void VoronoiDiagram::renderStepByStep(SDL_Renderer* renderer, int width, int height, int currentStep) {
    if (points_.empty()) return;
    
    // Initialize if needed
    if (regionColors_.empty()) {
        regionColors_.resize(height, std::vector<SDL_Color>(width));
        totalSteps_ = height;
    }
    
    // Calculate up to current step
    for (int step = 0; step <= currentStep && step < height; ++step) {
        calculateStep(width, height, step);
    }
    
    // Render calculated regions
    renderRegions(renderer, width, height);
    
    // Always render points
    renderPoints(renderer);
    
    // Render edges if calculation is complete
    if (stepCalculationComplete_) {
        renderEdges(renderer);
    }
}

void VoronoiDiagram::resetSteps() {
    currentCalculationStep_ = 0;
    stepCalculationComplete_ = false;
    totalSteps_ = 0;
    regionColors_.clear();
}

void VoronoiDiagram::calculateVoronoiRegions(int width, int height) {
    regionColors_.clear();
    regionColors_.resize(height, std::vector<SDL_Color>(width));
    
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Point closest = findClosestPoint(x, y);
            regionColors_[y][x] = closest.color;
        }
    }
}

void VoronoiDiagram::calculateVoronoiEdges() {
    edges_.clear();
    // Simplified edge detection - find boundaries between regions
    // This is a basic implementation; more sophisticated algorithms exist
    
    if (regionColors_.empty()) return;
    
    int height = regionColors_.size();
    int width = regionColors_[0].size();
    
    for (int y = 1; y < height - 1; ++y) {
        for (int x = 1; x < width - 1; ++x) {
            SDL_Color current = regionColors_[y][x];
            
            // Check if this pixel is on a boundary
            bool isBoundary = false;
            if (x > 0 && !colorsEqual(current, regionColors_[y][x-1])) isBoundary = true;
            if (x < width-1 && !colorsEqual(current, regionColors_[y][x+1])) isBoundary = true;
            if (y > 0 && !colorsEqual(current, regionColors_[y-1][x])) isBoundary = true;
            if (y < height-1 && !colorsEqual(current, regionColors_[y+1][x])) isBoundary = true;
            
            if (isBoundary) {
                // Add short edge segments (simplified)
                edges_.emplace_back(Point(x, y), Point(x+1, y));
            }
        }
    }
}

Point VoronoiDiagram::findClosestPoint(double x, double y) const {
    if (points_.empty()) return Point(x, y);
    
    double minDistance = std::numeric_limits<double>::max();
    Point closest = points_[0];
    
    for (const auto& point : points_) {
        double distance = sqrt((x - point.x) * (x - point.x) + (y - point.y) * (y - point.y));
        if (distance < minDistance) {
            minDistance = distance;
            closest = point;
        }
    }
    
    return closest;
}

bool VoronoiDiagram::colorsEqual(const SDL_Color& a, const SDL_Color& b) const {
    return a.r == b.r && a.g == b.g && a.b == b.b;
}
