#include "VoronoiApplication.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

int main(int argc, char* argv[]) {
    // Initialize random seed
    srand(static_cast<unsigned int>(time(nullptr)));
    
    // Create application
    VoronoiApplication app;
    
    // Initialize
    if (!app.initialize()) {
        std::cerr << "Failed to initialize application!" << std::endl;
        return -1;
    }
    
    // Run main loop
    app.run();
    
    // Cleanup
    app.cleanup();
    
    return 0;
}
