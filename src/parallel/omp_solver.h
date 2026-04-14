#pragma once
#include "models.h"
#include "genetic_algo.h"

class OmpSolver {
public:
    // Sınıf başlarken Harita'daki şehir sayısını ve Seri Optimizer'ı alır
    OmpSolver(RouteOptimizer& optimizer, int num_cities);

    // İstenilen thread (çekirdek) sayısında paralel olarak en iyi rotayı bulur
    Route solveParallel(int num_iterations, int num_threads);

private:
    RouteOptimizer& opt;
    int num_cities;
};