#pragma once
#include "acquisition.hpp"
#include <mutex>
#include <condition_variable>
#include <queue>

class Processing {
public:
    Processing(std::queue<RadarFrame>& q, std::mutex& m, std::condition_variable& cv);
    void operator()();

private:
    std::queue<RadarFrame>& frameQueue;
    std::mutex& mtx;
    std::condition_variable& cv;
};