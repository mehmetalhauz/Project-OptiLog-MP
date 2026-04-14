#include "map_generator.h"
#include <cmath>
#include <random>
#include <iostream>

MapGenerator::MapGenerator(int num_points) : num_points(num_points) {
    // Distance matrisini NxN boyutlarında sıfırlarla başlat
    distance_matrix.assign(num_points, std::vector<double>(num_points, 0.0));
}

void MapGenerator::generatePoints() {
    // Rastgele sayı üretici (Modern C++)
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 100.0); // 0 ile 100 km arasında koordinatlar

    for (int i = 0; i < num_points; ++i) {
        Point p;
        p.id = i;
        p.x = dis(gen);
        p.y = dis(gen);
        points.push_back(p);
    }
}

void MapGenerator::calculateDistanceMatrix() {
    for (int i = 0; i < num_points; ++i) {
        for (int j = 0; j < num_points; ++j) {
            if (i == j) {
                distance_matrix[i][j] = 0.0; // Kendisine uzaklığı sıfırdır
            } else {
                // Öklid uzaklığı formülü: sqrt((x2 - x1)^2 + (y2 - y1)^2)
                double dx = points[i].x - points[j].x;
                double dy = points[i].y - points[j].y;
                distance_matrix[i][j] = std::sqrt(dx * dx + dy * dy);
            }
        }
    }
}

const std::vector<Point>& MapGenerator::getPoints() const {
    return points;
}

const std::vector<std::vector<double>>& MapGenerator::getDistanceMatrix() const {
    return distance_matrix;
}