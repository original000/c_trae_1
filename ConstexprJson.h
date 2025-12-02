#ifndef CONSTEXPR_JSON_H
#define CONSTEXPR_JSON_H

#include <cstdint>
#include <cstring>
#include <type_traits>

namespace ConstexprJson {
    
    // 编译期字符串处理
    template <std::size_t N>
    constexpr std::size_t str_len(const char (&)[N]) { return N - 1; }
    
    template <std::size_t N1, std::size_t N2>
    constexpr bool str_equal(const char (&s1)[N1], const char (&s2)[N2]) {
        if (N1 != N2) return false;
        for (std::size_t i = 0; i < N1; ++i) {
            if (s1[i] != s2[i]) return false;
        }
        return true;
    }
    
    template <std::size_t N>
    constexpr bool str_prefix(const char* s, const char (&prefix)[N]) {
        for (std::size_t i = 0; i < N - 1; ++i) {
            if (s[i] != prefix[i]) return false;
        }
        return true;
    }
    
    // 编译期空白字符处理
    constexpr bool is_whitespace(char c) {
        return c == ' ' || c == '\t' || c == '\n' || c == '\r';
    }
    
    constexpr void skip_whitespace(const char*& ptr) {
        while (is_whitespace(*ptr)) {
            ptr++;
        }
    }
    
    // 编译期数字解析
    template <typename T>
    constexpr T parse_number(const char*& ptr) {
        bool is_negative = false;
        if (*ptr == '-') {
            is_negative = true;
            ptr++;
        }
        
        T result = 0;
        while (*ptr >= '0' && *ptr <= '9') {
            result = result * 10 + (*ptr - '0');
            ptr++;
        }
        
        return is_negative ? -result : result;
    }
    
    // 编译期布尔值解析
    constexpr bool parse_bool(const char*& ptr) {
        if (str_prefix(ptr, "true")) {
            ptr += 4;
            return true;
        } else {
            ptr += 5;
            return false;
        }
    }
    
    // 编译期字符串解析
    template <std::size_t MaxLen>
    constexpr std::size_t parse_string(const char*& ptr, char (&buf)[MaxLen]) {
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
        return len;
    }
    
    // JSON 值类型
    enum class JsonType {
        Null,
        Bool,
        Int,
        Double,
        String,
        Object,
        Array
    };
    
    // JSON 值存储
    template <std::size_t MaxDepth = 10, std::size_t MaxStrLen = 100, std::size_t MaxFields = 20, std::size_t MaxElements = 50>
    struct JsonValue {
        JsonType type = JsonType::Null;
        
        union {
            bool bool_val;
            int int_val;
            double double_val;
            char str_val[MaxStrLen];
            struct { char name[MaxStrLen]; JsonValue value; } fields[MaxFields];
            JsonValue array[MaxElements];
        };
        
        std::size_t count = 0; // 用于对象字段计数或数组元素计数
    };
    
    // 递归解析器
    template <std::size_t MaxDepth = 10, std::size_t MaxStrLen = 100, std::size_t MaxFields = 20, std::size_t MaxElements = 50>
    constexpr JsonValue<MaxDepth, MaxStrLen, MaxFields, MaxElements> 
    parse_json_value(const char*& ptr, std::size_t depth = 0) {
        skip_whitespace(ptr);
        
        switch (*ptr) {
            case '{': return parse_json_object(ptr, depth + 1);
            case '[': return parse_json_array(ptr, depth + 1);
            case '"': return parse_json_string(ptr);
            case 't': case 'f': return parse_json_bool(ptr);
            case 'n': return parse_json_null(ptr);
            case '-': case '0': case '1': case '2': case '3': case '4':
            case '5': case '6': case '7': case '8': case '9': return parse_json_number(ptr);
            default: return JsonValue<>{};
        }
    }
    
    template <std::size_t MaxDepth = 10, std::size_t MaxStrLen = 100, std::size_t MaxFields = 20, std::size_t MaxElements = 50>
    constexpr JsonValue<MaxDepth, MaxStrLen, MaxFields, MaxElements>
    parse_json_object(const char*& ptr, std::size_t depth) {
        ptr++;
        JsonValue<MaxDepth, MaxStrLen, MaxFields, MaxElements> result;
        result.type = JsonType::Object;
        result.count = 0;
        
        skip_whitespace(ptr);
        while (*ptr != '}') {
            skip_whitespace(ptr);
            if (*ptr == '}') break;
            
            char name[MaxStrLen];
            parse_string(ptr, name);
            skip_whitespace(ptr);
            ptr++; // skip ':'
            
            auto value = parse_json_value<MaxDepth, MaxStrLen, MaxFields, MaxElements>(ptr, depth);
            
            if (result.count < MaxFields) {
                std::strncpy(result.fields[result.count].name, name, MaxStrLen - 1);
                result.fields[result.count].name[MaxStrLen - 1] = '\0';
                result.fields[result.count].value = value;
                result.count++;
            }
            
            skip_whitespace(ptr);
            if (*ptr == ',') {
                ptr++;
            }
        }
        
        ptr++;
        return result;
    }
    
    template <std::size_t MaxDepth = 10, std::size_t MaxStrLen = 100, std::size_t MaxFields = 20, std::size_t MaxElements = 50>
    constexpr JsonValue<MaxDepth, MaxStrLen, MaxFields, MaxElements>
    parse_json_array(const char*& ptr, std::size_t depth) {
        ptr++;
        JsonValue<MaxDepth, MaxStrLen, MaxFields, MaxElements> result;
        result.type = JsonType::Array;
        result.count = 0;
        
        skip_whitespace(ptr);
        while (*ptr != ']') {
            skip_whitespace(ptr);
            if (*ptr == ']') break;
            
            auto value = parse_json_value<MaxDepth, MaxStrLen, MaxFields, MaxElements>(ptr, depth);
            
            if (result.count < MaxElements) {
                result.array[result.count] = value;
                result.count++;
            }
            
            skip_whitespace(ptr);
            if (*ptr == ',') {
                ptr++;
            }
        }
        
        ptr++;
        return result;
    }
    
    template <std::size_t MaxDepth = 10, std::size_t MaxStrLen = 100, std::size_t MaxFields = 20, std::size_t MaxElements = 50>
    constexpr JsonValue<MaxDepth, MaxStrLen, MaxFields, MaxElements>
    parse_json_string(const char*& ptr) {
        JsonValue<MaxDepth, MaxStrLen, MaxFields, MaxElements> result;
        result.type = JsonType::String;
        parse_string(ptr, result.str_val);
        return result;
    }
    
    template <std::size_t MaxDepth = 10, std::size_t MaxStrLen = 100, std::size_t MaxFields = 20, std::size_t MaxElements = 50>
    constexpr JsonValue<MaxDepth, MaxStrLen, MaxFields, MaxElements>
    parse_json_bool(const char*& ptr) {
        JsonValue<MaxDepth, MaxStrLen, MaxFields, MaxElements> result;
        result.type = JsonType::Bool;
        result.bool_val = parse_bool(ptr);
        return result;
    }
    
    template <std::size_t MaxDepth = 10, std::size_t MaxStrLen = 100, std::size_t MaxFields = 20, std::size_t MaxElements = 50>
    constexpr JsonValue<MaxDepth, MaxStrLen, MaxFields, MaxElements>
    parse_json_null(const char*& ptr) {
        ptr += 4;
        return JsonValue<>{};
    }
    
    template <std::size_t MaxDepth = 10, std::size_t MaxStrLen = 100, std::size_t MaxFields = 20, std::size_t MaxElements = 50>
    constexpr JsonValue<MaxDepth, MaxStrLen, MaxFields, MaxElements>
    parse_json_number(const char*& ptr) {
        JsonValue<MaxDepth, MaxStrLen, MaxFields, MaxElements> result;
        
        const char* start = ptr;
        bool has_decimal = false;
        while (*ptr && (*ptr == '-' || (*ptr >= '0' && *ptr <= '9') || *ptr == '.')) {
            if (*ptr == '.') has_decimal = true;
            ptr++;
        }
        
        if (has_decimal) {
            result.type = JsonType::Double;
            result.double_val = parse_number<double>(start);
        } else {
            result.type = JsonType::Int;
            result.int_val = parse_number<int>(start);
        }
        
        return result;
    }
    
    // 类型映射和验证
    template <typename T>
    struct TypeConverter {
        static constexpr bool validate(const JsonValue<>& json) { return false; }
        static constexpr T convert(const JsonValue<>& json) { return T{}; }
    };
    
    template <>
    struct TypeConverter<bool> {
        static constexpr bool validate(const JsonValue<>& json) { return json.type == JsonType::Bool; }
        static constexpr bool convert(const JsonValue<>& json) { return json.bool_val; }
    };
    
    template <>
    struct TypeConverter<int> {
        static constexpr bool validate(const JsonValue<>& json) { return json.type == JsonType::Int; }
        static constexpr int convert(const JsonValue<>& json) { return json.int_val; }
    };
    
    template <>
    struct TypeConverter<double> {
        static constexpr bool validate(const JsonValue<>& json) { return json.type == JsonType::Double; }
        static constexpr double convert(const JsonValue<>& json) { return json.double_val; }
    };
    
    template <std::size_t N>
    struct TypeConverter<const char[N]> {
        static constexpr bool validate(const JsonValue<>& json) { return json.type == JsonType::String; }
        static constexpr const char* convert(const JsonValue<>& json) { return json.str_val; }
    };
    
    // 结构体字段信息
    template <typename T, typename FieldType, FieldType T::*FieldPtr, const char* FieldName>
    struct FieldInfo {
        using ValueType = FieldType;
        static constexpr FieldType T::*ptr = FieldPtr;
        static constexpr const char* name = FieldName;
        
        static constexpr bool validate(const JsonValue<>& json) {
            for (std::size_t i = 0; i < json.count; ++i) {
                if (str_equal(json.fields[i].name, FieldName)) {
                    return TypeConverter<ValueType>::validate(json.fields[i].value);
                }
            }
            return false;
        }
        
        static constexpr void convert(T& obj, const JsonValue<>& json) {
            for (std::size_t i = 0; i < json.count; ++i) {
                if (str_equal(json.fields[i].name, FieldName)) {
                    obj.*ptr = TypeConverter<ValueType>::convert(json.fields[i].value);
                    return;
                }
            }
        }
    };
    
    // 结构体映射
    template <typename T, typename... Fields>
    struct StructMapper {
        static constexpr bool validate(const JsonValue<>& json) {
            return (Fields::validate(json) && ...);
        }
        
        static constexpr T convert(const JsonValue<>& json) {
            T obj{};
            (Fields::convert(obj, json), ...);
            return obj;
        }
    };
    
    // 编译期错误信息
    template <bool Condition, const char* Message>
    struct static_assert_helper {
        static constexpr bool value = Condition;
        static constexpr const char* message = Message;
    };
    
    // 主解析函数
    template <typename T, std::size_t MaxDepth = 10, std::size_t MaxStrLen = 100, std::size_t MaxFields = 20, std::size_t MaxElements = 50>
    constexpr T parse(const char* json) {
        const char* ptr = json;
        auto json_value = parse_json_value<MaxDepth, MaxStrLen, MaxFields, MaxElements>(ptr);
        
        static_assert(TypeConverter<T>::validate(json_value), "JSON type validation failed");
        return TypeConverter<T>::convert(json_value);
    }
}

#endif // CONSTEXPR_JSON_H