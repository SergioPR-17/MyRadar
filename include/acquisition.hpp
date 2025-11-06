#pragma once
#include <vector>
#include <mutex>
#include <condition_variable>
#include <queue>


struct RadarFrame {
    std::vector<float> samples;
    int id;
};

class Acquisition {
public:
    Acquisition(std::queue<RadarFrame>& q, std::mutex& m, std::condition_variable& cv); // constructor
    void operator()(); // para lanzar como hilo, se ejecutará cuando el objeto Acquisition se lance como un hilo

private:
    std::queue<RadarFrame>& frameQueue;
    std::mutex& mtx;
    std::condition_variable& cv;
};
