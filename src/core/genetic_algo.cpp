#include "genetic_algo.h"
#include <algorithm>
#include <random>
#include <limits>

RouteOptimizer::RouteOptimizer(const std::vector<std::vector<double>>& distance_matrix) {
    this->dist_matrix = distance_matrix;
    this->num_cities = distance_matrix.size();
}

double RouteOptimizer::calculateRouteDistance(const std::vector<int>& route) {
    double total_dist = 0.0;
    // Rotadaki şehirler arası mesafeleri topla
    for (size_t i = 0; i < route.size() - 1; ++i) {
        int from = route[i];
        int to = route[i + 1];
        total_dist += dist_matrix[from][to];
    }
    return total_dist;
}

Route RouteOptimizer::findBestRouteSerial(int num_iterations) {
    Route best_route;
    // Başlangıçta en iyi mesafeyi "Sonsuz" kabul ediyoruz
    best_route.total_distance = std::numeric_limits<double>::max();

    // Sadece marketleri (1, 2, 3...) içeren temel bir liste oluştur
    std::vector<int> base_cities;
    for (int i = 1; i < num_cities; ++i) {
        base_cities.push_back(i);
    }

    // Rastgele sayı üretici motorumuz
    std::random_device rd;
    std::mt19937 g(rd());

    // İstenen sayıda (Örn: 1 Milyon) rotayı test et
    for (int iter = 0; iter < num_iterations; ++iter) {
        
        // 1. Şehirlerin sırasını rastgele karıştır (Örn: 3, 1, 4, 2)
        std::vector<int> current_path = base_cities;
        std::shuffle(current_path.begin(), current_path.end(), g);

        // 2. Başına ve sonuna Depoyu (0) ekle (Örn: 0, 3, 1, 4, 2, 0)
        current_path.insert(current_path.begin(), 0);
        current_path.push_back(0);

        // 3. Bu rotanın mesafesini hesapla
        double current_dist = calculateRouteDistance(current_path);

        // 4. Eğer bu zamana kadar bulduğumuz en kısa rotadan DAHA KISAYSA, yeni kral bu olsun
        if (current_dist < best_route.total_distance) {
            best_route.path = current_path;
            best_route.total_distance = current_dist;
        }
    }

    return best_route;
}