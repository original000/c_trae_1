#ifndef SIMPLE_JSON_H
#define SIMPLE_JSON_H

#include <cstdint>
#include <cstring>

namespace SimpleJson {
    
    // 编译期字符串比较
    template <std::size_t N1, std::size_t N2>
    constexpr bool str_eq(const char (&s1)[N1], const char (&s2)[N2]) {
        if (N1 != N2) return false;
        for (std::size_t i = 0; i < N1; ++i) {
            if (s1[i] != s2[i]) return false;
        }
        return true;
    }
    
    // 编译期跳过空白字符
    constexpr bool is_whitespace(char c) {
        return c == ' ' || c == '\t' || c == '\n' || c == '\r';
    }
    
    constexpr const char* skip_whitespace(const char* ptr) {
        while (is_whitespace(*ptr)) ptr++;
        return ptr;
    }
    
    // 编译期查找字段
    template <std::size_t N>
    constexpr const char* find_field(const char* json, const char (&name)[N]) {
        const char* ptr = json;
        
        while (*ptr) {
            ptr = skip_whitespace(ptr);
            if (*ptr == '}') break;
            
            // 查找字段名
            if (*ptr == '"') {
                ptr++;
                bool match = true;
                const char* field_name = ptr;
                
                for (std::size_t i = 0; i < N - 1; ++i) {
                    if (ptr[i] != name[i]) {
                        match = false;
                        break;
                    }
                }
                
                if (match && ptr[N - 1] == '"') {
                    ptr += N - 1 + 1; // 跳过字段名和引号
                    ptr = skip_whitespace(ptr);
                    if (*ptr == ':') {
                        ptr++;
                        ptr = skip_whitespace(ptr);
                        return ptr;
                    }
                }
                
                // 跳过当前字段
                while (*ptr && *ptr != '"') ptr++;
                if (*ptr) ptr++;
            } else {
                ptr++;
            }
            
            ptr = skip_whitespace(ptr);
            if (*ptr == ',') ptr++;
        }
        
        return nullptr;
    }
    
    // 编译期解析整数
    constexpr int parse_int(const char* ptr) {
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
    
    // 编译期解析布尔值
    constexpr bool parse_bool(const char* ptr) {
        return ptr[0] == 't' && ptr[1] == 'r' && ptr[2] == 'u' && ptr[3] == 'e';
    }
    
    // 编译期解析字符串
    template <std::size_t MaxLen>
    constexpr const char* parse_str(const char* ptr, char (&buf)[MaxLen]) {
        ptr++;
        std::size_t len = 0;
        
        while (*ptr != '"' && len < MaxLen - 1) {
            buf[len++] = *ptr++;
        }
        
        buf[len] = '\0';
        return buf;
    }
    
    // 编译期获取整数字段
    template <std::size_t N>
    constexpr int get_int(const char* json, const char (&name)[N]) {
        const char* field_ptr = find_field(json, name);
        if (!field_ptr) return 0;
        
        return parse_int(field_ptr);
    }
    
    // 编译期获取布尔字段
    template <std::size_t N>
    constexpr bool get_bool(const char* json, const char (&name)[N]) {
        const char* field_ptr = find_field(json, name);
        if (!field_ptr) return false;
        
        return parse_bool(field_ptr);
    }
    
    // 编译期获取字符串字段
    template <std::size_t N, std::size_t MaxLen>
    constexpr const char* get_str(const char* json, const char (&name)[N], char (&buf)[MaxLen]) {
        const char* field_ptr = find_field(json, name);
        if (!field_ptr) return "";
        
        return parse_str(field_ptr, buf);
    }
}

#endif // SIMPLE_JSON_H