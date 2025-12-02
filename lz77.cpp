#include "lz77.h"
#include <algorithm>
#include <cstring>

std::vector<LZ77::LZ77Token> LZ77::encode(const std::string& data) {
    std::vector<LZ77Token> tokens;
    size_t pos = 0;
    
    while (pos < data.size()) {
        int best_offset = 0;
        int best_length = 0;
        
        int window_start = std::max(0, static_cast<int>(pos) - window_size_);
        int lookahead_end = std::min(static_cast<int>(data.size()), static_cast<int>(pos) + lookahead_size_);
        
        for (int offset = 1; offset <= static_cast<int>(pos) - window_start; ++offset) {
            int length = 0;
            while (pos + length < data.size() && 
                   data[pos + length] == data[pos - offset + length] && 
                   length < lookahead_size_) {
                ++length;
            }
            
            if (length > best_length) {
                best_length = length;
                best_offset = offset;
            }
        }
        
        uint8_t next_char = (pos + best_length < data.size()) ? 
            static_cast<uint8_t>(data[pos + best_length]) : 0;
        
        tokens.emplace_back(best_offset, best_length, next_char);
        pos += best_length + 1;
    }
    
    return tokens;
}

std::vector<uint8_t> LZ77::serialize_tokens(const std::vector<LZ77Token>& tokens) {
    std::vector<uint8_t> result;
    
    for (const auto& token : tokens) {
        // 序列化offset (15位)
        result.push_back(static_cast<uint8_t>((token.offset >> 7) & 0x7F));
        result.push_back(static_cast<uint8_t>(token.offset & 0xFF));
        
        // 序列化length (8位)
        result.push_back(static_cast<uint8_t>(token.length & 0xFF));
        
        // 序列化next_char (8位)
        result.push_back(token.next_char);
    }
    
    return result;
}

std::vector<LZ77::LZ77Token> LZ77::deserialize_tokens(const std::vector<uint8_t>& data) {
    std::vector<LZ77Token> tokens;
    
    for (size_t i = 0; i < data.size(); i += 4) {
        if (i + 3 >= data.size()) break;
        
        int offset = (static_cast<int>(data[i]) << 7) | static_cast<int>(data[i+1]);
        int length = static_cast<int>(data[i+2]);
        uint8_t next_char = data[i+3];
        
        tokens.emplace_back(offset, length, next_char);
    }
    
    return tokens;
}

std::vector<uint8_t> LZ77::compress(const std::string& data) {
    auto tokens = encode(data);
    return serialize_tokens(tokens);
}

std::string LZ77::decompress(const std::vector<uint8_t>& data) {
    auto tokens = deserialize_tokens(data);
    std::string result;
    
    for (const auto& token : tokens) {
        if (token.offset > 0 && token.length > 0) {
            int start = static_cast<int>(result.size()) - token.offset;
            for (int i = 0; i < token.length; ++i) {
                result.push_back(result[start + i]);
            }
        }
        
        if (token.next_char != 0) {
            result.push_back(static_cast<char>(token.next_char));
        }
    }
    
    return result;
}