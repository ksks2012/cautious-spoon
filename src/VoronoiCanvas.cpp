#include "VoronoiCanvas.h"
#include "Systems/SDLManager.h"

VoronoiCanvas::VoronoiCanvas(int x, int y, int width, int height, SDLManager& sdlManager)
    : UIComponent(x, y, width, height, sdlManager)
    , voronoiDiagram_(std::make_unique<VoronoiDiagram>())
    , stepByStepMode_(false)
    , currentStep_(0)
    , totalSteps_(0)
    , showPoints_(true)
    , showEdges_(true)
    , showRegions_(true)
    , mousePressed_(false)
    , lastMouseX_(0)
    , lastMouseY_(0) {
}

void VoronoiCanvas::render() {
    // Clear canvas with white background
    renderBackground({255, 255, 255, 255});
    
    // Render border
    renderBorder({0, 0, 0, 255}, 2);
    
    SDL_Renderer* renderer = sdlManager_.getRenderer();
    if (!renderer) return;
    
    // Set viewport to canvas area
    SDL_Rect viewport = {x_ + 2, y_ + 2, width_ - 4, height_ - 4};
    SDL_RenderSetViewport(renderer, &viewport);
    
    if (stepByStepMode_) {
        // Render step by step
        voronoiDiagram_->renderStepByStep(renderer, viewport.w, viewport.h, currentStep_);
    } else {
        // Render complete diagram
        if (showRegions_) {
            voronoiDiagram_->renderRegions(renderer, viewport.w, viewport.h);
        }
        
        if (showEdges_) {
            voronoiDiagram_->renderEdges(renderer);
        }
        
        if (showPoints_) {
            voronoiDiagram_->renderPoints(renderer);
        }
    }
    
    // Reset viewport
    SDL_RenderSetViewport(renderer, nullptr);
}

void VoronoiCanvas::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_MOUSEBUTTONDOWN) {
        if (event.button.button == SDL_BUTTON_LEFT) {
            int mouseX = event.button.x;
            int mouseY = event.button.y;
            
            // Check if click is within canvas bounds
            if (isPointInside(mouseX, mouseY)) {
                mousePressed_ = true;
                lastMouseX_ = mouseX - x_ - 2; // Adjust for border
                lastMouseY_ = mouseY - y_ - 2;
                handleMouseClick(lastMouseX_, lastMouseY_);
            }
        }
    } else if (event.type == SDL_MOUSEBUTTONUP) {
        if (event.button.button == SDL_BUTTON_LEFT) {
            mousePressed_ = false;
        }
    }
}

void VoronoiCanvas::clearCanvas() {
    voronoiDiagram_->clearPoints();
    resetAnimation();
}

void VoronoiCanvas::nextStep() {
    if (stepByStepMode_ && currentStep_ < totalSteps_) {
        currentStep_++;
        if (currentStep_ >= totalSteps_) {
            totalSteps_ = voronoiDiagram_->getTotalSteps();
        }
    }
}

void VoronoiCanvas::previousStep() {
    if (stepByStepMode_ && currentStep_ > 0) {
        currentStep_--;
    }
}

void VoronoiCanvas::resetAnimation() {
    currentStep_ = 0;
    voronoiDiagram_->resetSteps();
    totalSteps_ = height_ - 4; // Canvas height minus borders
}

int VoronoiCanvas::getPointCount() const {
    return voronoiDiagram_->getPoints().size();
}

void VoronoiCanvas::updateDiagram() {
    if (!stepByStepMode_) {
        // Calculate complete diagram
        voronoiDiagram_->calculateDiagram(width_ - 4, height_ - 4);
    } else {
        // Reset for step-by-step calculation
        voronoiDiagram_->resetSteps();
        totalSteps_ = height_ - 4;
        currentStep_ = 0;
    }
}

void VoronoiCanvas::handleMouseClick(int x, int y) {
    // Add new point to the diagram
    voronoiDiagram_->addPoint(x, y);
    
    // Update the diagram
    updateDiagram();
}
