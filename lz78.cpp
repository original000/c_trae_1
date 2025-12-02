#include "lz78.h"
#include <algorithm>
#include <cstring>

std::vector<LZ78::LZ78Token> LZ78::encode(const std::string& data) {
    std::vector<LZ78Token> tokens;
    std::unordered_map<std::string, int> dictionary;
    int dict_size = 1;
    
    // 初始化字典，包含所有可能的单个字符，索引从1开始
    for (int i = 0; i < 256; ++i) {
        dictionary[std::string(1, static_cast<char>(i))] = dict_size++;
    }
    
    std::string current_string;
    for (char c : data) {
        current_string += c;
        
        if (dictionary.find(current_string) == dictionary.end()) {
            // 添加新条目到字典
            if (dict_size < max_dict_size_) {
                dictionary[current_string] = dict_size++;
            }
            
            // 输出token
            std::string prefix = current_string.substr(0, current_string.size() - 1);
            int index = dictionary[prefix];
            uint8_t next_char = static_cast<uint8_t>(c);
            tokens.emplace_back(index, next_char);
            
            current_string = c;
        }
    }
    
    // 处理最后一个字符串
    if (!current_string.empty()) {
        if (current_string.size() == 1) {
            // 单个字符，使用索引0
            tokens.emplace_back(0, static_cast<uint8_t>(current_string[0]));
        } else {
            std::string prefix = current_string.substr(0, current_string.size() - 1);
            int index = dictionary[prefix];
            uint8_t next_char = static_cast<uint8_t>(current_string.back());
            tokens.emplace_back(index, next_char);
        }
    }
    
    return tokens;
}

std::vector<uint8_t> LZ78::serialize_tokens(const std::vector<LZ78Token>& tokens) {
    std::vector<uint8_t> result;
    
    for (const auto& token : tokens) {
        // 序列化index (12位)
        result.push_back(static_cast<uint8_t>((token.index >> 4) & 0xFF));
        result.push_back(static_cast<uint8_t>(token.index & 0x0F));
        
        // 序列化next_char (8位)
        result.push_back(token.next_char);
    }
    
    return result;
}

std::vector<LZ78::LZ78Token> LZ78::deserialize_tokens(const std::vector<uint8_t>& data) {
    std::vector<LZ78Token> tokens;
    
    for (size_t i = 0; i < data.size(); i += 3) {
        if (i + 2 >= data.size()) break;
        
        int index = (static_cast<int>(data[i]) << 4) | static_cast<int>(data[i+1]);
        uint8_t next_char = data[i+2];
        
        tokens.emplace_back(index, next_char);
    }
    
    return tokens;
}

std::vector<uint8_t> LZ78::compress(const std::string& data) {
    auto tokens = encode(data);
    return serialize_tokens(tokens);
}

std::string LZ78::decompress(const std::vector<uint8_t>& data) {
    auto tokens = deserialize_tokens(data);
    std::vector<std::string> dictionary;
    
    // 初始化字典，包含所有可能的单个字符
    for (int i = 0; i < 256; ++i) {
        dictionary.push_back(std::string(1, static_cast<char>(i)));
    }
    
    std::string result;
    std::string previous_string;
    
    for (const auto& token : tokens) {
        if (token.index > 0 && token.index < dictionary.size()) {
            std::string current_string = dictionary[token.index];
            current_string += static_cast<char>(token.next_char);
            
            result += current_string;
            
            if (dictionary.size() < max_dict_size_) {
                dictionary.push_back(current_string);
            }
            
            previous_string = current_string;
        } else if (token.index == 0) {
            // 处理索引为0的情况，直接使用next_char
            std::string current_string(1, static_cast<char>(token.next_char));
            result += current_string;
            
            // 索引为0的情况不需要添加到字典
            previous_string = current_string;
        } else {
            // 处理特殊情况，当索引超出字典范围
            std::string current_string = previous_string;
            current_string += previous_string[0];
            
            result += current_string;
            
            if (dictionary.size() < max_dict_size_) {
                dictionary.push_back(current_string);
            }
            
            previous_string = current_string;
        }
    }
    
    return result;
}