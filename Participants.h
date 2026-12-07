#pragma once
#include <vector>
#include <cstdint>
#include <string>
//#include "participant_1.h" 
//#include "participant_2.h" 
//#include "participant_3.h" 
//#include "participant_4.h" 
//#include "participant_5.h" 

struct Algorithm {
    std::string name;
    std::vector<uint8_t> (*compress)(const std::vector<uint8_t>&);
    std::vector<uint8_t> (*decompress)(const std::vector<uint8_t>&);
};

inline std::vector<Algorithm> GetAlgorithms() {
    return {
        //{"Huffman",    huffman_compress,    huffman_decompress},
        //{"LZ77",       lz77_compress,       lz77_decompress},
       // {"DEFLATE",    deflate_compress,    deflate_decompress},
        //{"Arithmetic", arithmetic_compress, arithmetic_decompress},
       // {"T", T_compress, T_decompress}
    };
}