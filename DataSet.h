#pragma once
#include <string>
#include <vector>
#include <cstdint>

struct DataSet {
    std::string name;              
    std::vector<uint8_t> original; 
};