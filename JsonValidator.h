#ifndef JSON_VALIDATOR_H
#define JSON_VALIDATOR_H

#include <cstdint>
#include <cstring>

namespace JsonValidator {
    
    // 编译期字符串比较
    template <std::size_t N1, std::size_t N2>
    constexpr bool str_eq(const char (&s1)[N1], const char (&s2)[N2]) {
        if (N1 != N2) return false;
        for (std::size_t i = 0; i < N1; ++i) {
            if (s1[i] != s2[i]) return false;
        }
        return true;
    }
    
    // 运行期字符串比较
    inline bool str_eq(const char* s1, const char* s2) {
        while (*s1 && *s2) {
            if (*s1 != *s2) return false;
            s1++;
            s2++;
        }
        return *s1 == *s2;
    }
    
    // 编译期跳过空白字符
    constexpr bool is_whitespace(char c) {
        return c == ' ' || c == '\t' || c == '\n' || c == '\r';
    }
    
    // 编译期检查字段是否存在
    template <std::size_t N>
    constexpr bool has_field(const char* json, const char (&name)[N]) {
        const char* ptr = json;
        bool in_string = false;
        
        while (*ptr) {
            if (in_string) {
                if (*ptr == '"' && *(ptr - 1) != '\\') {
                    in_string = false;
                }
                ptr++;
            } else {
                if (*ptr == '"') {
                    in_string = true;
                    ptr++;
                    
                    // 检查字段名
                    bool match = true;
                    for (std::size_t i = 0; i < N - 1; ++i) {
                        if (ptr[i] != name[i]) {
                            match = false;
                            break;
                        }
                    }
                    
                    if (match && ptr[N - 1] == '"') {
                        return true;
                    }
                }
                ptr++;
            }
        }
        return false;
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
    
    // 运行期查找字段值的起始位置
    template <std::size_t N>
    inline const char* find_field_value(const char* json, const char (&name)[N]) {
        const char* ptr = json;
        bool in_string = false;
        
        while (*ptr) {
            if (in_string) {
                if (*ptr == '"' && *(ptr - 1) != '\\') {
                    in_string = false;
                }
                ptr++;
            } else {
                if (*ptr == '"') {
                    in_string = true;
                    ptr++;
                    
                    // 检查字段名
                    bool match = true;
                    for (std::size_t i = 0; i < N - 1; ++i) {
                        if (ptr[i] != name[i]) {
                            match = false;
                            break;
                        }
                    }
                    
                    if (match && ptr[N - 1] == '"') {
                        ptr += N - 1 + 1; // 跳过字段名和引号
                        
                        // 跳过冒号和空白字符
                        while (*ptr != ':' && *ptr) ptr++;
                        if (*ptr) ptr++;
                        while (is_whitespace(*ptr)) ptr++;
                        
                        return ptr;
                    }
                }
                ptr++;
            }
        }
        return nullptr;
    }
    
    // 运行期获取整数字段
    template <std::size_t N>
    inline int get_int(const char* json, const char (&name)[N]) {
        const char* value_ptr = find_field_value(json, name);
        if (!value_ptr) return 0;
        
        return parse_int(value_ptr);
    }
    
    // 运行期获取布尔字段
    template <std::size_t N>
    inline bool get_bool(const char* json, const char (&name)[N]) {
        const char* value_ptr = find_field_value(json, name);
        if (!value_ptr) return false;
        
        return parse_bool(value_ptr);
    }
    
    // 运行期获取字符串字段
    template <std::size_t N>
    inline const char* get_str(const char* json, const char (&name)[N], char* buf, std::size_t max_len) {
        const char* value_ptr = find_field_value(json, name);
        if (!value_ptr) return "";
        
        return parse_str(value_ptr, buf, max_len);
    }
    
    // 编译期验证宏
    #define JSON_REQUIRE_FIELD(json, field_name) \
    static_assert(JsonValidator::has_field(json, field_name), "JSON missing required field: " #field_name)
};

#endif // JSON_VALIDATOR_H