#include "matio_reader.hpp"
#include <matio.h>
#include <iostream>

std::vector<float> read_mat_frame(const std::string& path, const std::string& varname) {
    std::vector<float> data;
    mat_t* matfp = Mat_Open(path.c_str(), MAT_ACC_RDONLY); // Abrir archivo .mat en modo solo lectura
    if (!matfp) {
        std::cerr << "[Matio] Error: No se pudo abrir " << path << std::endl;
        return data;
    }

    matvar_t* matvar = Mat_VarRead(matfp, varname.c_str());
    if (!matvar) {
        std::cerr << "[Matio] Variable '" << varname << "' no encontrada en " << path << std::endl;
        Mat_Close(matfp);
        return data;
    }


    size_t total = 1;
    for (size_t i = 0; i < static_cast<size_t>(matvar->rank); ++i)
        total *= matvar->dims[i];

    data.reserve(total);

    if (matvar->isComplex) {
        // Los datos complejos vienen con dos punteros: real + imag
        auto* realPart = static_cast<float*>(matvar->data.complex->Re);
        auto* imagPart = static_cast<float*>(matvar->data.complex->Im);

        for (size_t i = 0; i < total; ++i)
            data.emplace_back(realPart[i], imagPart[i]);
    } else {
        // Si no son complejos (por compatibilidad)
        auto* realData = static_cast<float*>(matvar->data);
        for (size_t i = 0; i < total; ++i)
            data.emplace_back(realData[i], 0.0f);
    }

    std::cout << "[Matio] Leído " << total << " muestras complejas desde " << path << std::endl;

    Mat_VarFree(matvar);
    Mat_Close(matfp);
    return data;
}
