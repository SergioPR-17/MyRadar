#include "processing.hpp"
#include <iostream>
#include <thread>
#include <chrono>

Processing::Processing(std::queue<RadarFrame>& q, std::mutex& m, std::condition_variable& cv)
    : frameQueue(q), mtx(m), cv(cv) {}// Lista de inicialización de miembros compartidos

void Processing::operator()() {
    while (true) {
        std::unique_lock<std::mutex> lock(mtx);//bloquea el mutex para acceder a la cola

        // Espera hasta que haya un frame disponible
        // This es un puntero al objeto actual de la clase Processing
        // La lambda verifica si la cola no está vacía. Es una función que se crea y usa en el momento
        cv.wait(lock, [this]() { return !frameQueue.empty(); });//libera el mutex mientras espera

        RadarFrame frame = frameQueue.front();
        frameQueue.pop();
        lock.unlock();

        std::cout << "[Processing] Procesando frame " << frame.id << "...\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(300));

        if (frame.id >= 9) break; // detener tras último frame
    }
}
