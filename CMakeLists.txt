cmake_minimum_required(VERSION 3.10)
project(MyRadar LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 🛑 Corregido: Usa GLOB para encontrar los archivos .cpp en src/ y añade main.cpp
file(GLOB_RECURSE SOURCES "src/*.cpp")

# Asegúrate de que tu ejecutable se llama MyRadar
add_executable(MyRadar ${SOURCES})

# ✅ LA CORRECCIÓN CLAVE PARA INTELLISENSE
# Esto le dice a CMake (y a las herramientas) dónde buscar las cabeceras.
# Le indica que busque en la carpeta 'include' que está en la raíz del proyecto.
target_include_directories(MyRadar PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Activar warnings y debug (se mantiene como estaba)
target_compile_options(MyRadar PRIVATE -Wall -Wextra -Wpedantic -O2)

#Enlazar la librería matio (para leer archivos .mat)
find_library(MATIO_LIB matio)
if (NOT MATIO_LIB)
    message(FATAL_ERROR "❌ libmatio not found. Instálala con: sudo apt install libmatio-dev")
endif()
target_link_libraries(MyRadar PRIVATE ${MATIO_LIB})
