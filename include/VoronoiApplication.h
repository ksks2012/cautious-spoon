#pragma once
#include "Systems/SDLManager.h"
#include "Interface/ui/UIManager.h"
#include "Interface/ui/UIButton.h"
#include "Interface/ui/UILabel.h"
#include "VoronoiCanvas.h"
#include <memory>

/**
 * Main application class for Voronoi Diagram visualization
 * Manages the UI layout with left panel buttons and right canvas
 */
class VoronoiApplication {
public:
    VoronoiApplication();
    ~VoronoiApplication() = default;
    
    bool initialize();
    void run();
    void cleanup();
    
private:
    // Core systems
    SDLManager sdlManager_;
    UIManager uiManager_;
    
    // UI Components
    std::shared_ptr<VoronoiCanvas> canvas_;
    std::shared_ptr<UILabel> titleLabel_;
    std::shared_ptr<UILabel> instructionLabel_;
    std::shared_ptr<UILabel> statusLabel_;
    
    // Control buttons
    std::shared_ptr<UIButton> addPointButton_;
    std::shared_ptr<UIButton> clearButton_;
    std::shared_ptr<UIButton> stepModeButton_;
    std::shared_ptr<UIButton> nextStepButton_;
    std::shared_ptr<UIButton> prevStepButton_;
    std::shared_ptr<UIButton> resetButton_;
    std::shared_ptr<UIButton> animateButton_;
    
    // Application state
    bool running_;
    bool stepByStepMode_;
    bool isAnimating_;
    Uint32 lastAnimationTime_;
    
    // Layout constants
    static constexpr int WINDOW_WIDTH = 1200;
    static constexpr int WINDOW_HEIGHT = 800;
    static constexpr int PANEL_WIDTH = 250;
    static constexpr int BUTTON_WIDTH = 200;
    static constexpr int BUTTON_HEIGHT = 40;
    static constexpr int BUTTON_SPACING = 50;
    static constexpr int PANEL_PADDING = 25;
    
    void setupUI();
    void setupButtons();
    void updateStatus();
    void handleEvents();
    void update();
    void render();
    
    // Button callbacks
    void onAddPointClicked();
    void onClearClicked();
    void onStepModeClicked();
    void onNextStepClicked();
    void onPrevStepClicked();
    void onResetClicked();
    void onAnimateClicked();
};
