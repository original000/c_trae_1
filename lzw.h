#ifndef LZW_H
#define LZW_H

#include "compressor.h"
#include <vector>
#include <string>
#include <unordered_map>

class LZW : public Compressor {
public:
    LZW(int max_dict_size = 4096) : max_dict_size_(max_dict_size) {}
    
    std::vector<uint8_t> compress(const std::string& data) override;
    std::string decompress(const std::vector<uint8_t>& data) override;
    
private:
    int max_dict_size_;
    
    std::vector<int> encode(const std::string& data);
    std::vector<uint8_t> serialize_codes(const std::vector<int>& codes);
    std::vector<int> deserialize_codes(const std::vector<uint8_t>& data);
};

#endif // LZW_H