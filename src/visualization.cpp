#include "visualization.hpp"

std::mutex outputMutex;

void Visualization::showStatus(const std::string& message) {
    std::lock_guard<std::mutex> lock(outputMutex);
    std::cout << "[Visualization] " << message << std::endl;
}

