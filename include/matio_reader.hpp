#pragma once
#include <string>
#include <vector>

// Funciones para leer datos de archivos .mat
std::vector<float> read_mat_frame(const std::string& path, const std::string& varname = "adc_data");
int get_mat_frame_count(const std::string& path, const std::string& varname = "adc_data");