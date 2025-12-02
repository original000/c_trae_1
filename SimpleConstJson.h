#ifndef SIMPLE_CONST_JSON_H
#define SIMPLE_CONST_JSON_H

#include <cstdint>
#include <cstring>

namespace SimpleConstJson {
    
    // 编译期字符串比较
    template <std::size_t N1, std::size_t N2>
    constexpr bool str_eq(const char (&s1)[N1], const char (&s2)[N2]) {
        if (N1 != N2) return false;
        for (std::size_t i = 0; i < N1; ++i) {
            if (s1[i] != s2[i]) return false;
        }
        return true;
    }
    
    // 编译期检查字符串是否包含子串
    template <std::size_t N1, std::size_t N2>
    constexpr bool str_contains(const char (&s1)[N1], const char (&s2)[N2]) {
        for (std::size_t i = 0; i <= N1 - N2; ++i) {
            bool found = true;
            for (std::size_t j = 0; j < N2; ++j) {
                if (s1[i + j] != s2[j]) {
                    found = false;
                    break;
                }
            }
            if (found) return true;
        }
        return false;
    }
    
    // 编译期验证 JSON 结构的简单检查
    template <std::size_t N>
    constexpr bool has_field(const char (&json)[N], const char* field_name) {
        // 简单检查字段名是否存在于 JSON 字符串中
        // 注意：这不是完整的 JSON 解析，但能进行基本的编译期检查
        
        std::size_t field_len = 0;
        while (field_name[field_len]) field_len++;
        
        for (std::size_t i = 0; i < N; ++i) {
            if (json[i] == '"' && json[i + 1] == field_name[0]) {
                // 检查是否匹配完整的字段名
                bool match = true;
                for (std::size_t j = 0; j < field_len; ++j) {
                    if (json[i + 1 + j] != field_name[j]) {
                        match = false;
                        break;
                    }
                }
                
                if (match && (json[i + 1 + field_len] == '"' || json[i + 1 + field_len] == ':')) {
                    return true;
                }
            }
        }
        return false;
    }
    
    // 运行期跳过空白字符
    inline const char* skip_whitespace(const char* ptr) {
        while (*ptr && (*ptr == ' ' || *ptr == '\t' || *ptr == '\n' || *ptr == '\r')) {
            ptr++;
        }
        return ptr;
    }
    
    // 运行期查找字段值
    inline const char* find_field_value(const char* json, const char* field_name) {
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
                    std::size_t len = 0;
                    const char* start = ptr;
                    while (*ptr && *ptr != '"') ptr++;
                    len = ptr - start;
                    
                    if (std::strncmp(start, field_name, len) == 0) {
                        // 找到字段名，跳过冒号和空白字符
                        ptr = skip_whitespace(ptr + 1);
                        if (*ptr == ':') {
                            ptr = skip_whitespace(ptr + 1);
                            return ptr;
                        }
                    }
                }
                ptr++;
            }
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
    
    // 运行期获取整数字段
    inline int get_int(const char* json, const char* field_name) {
        const char* value_ptr = find_field_value(json, field_name);
        if (!value_ptr) return 0;
        
        return parse_int(value_ptr);
    }
    
    // 运行期获取布尔字段
    inline bool get_bool(const char* json, const char* field_name) {
        const char* value_ptr = find_field_value(json, field_name);
        if (!value_ptr) return false;
        
        return parse_bool(value_ptr);
    }
    
    // 运行期获取字符串字段
    inline const char* get_str(const char* json, const char* field_name, char* buf, std::size_t max_len) {
        const char* value_ptr = find_field_value(json, field_name);
        if (!value_ptr) return "";
        
        return parse_str(value_ptr, buf, max_len);
    }
}

#endif // SIMPLE_CONST_JSON_H