#pragma once
#include "models.h"
#include <vector>

class MapGenerator {
public:
    // Parametre olarak kaç adet teslimat noktası istediğimizi alırız
    MapGenerator(int num_points);

    // Rastgele x,y koordinatlarında şehirler üretir
    void generatePoints();

    // Üretilen şehirler arasındaki mesafeleri matris olarak hesaplar
    void calculateDistanceMatrix();

    // Verilere erişim için Getter fonksiyonları
    const std::vector<Point>& getPoints() const;
    const std::vector<std::vector<double>>& getDistanceMatrix() const;

private:
    int num_points;
    std::vector<Point> points;
    std::vector<std::vector<double>> distance_matrix;
};