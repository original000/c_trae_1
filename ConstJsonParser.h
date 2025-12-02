#ifndef CONST_JSON_PARSER_H
#define CONST_JSON_PARSER_H

#include <cstdint>
#include <cstring>

namespace ConstJson {
    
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
    
    // 编译期数字解析
    template <typename T>
    constexpr T parse_num(const char*& ptr) {
        bool neg = *ptr == '-';
        if (neg) ptr++;
        
        T res = 0;
        while (*ptr >= '0' && *ptr <= '9') {
            res = res * 10 + (*ptr - '0');
            ptr++;
        }
        
        if (*ptr == '.') {
            ptr++;
            T frac = 0.1;
            while (*ptr >= '0' && *ptr <= '9') {
                res += (*ptr - '0') * frac;
                frac *= 0.1;
                ptr++;
            }
        }
        
        return neg ? -res : res;
    }
    
    // 编译期布尔值解析
    constexpr bool parse_bool(const char*& ptr) {
        if (*ptr == 't') {
            ptr += 4; // "true"
            return true;
        } else {
            ptr += 5; // "false"
            return false;
        }
    }
    
    // 编译期字符串解析
    template <std::size_t MaxLen>
    constexpr const char* parse_str(const char*& ptr, char (&buf)[MaxLen]) {
        ptr++;
        std::size_t len = 0;
        
        while (*ptr != '"' && len < MaxLen - 1) {
            if (*ptr == '\\') {
                ptr++;
                switch (*ptr) {
                    case 'n': buf[len++] = '\n'; break;
                    case 't': buf[len++] = '\t'; break;
                    case 'r': buf[len++] = '\r'; break;
                    default: buf[len++] = *ptr; break;
                }
                ptr++;
            } else {
                buf[len++] = *ptr++;
            }
        }
        
        ptr++;
        buf[len] = '\0';
        return buf;
    }
    
    // 简单的 JSON 对象字段
    template <std::size_t MaxStrLen = 100>
    struct JsonField {
        char name[MaxStrLen];
        enum { STRING, INT, BOOL, DOUBLE } type;
        union {
            char str_val[MaxStrLen];
            int int_val;
            bool bool_val;
            double double_val;
        };
    };
    
    // 简单的 JSON 对象
    template <std::size_t MaxFields = 20, std::size_t MaxStrLen = 100>
    struct JsonObj {
        JsonField<MaxStrLen> fields[MaxFields];
        std::size_t count = 0;
        
        template <std::size_t N>
        constexpr const JsonField<MaxStrLen>* find(const char (&name)[N]) const {
            for (std::size_t i = 0; i < count; ++i) {
                if (str_eq(fields[i].name, name)) {
                    return &fields[i];
                }
            }
            return nullptr;
        }
    };
    
    // 解析 JSON 对象
    template <std::size_t MaxFields = 20, std::size_t MaxStrLen = 100>
    constexpr JsonObj<MaxFields, MaxStrLen> parse_obj(const char* json) {
        const char* ptr = json;
        ptr = skip_whitespace(ptr);
        
        if (*ptr != '{') {
            return {};
        }
        ptr++;
        
        JsonObj<MaxFields, MaxStrLen> result;
        result.count = 0;
        
        ptr = skip_whitespace(ptr);
        while (*ptr != '}') {
            ptr = skip_whitespace(ptr);
            if (*ptr == '}') break;
            
            char name[MaxStrLen];
            parse_str(ptr, name);
            ptr = skip_whitespace(ptr);
            ptr++; // skip ':'
            
            ptr = skip_whitespace(ptr);
            
            if (result.count < MaxFields) {
                std::strncpy(result.fields[result.count].name, name, MaxStrLen - 1);
                result.fields[result.count].name[MaxStrLen - 1] = '\0';
                
                if (*ptr == '"') {
                    result.fields[result.count].type = JsonField<MaxStrLen>::STRING;
                    parse_str(ptr, result.fields[result.count].str_val);
                } else if (*ptr == 't' || *ptr == 'f') {
                    result.fields[result.count].type = JsonField<MaxStrLen>::BOOL;
                    result.fields[result.count].bool_val = parse_bool(ptr);
                } else if (*ptr == '-' || (*ptr >= '0' && *ptr <= '9')) {
                    const char* num_start = ptr;
                    bool is_double = false;
                    while (*ptr && (*ptr == '-' || (*ptr >= '0' && *ptr <= '9') || *ptr == '.')) {
                        if (*ptr == '.') is_double = true;
                        ptr++;
                    }
                    
                    if (is_double) {
                        result.fields[result.count].type = JsonField<MaxStrLen>::DOUBLE;
                        result.fields[result.count].double_val = parse_num<double>(num_start);
                    } else {
                        result.fields[result.count].type = JsonField<MaxStrLen>::INT;
                        result.fields[result.count].int_val = parse_num<int>(num_start);
                    }
                }
                
                result.count++;
            }
            
            ptr = skip_whitespace(ptr);
            if (*ptr == ',') {
                ptr++;
            }
        }
        
        return result;
    }
    
    // 编译期验证宏
    #define JSON_VALIDATE_FIELD(obj, field_name, expected_type) \
        static_assert(obj.find(field_name) != nullptr, "Field " #field_name " not found"); \
        static_assert(obj.find(field_name)->type == JsonField<>::expected_type, "Field " #field_name " wrong type")
    
    // 编译期提取宏
    #define JSON_GET_FIELD(obj, field_name, type) \
        (obj.find(field_name)->type##_val)
};

#endif // CONST_JSON_PARSER_H