#pragma once
#include <string>
#include <vector>
#include "models.h"

// Bu struct, sonuçları tabloya düzgün basmak için kullanacağız
struct TestResult {
    std::string type;
    int threads;
    double time_seconds;
    double best_distance;
    double speedup;
};

class Logger {
public:
    // Başlığı ekrana basar
    static void printHeader();
    
    // İşlem adımlarını basar
    static void printInfo(const std::string& message);
    
    // Hızlanma tablosunu çok şık bir formatta çizer
    static void printResultsTable(const std::vector<TestResult>& results);
    
    // Bulunan rotayı oklarla çizer (0 -> 3 -> 1...)
    static void printRoute(const std::vector<int>& route);

    static void saveToJson(const std::vector<Point>& points, 
                           const std::vector<TestResult>& results, 
                           const std::vector<int>& route, 
                           const std::string& filename);
};