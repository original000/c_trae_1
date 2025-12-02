#include "lzw.h"
#include <algorithm>
#include <cstring>

std::vector<int> LZW::encode(const std::string& data) {
    std::vector<int> codes;
    std::unordered_map<std::string, int> dictionary;
    int dict_size = 256;
    
    // 初始化字典，包含所有可能的单个字符
    for (int i = 0; i < 256; ++i) {
        dictionary[std::string(1, static_cast<char>(i))] = i;
    }
    
    std::string current_string;
    for (char c : data) {
        current_string += c;
        
        if (dictionary.find(current_string) == dictionary.end()) {
            // 添加新条目到字典
            if (dict_size < max_dict_size_) {
                dictionary[current_string] = dict_size++;
            }
            
            // 输出代码
            std::string prefix = current_string.substr(0, current_string.size() - 1);
            codes.push_back(dictionary[prefix]);
            
            current_string = c;
        }
    }
    
    // 处理最后一个字符串
    if (!current_string.empty()) {
        codes.push_back(dictionary[current_string]);
    }
    
    return codes;
}

std::vector<uint8_t> LZW::serialize_codes(const std::vector<int>& codes) {
    std::vector<uint8_t> result;
    
    for (int code : codes) {
        // 序列化代码 (12位)
        result.push_back(static_cast<uint8_t>((code >> 4) & 0xFF));
        result.push_back(static_cast<uint8_t>(code & 0x0F));
    }
    
    return result;
}

std::vector<int> LZW::deserialize_codes(const std::vector<uint8_t>& data) {
    std::vector<int> codes;
    
    for (size_t i = 0; i < data.size(); i += 2) {
        if (i + 1 >= data.size()) break;
        
        int code = (static_cast<int>(data[i]) << 4) | static_cast<int>(data[i+1]);
        codes.push_back(code);
    }
    
    return codes;
}

std::vector<uint8_t> LZW::compress(const std::string& data) {
    auto codes = encode(data);
    return serialize_codes(codes);
}

std::string LZW::decompress(const std::vector<uint8_t>& data) {
    auto codes = deserialize_codes(data);
    std::vector<std::string> dictionary;
    
    // 初始化字典，包含所有可能的单个字符
    for (int i = 0; i < 256; ++i) {
        dictionary.push_back(std::string(1, static_cast<char>(i)));
    }
    
    std::string result;
    std::string previous_string = dictionary[codes[0]];
    result += previous_string;
    
    for (size_t i = 1; i < codes.size(); ++i) {
        int current_code = codes[i];
        std::string current_string;
        
        if (current_code < dictionary.size()) {
            current_string = dictionary[current_code];
        } else {
            // 处理特殊情况，当代码超出字典范围
            current_string = previous_string + previous_string[0];
        }
        
        result += current_string;
        
        if (dictionary.size() < max_dict_size_) {
            dictionary.push_back(previous_string + current_string[0]);
        }
        
        previous_string = current_string;
    }
    
    return result;
}