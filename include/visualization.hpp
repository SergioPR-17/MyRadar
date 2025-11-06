#pragma once
#include <mutex>
#include <iostream>

class Visualization {
public:
    void showStatus(const std::string& message);
};

/* //inline es una sugerencia al compilador para optimizar llamadas pequeñas. Si no fuse optimizable, se ignora.
inline void Visualization::showStatus(const std::string& message) { 
    // Es un mutex global pero local, solo común para todas las llamadas a esta función
    static std::mutex vis_mtx; // Con static, significa que esta variable solo se crea una vez y persiste entre llamadas. Solo existe una de ellas, no importa el qué
    std::lock_guard<std::mutex> lock(vis_mtx);
    std::cout << "[Visualization] " << message << std::endl;
} */