cmake_minimum_required(VERSION 3.10)

# Proje adı
project(OptiLog-MP)

# C++17 standardını kullan
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# OpenMP paketini bul ve ekle
find_package(OpenMP REQUIRED)

# Include klasörlerini belirt (Hataları önler)
include_directories(src/core src/data src/parallel src/utils)

# Derlenecek dosyaları seç
add_executable(OptiLog-MP 
    src/main.cpp 
    src/core/genetic_algo.cpp 
    src/data/map_generator.cpp 
    src/parallel/omp_solver.cpp 
    src/utils/logger.cpp
)

# OpenMP kütüphanelerini projeye bağla
target_link_libraries(OptiLog-MP OpenMP::OpenMP_CXX)