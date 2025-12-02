#ifndef LZ77_H
#define LZ77_H

#include "compressor.h"
#include <vector>
#include <string>

class LZ77 : public Compressor {
public:
    LZ77(int window_size = 32768, int lookahead_size = 258) 
        : window_size_(window_size), lookahead_size_(lookahead_size) {}
    
    std::vector<uint8_t> compress(const std::string& data) override;
    std::string decompress(const std::vector<uint8_t>& data) override;
    
private:
    int window_size_;
    int lookahead_size_;
    
    struct LZ77Token {
        int offset;
        int length;
        uint8_t next_char;
        
        LZ77Token(int o, int l, uint8_t c) : offset(o), length(l), next_char(c) {}
    };
    
    std::vector<LZ77Token> encode(const std::string& data);
    std::vector<uint8_t> serialize_tokens(const std::vector<LZ77Token>& tokens);
    std::vector<LZ77Token> deserialize_tokens(const std::vector<uint8_t>& data);
};

#endif // LZ77_H