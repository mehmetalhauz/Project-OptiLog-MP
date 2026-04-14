#pragma once
#include <vector>

// Haritadaki bir teslimat noktasını (Market/Depo) temsil eder.
struct Point {
    int id;         // Noktanın kimliği (0: Depo, 1,2,3... Marketler)
    double x;       // X Koordinatı
    double y;       // Y Koordinatı
};

// Oluşturulan bir rotayı temsil eder
struct Route {
    std::vector<int> path;  // Hangi sırayla gidilecek? (Örn: 0 -> 4 -> 2 -> 1 -> 0)
    double total_distance;  // Bu rotanın toplam uzunluğu (Maliyet)
};