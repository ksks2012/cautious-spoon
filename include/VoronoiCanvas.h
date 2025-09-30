#pragma once
#include "Interface/ui/UIComponent.h"
#include "VoronoiDiagram.h"
#include <memory>

/**
 * Canvas component for interactive Voronoi diagram drawing
 * Allows clicking to add points and displays the diagram
 */
class VoronoiCanvas : public UIComponent {
public:
    VoronoiCanvas(int x, int y, int width, int height, SDLManager& sdlManager);
    ~VoronoiCanvas() = default;
    
    void render() override;
    void handleEvent(const SDL_Event& event) override;
    
    // Canvas management
    void clearCanvas();
    void setStepByStepMode(bool enabled) { stepByStepMode_ = enabled; }
    void nextStep();
    void previousStep();
    void resetAnimation();
    
    // Getters
    int getPointCount() const;
    bool isAnimating() const { return stepByStepMode_ && currentStep_ < totalSteps_; }
    int getCurrentStep() const { return currentStep_; }
    int getTotalSteps() const { return totalSteps_; }
    
private:
    std::unique_ptr<VoronoiDiagram> voronoiDiagram_;
    
    // Animation/step-by-step mode
    bool stepByStepMode_;
    int currentStep_;
    int totalSteps_;
    
    // Visual settings
    bool showPoints_;
    bool showEdges_;
    bool showRegions_;
    
    // Mouse interaction
    bool mousePressed_;
    int lastMouseX_, lastMouseY_;
    
    void updateDiagram();
    void handleMouseClick(int x, int y);
};
