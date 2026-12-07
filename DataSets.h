#pragma once
#include "DataSet.h"
#include <string>
#include <vector>
#include <random>
#include <cstdint>

inline std::vector<DataSet> GenerateDataSets() {
    std::vector<DataSet> sets;

    // ---------------------------------------------------------
    // 1. ТЕКСТ (повторяющийся) — идеален для LZ77 / DEFLATE
    //    Много повторов → словарные методы покажут отличный ratio
    // ---------------------------------------------------------
    std::string text = "Ya lublu programirovanie i algoritmicheskie yaziki. ";
    for (int i = 0; i < 2000; ++i) {
        text += "Ya lublu programirovanie i algoritmicheskie yaziki. ";
    }
    sets.push_back({
        "Text_Repetitive",
        std::vector<uint8_t>(text.begin(), text.end())
    });

    // ---------------------------------------------------------
    // 2. СЛУЧАЙНЫЕ БАЙТЫ — худший случай для любого сжатия
    //    Ни один алгоритм не сможет сжать → ratio будет ~1.0
    //    (а Хаффман без адаптации может даже раздуть до 1.1)
    // ---------------------------------------------------------
    std::vector<uint8_t> random_data(100000);
    std::mt19937 rng(42); // фиксированный seed → воспроизводимость
    std::uniform_int_distribution<int> dist(0, 255);
    for (auto& b : random_data) {
        b = static_cast<uint8_t>(dist(rng));
    }
    sets.push_back({"Random_Bytes", random_data});

    // ---------------------------------------------------------
    // 3. НУЛИ — экстремальный случай для LZ77
    //    Огромные последовательности одинаковых байт → ratio ~0.001
    // ---------------------------------------------------------
    sets.push_back({
        "Zeros_100KB",
        std::vector<uint8_t>(100000, 0)
    });

    // ---------------------------------------------------------
    // 4. ТЕКСТ С ПЕРЕМЕННОЙ ЧАСТОТОЙ — проверка Хаффмана
    //    Буква 'a' встречается часто, 'z' — редко
    //    Хаффман должен дать хороший ratio (~0.5), LZ77 — похуже
    // ---------------------------------------------------------
    std::string skewed;
    for (int i = 0; i < 50000; ++i) skewed += 'a';
    for (int i = 0; i < 10000; ++i) skewed += 'b';
    for (int i = 0; i < 2000;  ++i) skewed += 'c';
    for (int i = 0; i < 100;   ++i) skewed += 'd';
    skewed += 'z'; // один редкий символ
    sets.push_back({
        "Text_Skewed",
        std::vector<uint8_t>(skewed.begin(), skewed.end())
    });

    // ---------------------------------------------------------
    // 5. ПАТТЕРН С ПОВТОРАМИ — проверка DEFLATE / LZ-семейства
    //    Блоки по 1024 байта повторяются → отлично сжимается
    // ---------------------------------------------------------
    std::vector<uint8_t> pattern;
    std::vector<uint8_t> block(1024);
    for (int i = 0; i < 1024; ++i) block[i] = static_cast<uint8_t>(i % 256);
    for (int i = 0; i < 100; ++i) pattern.insert(pattern.end(), block.begin(), block.end());
    sets.push_back({"Pattern_Repeating", pattern});

    // ---------------------------------------------------------
    // 6. АНГЛИЙСКИЙ ТЕКСТ (реалистичный) — для общего сравнения
    //    Естественное распределение букв → реалистичный сценарий
    // ---------------------------------------------------------
    std::string english =
        "It was the best of times, it was the worst of times, "
        "it was the age of wisdom, it was the age of foolishness, "
        "it was the epoch of belief, it was the epoch of incredulity, "
        "it was the season of Light, it was the season of Darkness. ";
    for (int i = 0; i < 1000; ++i) {
        english += "It was the best of times, it was the worst of times, "
        "it was the age of wisdom, it was the age of foolishness, "
        "it was the epoch of belief, it was the epoch of incredulity, "
        "it was the season of Light, it was the season of Darkness. ";
    }
    sets.push_back({
        "Text_English",
        std::vector<uint8_t>(english.begin(), english.end())
    });

    return sets;
}