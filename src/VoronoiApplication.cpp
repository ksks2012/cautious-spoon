#include "VoronoiApplication.h"
#include "Interface/ui/UIButton.h"

VoronoiApplication::VoronoiApplication() 
    : running_(false)
    , stepByStepMode_(false)
    , isAnimating_(false)
    , lastAnimationTime_(0) {
}

bool VoronoiApplication::initialize() {
    // Initialize SDL
    if (!sdlManager_.initialize()) {
        return false;
    }
    
    // SDLManager automatically creates window during initialize()
    // We'll need to set the window title after initialization
    SDL_SetWindowTitle(sdlManager_.getWindow(), "Voronoi Diagram Visualizer");
    SDL_SetWindowSize(sdlManager_.getWindow(), WINDOW_WIDTH, WINDOW_HEIGHT);
    
    setupUI();
    running_ = true;
    return true;
}

void VoronoiApplication::run() {
    while (running_) {
        handleEvents();
        update();
        render();
    }
}

void VoronoiApplication::cleanup() {
    // UI components will be cleaned up automatically through smart pointers
    sdlManager_.cleanup();
}

void VoronoiApplication::setupUI() {
    // Create main canvas (right side)
    int canvasX = PANEL_WIDTH;
    int canvasY = 0;
    int canvasWidth = WINDOW_WIDTH - PANEL_WIDTH;
    int canvasHeight = WINDOW_HEIGHT;
    
    canvas_ = std::make_shared<VoronoiCanvas>(canvasX, canvasY, canvasWidth, canvasHeight, sdlManager_);
    uiManager_.addComponent(canvas_);
    
    // Create left panel components
    setupButtons();
    
    // Create title label
    titleLabel_ = std::make_shared<UILabel>(PANEL_PADDING, 20, BUTTON_WIDTH, 30, sdlManager_, 
                                           "Voronoi Diagram");
    titleLabel_->setTextAlignment(UILabel::TextAlignment::CENTER);
    titleLabel_->setBackgroundColor({70, 130, 180, 255});
    titleLabel_->setTextColor({255, 255, 255, 255});
    uiManager_.addComponent(titleLabel_);
    
    // Create instruction label
    instructionLabel_ = std::make_shared<UILabel>(PANEL_PADDING, 60, BUTTON_WIDTH, 60, sdlManager_,
        "Click on canvas to add points. Use buttons below to control visualization.");
    instructionLabel_->setWordWrap(true);
    instructionLabel_->setTextColor({50, 50, 50, 255});
    instructionLabel_->setTransparentBackground();
    uiManager_.addComponent(instructionLabel_);
    
    // Create status label
    statusLabel_ = std::make_shared<UILabel>(PANEL_PADDING, WINDOW_HEIGHT - 60, BUTTON_WIDTH, 40, sdlManager_,
        "Ready - Click canvas to start");
    statusLabel_->setWordWrap(true);
    statusLabel_->setTextColor({0, 100, 0, 255});
    statusLabel_->setTransparentBackground();
    uiManager_.addComponent(statusLabel_);
}

void VoronoiApplication::setupButtons() {
    int buttonY = 140;
    
    // Add Point Button (for demonstration - clicking canvas also adds points)
    addPointButton_ = std::make_shared<UIButton>("Add Random Point", 
        PANEL_PADDING, buttonY, BUTTON_WIDTH, BUTTON_HEIGHT, sdlManager_,
        [this]() { onAddPointClicked(); });
    uiManager_.addComponent(addPointButton_);
    buttonY += BUTTON_SPACING;
    
    // Clear Button
    clearButton_ = std::make_shared<UIButton>("Clear All", 
        PANEL_PADDING, buttonY, BUTTON_WIDTH, BUTTON_HEIGHT, sdlManager_,
        [this]() { onClearClicked(); });
    uiManager_.addComponent(clearButton_);
    buttonY += BUTTON_SPACING;
    
    // Step Mode Toggle Button
    stepModeButton_ = std::make_shared<UIButton>("Enable Step Mode", 
        PANEL_PADDING, buttonY, BUTTON_WIDTH, BUTTON_HEIGHT, sdlManager_,
        [this]() { onStepModeClicked(); });
    uiManager_.addComponent(stepModeButton_);
    buttonY += BUTTON_SPACING;
    
    // Next Step Button
    nextStepButton_ = std::make_shared<UIButton>("Next Step", 
        PANEL_PADDING, buttonY, BUTTON_WIDTH, BUTTON_HEIGHT, sdlManager_,
        [this]() { onNextStepClicked(); });
    nextStepButton_->setEnabled(false);
    uiManager_.addComponent(nextStepButton_);
    buttonY += BUTTON_SPACING;
    
    // Previous Step Button
    prevStepButton_ = std::make_shared<UIButton>("Previous Step", 
        PANEL_PADDING, buttonY, BUTTON_WIDTH, BUTTON_HEIGHT, sdlManager_,
        [this]() { onPrevStepClicked(); });
    prevStepButton_->setEnabled(false);
    uiManager_.addComponent(prevStepButton_);
    buttonY += BUTTON_SPACING;
    
    // Reset Animation Button
    resetButton_ = std::make_shared<UIButton>("Reset Animation", 
        PANEL_PADDING, buttonY, BUTTON_WIDTH, BUTTON_HEIGHT, sdlManager_,
        [this]() { onResetClicked(); });
    resetButton_->setEnabled(false);
    uiManager_.addComponent(resetButton_);
    buttonY += BUTTON_SPACING;
    
    // Auto Animate Button
    animateButton_ = std::make_shared<UIButton>("Auto Animate", 
        PANEL_PADDING, buttonY, BUTTON_WIDTH, BUTTON_HEIGHT, sdlManager_,
        [this]() { onAnimateClicked(); });
    animateButton_->setEnabled(false);
    uiManager_.addComponent(animateButton_);
}

void VoronoiApplication::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            running_ = false;
        } else if (event.type == SDL_KEYDOWN) {
            if (event.key.keysym.sym == SDLK_ESCAPE) {
                running_ = false;
            }
        }
        
        // Pass events to UI manager
        uiManager_.handleEvent(event);
    }
}

void VoronoiApplication::update() {
    // Handle animation
    if (isAnimating_ && stepByStepMode_) {
        Uint32 currentTime = SDL_GetTicks();
        if (currentTime - lastAnimationTime_ > 50) { // 50ms per step
            canvas_->nextStep();
            lastAnimationTime_ = currentTime;
            
            if (!canvas_->isAnimating()) {
                isAnimating_ = false;
                animateButton_->setText("Auto Animate");
            }
        }
    }
    
    updateStatus();
}

void VoronoiApplication::render() {
    // Clear screen
    SDL_SetRenderDrawColor(sdlManager_.getRenderer(), 240, 240, 240, 255);
    SDL_RenderClear(sdlManager_.getRenderer());
    
    // Draw left panel background
    SDL_Rect panelRect = {0, 0, PANEL_WIDTH, WINDOW_HEIGHT};
    SDL_SetRenderDrawColor(sdlManager_.getRenderer(), 220, 220, 220, 255);
    SDL_RenderFillRect(sdlManager_.getRenderer(), &panelRect);
    
    // Render UI components
    uiManager_.renderAll();
    
    // Present
    SDL_RenderPresent(sdlManager_.getRenderer());
}

void VoronoiApplication::updateStatus() {
    std::string status;
    
    if (canvas_->getPointCount() == 0) {
        status = "Ready - Click canvas to add points";
    } else {
        status = "Points: " + std::to_string(canvas_->getPointCount());
        
        if (stepByStepMode_) {
            status += " | Step: " + std::to_string(canvas_->getCurrentStep()) + 
                     "/" + std::to_string(canvas_->getTotalSteps());
            
            if (isAnimating_) {
                status += " (Animating)";
            }
        } else {
            status += " | Real-time mode";
        }
    }
    
    statusLabel_->setText(status);
}

// Button callback implementations
void VoronoiApplication::onAddPointClicked() {
    // Add random point to canvas
    int canvasWidth = WINDOW_WIDTH - PANEL_WIDTH - 4;
    int canvasHeight = WINDOW_HEIGHT - 4;
    
    double x = rand() % canvasWidth;
    double y = rand() % canvasHeight;
    
    // Simulate click event to add point
    SDL_Event clickEvent;
    clickEvent.type = SDL_MOUSEBUTTONDOWN;
    clickEvent.button.button = SDL_BUTTON_LEFT;
    clickEvent.button.x = PANEL_WIDTH + 2 + static_cast<int>(x);
    clickEvent.button.y = 2 + static_cast<int>(y);
    
    canvas_->handleEvent(clickEvent);
}

void VoronoiApplication::onClearClicked() {
    canvas_->clearCanvas();
    isAnimating_ = false;
    animateButton_->setText("Auto Animate");
}

void VoronoiApplication::onStepModeClicked() {
    stepByStepMode_ = !stepByStepMode_;
    canvas_->setStepByStepMode(stepByStepMode_);
    
    if (stepByStepMode_) {
        stepModeButton_->setText("Disable Step Mode");
        nextStepButton_->setEnabled(true);
        prevStepButton_->setEnabled(true);
        resetButton_->setEnabled(true);
        animateButton_->setEnabled(canvas_->getPointCount() > 0);
    } else {
        stepModeButton_->setText("Enable Step Mode");
        nextStepButton_->setEnabled(false);
        prevStepButton_->setEnabled(false);
        resetButton_->setEnabled(false);
        animateButton_->setEnabled(false);
        isAnimating_ = false;
        animateButton_->setText("Auto Animate");
    }
}

void VoronoiApplication::onNextStepClicked() {
    if (stepByStepMode_) {
        canvas_->nextStep();
        isAnimating_ = false;
        animateButton_->setText("Auto Animate");
    }
}

void VoronoiApplication::onPrevStepClicked() {
    if (stepByStepMode_) {
        canvas_->previousStep();
        isAnimating_ = false;
        animateButton_->setText("Auto Animate");
    }
}

void VoronoiApplication::onResetClicked() {
    canvas_->resetAnimation();
    isAnimating_ = false;
    animateButton_->setText("Auto Animate");
}

void VoronoiApplication::onAnimateClicked() {
    if (canvas_->getPointCount() == 0) return;
    
    isAnimating_ = !isAnimating_;
    
    if (isAnimating_) {
        animateButton_->setText("Stop Animation");
        lastAnimationTime_ = SDL_GetTicks();
    } else {
        animateButton_->setText("Auto Animate");
    }
}
