#include <iostream>
#include <fstream>
#include <chrono>
#include <vector>
#include <string>
#include <iomanip>
#include "DataSets.h"
#include "Participants.h"

using namespace std;

struct LogEntry {
    string dataset_name;
    string algorithm_name;
    size_t original_size;
    size_t compressed_size;
    double ratio;
    long long compress_time_us;
    long long decompress_time_us;
    bool success;
};

LogEntry RunAlgorithm(const Algorithm& algo, const DataSet& ds) {
    LogEntry log;
    log.dataset_name = ds.name;
    log.algorithm_name = algo.name;
    log.original_size = ds.original.size();
    log.success = false;

    auto start_comp = chrono::high_resolution_clock::now();
    vector<uint8_t> compressed;
    try {
        compressed = algo.compress(ds.original);
    } catch (...) {
        return log; 
    }
    auto end_comp = chrono::high_resolution_clock::now();
    log.compress_time_us = chrono::duration_cast<chrono::microseconds>(end_comp - start_comp).count();
    log.compressed_size = compressed.size();

    auto start_decomp = chrono::high_resolution_clock::now();
    vector<uint8_t> decompressed;
    try {
        decompressed = algo.decompress(compressed);
    } catch (...) {
        return log; 
    }
    auto end_decomp = chrono::high_resolution_clock::now();
    log.decompress_time_us = chrono::duration_cast<chrono::microseconds>(end_decomp - start_decomp).count();

    if (ds.original == decompressed) {
        log.success = true;
    }

    if (log.original_size > 0) {
        log.ratio = (double)log.compressed_size / log.original_size;
    } else {
        log.ratio = 0.0;
    }

    return log;
}

int main() {
    auto datasets = GenerateDataSets();
    auto algorithms = GetAlgorithms();

    if (algorithms.empty()) {
        cout << "No algorithms registered!" << endl;
        return 1;
    }

    vector<LogEntry> results;
    cout << "=== БЕНЧМАРК СЖАТИЯ ===" << endl;

    for (const auto& ds : datasets) {
        cout << "\n--- Dataset: " << ds.name << " (" << ds.original.size() << " bytes) ---" << endl;
        
        for (const auto& algo : algorithms) {
            LogEntry log = RunAlgorithm(algo, ds);
            
            if (log.success) {
                cout << "[OK] " << log.algorithm_name 
                     << " | Ratio: " << fixed << setprecision(3) << log.ratio
                     << " | Compress: " << log.compress_time_us << " us"
                     << " | Decompress: " << log.decompress_time_us << " us" << endl;
            } else {
                cout << "[FAIL] " << log.algorithm_name << " - данные повреждены!" << endl;
            }
            
            results.push_back(log);
        }
    }

    ofstream fout("results.csv");
    fout << "Dataset,Algorithm,OriginalSize,CompressedSize,Ratio,Compress_us,Decompress_us,Status\n";
    for (const auto& r : results) {
        fout << r.dataset_name << ","
             << r.algorithm_name << ","
             << r.original_size << ","
             << r.compressed_size << ","
             << fixed << setprecision(4) << r.ratio << ","
             << r.compress_time_us << ","
             << r.decompress_time_us << ","
             << (r.success ? "OK" : "FAIL") << "\n";
    }
    fout.close();

    cout << "\nРезультаты сохранены в results.csv" << endl;
    return 0;
}