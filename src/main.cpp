#include <iostream>
#include <chrono>
#include <vector>
#include <string> // Argümanları okumak için eklendi

#include "map_generator.h"
#include "genetic_algo.h"
#include "omp_solver.h"
#include "logger.h"

// main fonksiyonu artık dışarıdan argüman (parametre) kabul ediyor
int main(int argc, char* argv[]) {
    Logger::printHeader();

    // Varsayılan Değerler (Eğer dışarıdan değer girilmezse bunlar çalışır)
    int sehir_sayisi = 12; 
    int deneme_sayisi = 5000000; 

    // Eğer terminalden (Node.js'den) en az 2 parametre gönderildiyse:
    if (argc >= 3) {
        try {
            sehir_sayisi = std::stoi(argv[1]); // 1. Parametre: Şehir Sayısı
            deneme_sayisi = std::stoi(argv[2]); // 2. Parametre: Deneme Sayısı
        } catch (...) {
            Logger::printInfo("Gecersiz parametre girildi. Varsayilan degerler kullaniliyor.");
        }
    }

    // 1. Veri Hazırlığı
    MapGenerator harita(sehir_sayisi);
    harita.generatePoints();
    harita.calculateDistanceMatrix();
    Logger::printInfo(std::to_string(sehir_sayisi) + " sehirli teslimat haritasi uretildi.");

    // 2. Motorları Kur
    RouteOptimizer optimizer(harita.getDistanceMatrix());
    OmpSolver parallel_solver(optimizer, sehir_sayisi);
    
    Logger::printInfo(std::to_string(deneme_sayisi) + " adet farkli rota senaryosu hesaplaniyor...\n");

    std::vector<TestResult> sonuclar;
    Route en_iyi_genel_rota;

    // 3. Seri Hesaplama (Referans)
    auto start_serial = std::chrono::high_resolution_clock::now();
    Route rota_seri = optimizer.findBestRouteSerial(deneme_sayisi);
    auto end_serial = std::chrono::high_resolution_clock::now();
    double sure_seri = std::chrono::duration<double>(end_serial - start_serial).count();
    
    sonuclar.push_back({"Seri (CPU)", 1, sure_seri, rota_seri.total_distance, 1.0});
    en_iyi_genel_rota = rota_seri;

    // 4. Paralel Hesaplama Testleri
    int thread_sayilari[] = {2, 4, 8};
    for (int t : thread_sayilari) {
        auto start_par = std::chrono::high_resolution_clock::now();
        Route rota_par = parallel_solver.solveParallel(deneme_sayisi, t);
        auto end_par = std::chrono::high_resolution_clock::now();
        
        double sure_par = std::chrono::duration<double>(end_par - start_par).count();
        double speedup = sure_seri / sure_par;
        
        sonuclar.push_back({"OpenMP", t, sure_par, rota_par.total_distance, speedup});

        // Eğer paralel kod daha kısa bir yol bulduysa, en iyi rotayı güncelle
        if (rota_par.total_distance < en_iyi_genel_rota.total_distance) {
            en_iyi_genel_rota = rota_par;
        }
    }

    // 5. Raporlama (Logger)
    Logger::printResultsTable(sonuclar);
    Logger::printRoute(en_iyi_genel_rota.path);
    
    // JSON dosyasını kaydet
    Logger::saveToJson(harita.getPoints(), sonuclar, en_iyi_genel_rota.path, "../web/web_data.json");
    Logger::printInfo("Hesaplama basariyla tamamlandi.");

    return 0;
}