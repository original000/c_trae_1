#ifndef LZ78_H
#define LZ78_H

#include "compressor.h"
#include <vector>
#include <string>
#include <unordered_map>

class LZ78 : public Compressor {
public:
    LZ78(int max_dict_size = 4096) : max_dict_size_(max_dict_size) {}
    
    std::vector<uint8_t> compress(const std::string& data) override;
    std::string decompress(const std::vector<uint8_t>& data) override;
    
private:
    int max_dict_size_;
    
    struct LZ78Token {
        int index;
        uint8_t next_char;
        
        LZ78Token(int i, uint8_t c) : index(i), next_char(c) {}
    };
    
    std::vector<LZ78Token> encode(const std::string& data);
    std::vector<uint8_t> serialize_tokens(const std::vector<LZ78Token>& tokens);
    std::vector<LZ78Token> deserialize_tokens(const std::vector<uint8_t>& data);
};

#endif // LZ78_H