#ifndef MACRO_JSON_H
#define MACRO_JSON_H

#include <cstdint>
#include <cstring>

namespace MacroJson {
    
    // 运行期跳过空白字符
    inline const char* skip_whitespace(const char* ptr) {
        while (*ptr && (*ptr == ' ' || *ptr == '\t' || *ptr == '\n' || *ptr == '\r')) {
            ptr++;
        }
        return ptr;
    }
    
    // 运行期查找字段值
    inline const char* find_field_value(const char* json, const char* field_name) {
        if (!json || !field_name) return nullptr;
        
        const char* ptr = json;
        
        // 简单实现：查找字段名的引号，然后找冒号
        while (*ptr) {
            // 找到字段名的开始引号
            if (*ptr == '"') {
                const char* field_start = ptr + 1;
                ptr++;
                
                // 跳过转义字符找到字段名的结束引号
                while (*ptr && !(*ptr == '"' && *(ptr - 1) != '\\')) {
                    ptr++;
                }
                
                if (*ptr == '"') {
                    std::size_t len = ptr - field_start;
                    
                    // 比较字段名
                    if (std::strncmp(field_start, field_name, len) == 0) {
                        // 找到字段名，跳过冒号和空白字符
                        ptr++;
                        ptr = skip_whitespace(ptr);
                        if (*ptr == ':') {
                            ptr = skip_whitespace(ptr + 1);
                            return ptr;
                        }
                    }
                }
            }
            ptr++;
        }
        return nullptr;
    }
    
    // 运行期解析整数
    inline int parse_int(const char* ptr) {
        bool neg = false;
        if (*ptr == '-') {
            neg = true;
            ptr++;
        }
        
        int res = 0;
        while (*ptr >= '0' && *ptr <= '9') {
            res = res * 10 + (*ptr - '0');
            ptr++;
        }
        
        return neg ? -res : res;
    }
    
    // 运行期解析布尔值
    inline bool parse_bool(const char* ptr) {
        return ptr[0] == 't' && ptr[1] == 'r' && ptr[2] == 'u' && ptr[3] == 'e';
    }
    
    // 运行期解析字符串
    inline const char* parse_str(const char* ptr, char* buf, std::size_t max_len) {
        ptr++;
        std::size_t len = 0;
        
        while (*ptr != '"' && len < max_len - 1) {
            buf[len++] = *ptr++;
        }
        
        buf[len] = '\0';
        return buf;
    }
    
    // 宏定义用于提取字段
    #define JSON_GET_INT(json, field_name) \
        MacroJson::parse_int(MacroJson::find_field_value(json, field_name))
        
    #define JSON_GET_BOOL(json, field_name) \
        MacroJson::parse_bool(MacroJson::find_field_value(json, field_name))
        
    #define JSON_GET_STR(json, field_name, buf, max_len) \
        MacroJson::parse_str(MacroJson::find_field_value(json, field_name), buf, max_len)
}

#endif // MACRO_JSON_H