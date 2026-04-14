#include "omp_solver.h"
#include <omp.h>
#include <limits>
#include <random>
#include <algorithm>
#include <iostream>

OmpSolver::OmpSolver(RouteOptimizer& optimizer, int num_cities) 
    : opt(optimizer), num_cities(num_cities) {}

Route OmpSolver::solveParallel(int num_iterations, int num_threads) {
    Route global_best_route;
    global_best_route.total_distance = std::numeric_limits<double>::max();

    // Sabit pazar yerleri (Depo hariç)
    std::vector<int> base_cities;
    for (int i = 1; i < num_cities; ++i) {
        base_cities.push_back(i);
    }

    // OPENMP PARALEL BÖLGE BAŞLANGICI
    #pragma omp parallel num_threads(num_threads)
    {
        // HER THREAD KENDİ RASTGELE SAYI MOTORUNU OLUŞTURUR
        std::random_device rd;
        // omp_get_thread_num() ile her çekirdeğe farklı bir seed (tohum) veriyoruz
        std::mt19937 g(rd() ^ omp_get_thread_num());

        // HER THREAD'İN KENDİ EN İYİ ROTASI (Race Condition önlemek için)
        Route local_best_route;
        local_best_route.total_distance = std::numeric_limits<double>::max();

        // İŞ YÜKÜNÜ ÇEKİRDEKLERE BÖL (Örn: 2 Milyon işi, 8 thread'e 250'şer bin dağıt)
        #pragma omp for
        for (int iter = 0; iter < num_iterations; ++iter) {
            
            std::vector<int> current_path = base_cities;
            std::shuffle(current_path.begin(), current_path.end(), g);

            current_path.insert(current_path.begin(), 0);
            current_path.push_back(0);

            // Uzaklığı hesapla (Sadece okuma yapıldığı için thread-safe'dir)
            double current_dist = opt.calculateRouteDistance(current_path);

            if (current_dist < local_best_route.total_distance) {
                local_best_route.path = current_path;
                local_best_route.total_distance = current_dist;
            }
        }

        // CRITICAL SECTION: Bütün thread'ler işini bitirince teker teker buraya girer
        // Kendi buldukları en iyi rotayı, Global rota ile yarıştırırlar.
        #pragma omp critical
        {
            if (local_best_route.total_distance < global_best_route.total_distance) {
                global_best_route.total_distance = local_best_route.total_distance;
                global_best_route.path = local_best_route.path;
            }
        }
    } // PARALEL BÖLGE BİTİŞİ

    return global_best_route;
}