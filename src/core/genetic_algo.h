#pragma once
#include "models.h"
#include <vector>

class RouteOptimizer {
public:
    // Sınıf başlarken haritanın mesafe matrisini alır
    RouteOptimizer(const std::vector<std::vector<double>>& distance_matrix);

    // Belirli bir rotanın toplam mesafesini hesaplar (Örn: 0->3->1->2->4->0)
    double calculateRouteDistance(const std::vector<int>& route);

    // Milyonlarca rastgele rota üretip EN KISASINI bulan SERİ fonksiyon
    Route findBestRouteSerial(int num_iterations);

private:
    std::vector<std::vector<double>> dist_matrix;
    int num_cities;
};