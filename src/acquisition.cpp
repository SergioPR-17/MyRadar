#include "acquisition.hpp"
#include <iostream>
#include <thread>
#include <chrono>

Acquisition::Acquisition(std::queue<RadarFrame>& q, std::mutex& m, std::condition_variable& cv)
    : frameQueue(q), mtx(m), cv(cv) {}  // Lista de inicialización de miembros  

void Acquisition::operator()() {
    int frame_id = 0;
    while (frame_id < 10) { // simula 10 frames
        std::this_thread::sleep_for(std::chrono::milliseconds(500)); // simula tiempo de captura
        RadarFrame frame;
        frame.id = frame_id++;
        frame.samples.resize(256, 0.0f); // Inicializa con 256 muestras de valor 0.0f, (da un tamaño)

        {// Ámbito de bloqueo(scope). Cualquier variable declarada aquí se destruye al salir del ámbito(mutex tb se libera)
            std::lock_guard<std::mutex> lock(mtx);// bloquea el mutex durante el acceso a la cola. 
            frameQueue.push(frame);// añade el frame a la cola
        }
        cv.notify_one();// notifica que hay un nuevo frame disponible

        std::cout << "[Acquisition] Frame " << frame.id << " capturado\n";
    }
}
