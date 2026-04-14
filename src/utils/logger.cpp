#include "logger.h"
#include <iostream>
#include <iomanip>
#include <fstream>

void Logger::printHeader() {
    std::cout << "\n=======================================================\n";
    std::cout << "      OptiLog-MP: Lojistik Rota Optimizasyonu\n";
    std::cout << "      (OpenMP Tabanli Yuksek Performansli Hesaplama)\n";
    std::cout << "=======================================================\n\n";
}

void Logger::printInfo(const std::string& message) {
    std::cout << "[BILGI] " << message << std::endl;
}

void Logger::printResultsTable(const std::vector<TestResult>& results) {
    std::cout << "\n================ PERFORMANS ANALIZI ===================\n";
    std::cout << std::left << std::setw(15) << "Calisma Tipi" 
              << std::setw(12) << "Cekirdek" 
              << std::setw(15) << "Sure (sn)" 
              << std::setw(15) << "Mesafe (km)" 
              << "Hizlanma" << "\n";
    std::cout << "-------------------------------------------------------\n";

    for (const auto& res : results) {
        std::cout << std::left << std::setw(15) << res.type 
                  << std::setw(12) << res.threads 
                  << std::fixed << std::setprecision(4) << std::setw(15) << res.time_seconds 
                  << std::setw(15) << res.best_distance;
        
        if (res.speedup == 1.0) {
            std::cout << "1.00x (Ref)\n";
        } else {
            std::cout << res.speedup << "x\n";
        }
    }
    std::cout << "=======================================================\n";
}

void Logger::printRoute(const std::vector<int>& route) {
    std::cout << "\n[EN IYI ROTA HARITASI]\n";
    for (size_t i = 0; i < route.size(); ++i) {
        std::cout << "Nokta_" << route[i];
        if (i != route.size() - 1) std::cout << " -> ";
    }
    std::cout << "\n\n";
}

void Logger::saveToJson(const std::vector<Point>& points, 
                        const std::vector<TestResult>& results, 
                        const std::vector<int>& route, 
                        const std::string& filename) {
    
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "[HATA] JSON dosyasi olusturulamadi!" << std::endl;
        return;
    }

    file << "{\n";

    // 1. Koordinatlari Yaz
    file << "  \"points\": [\n";
    for (size_t i = 0; i < points.size(); ++i) {
        file << "    {\"id\": " << points[i].id << ", \"x\": " << points[i].x << ", \"y\": " << points[i].y << "}";
        if (i != points.size() - 1) file << ",";
        file << "\n";
    }
    file << "  ],\n";

    // 2. Performans Sonuclarini Yaz
    file << "  \"results\": [\n";
    for (size_t i = 0; i < results.size(); ++i) {
        file << "    {\"type\": \"" << results[i].type << "\", \"threads\": " << results[i].threads 
             << ", \"time\": " << results[i].time_seconds << ", \"distance\": " << results[i].best_distance 
             << ", \"speedup\": " << results[i].speedup << "}";
        if (i != results.size() - 1) file << ",";
        file << "\n";
    }
    file << "  ],\n";

    // 3. En Iyi Rotayi Yaz
    file << "  \"best_route\": [";
    for (size_t i = 0; i < route.size(); ++i) {
        file << route[i];
        if (i != route.size() - 1) file << ", ";
    }
    file << "]\n";

    file << "}\n";
    file.close();

    std::cout << "[BILGI] Web arayuzu icin sonuclar '" << filename << "' dosyasina kaydedildi.\n";
}