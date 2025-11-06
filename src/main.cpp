#include "acquisition.hpp"
#include "processing.hpp"
#include "visualization.hpp"
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <iostream>

int main() {
    std::cout << "=== Radar MIMO Simulation (C++/WSL) ===\n";

    std::queue<RadarFrame> frameQueue;
    std::mutex mtx;
    std::condition_variable cv;

    Acquisition acquisition(frameQueue, mtx, cv);
    Processing processing(frameQueue, mtx, cv);
    Visualization vis;

    std::thread t1(std::ref(acquisition));
    std::thread t2(std::ref(processing));

    vis.showStatus("Sistema iniciado.");

    t1.join();
    t2.join();

    vis.showStatus("Sistema finalizado correctamente.");
    return 0;
}
