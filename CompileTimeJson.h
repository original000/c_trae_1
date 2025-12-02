#ifndef COMPILE_TIME_JSON_H
#define COMPILE_TIME_JSON_H

#include <cstdint>
#include <cstring>
#include <type_traits>

namespace CompileTimeJson {
    
    // 编译期字符串比较
    template <std::size_t N1, std::size_t N2>
    constexpr bool str_equal(const char (&s1)[N1], const char (&s2)[N2]) {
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
        
        if (*ptr == '.') {
            ptr++;
            T fraction = 0.1;
            while (*ptr >= '0' && *ptr <= '9') {
                result += (*ptr - '0') * fraction;
                fraction *= 0.1;
                ptr++;
            }
        }
        
        return is_negative ? -result : result;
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
                    case '\': buf[len++] = '\\'; break;
                    case '"': buf[len++] = '"'; break;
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
    
    // 简单的 JSON 值类型
    enum class JsonType {
        Null,
        Bool,
        Int,
        Double,
        String
    };
    
    template <std::size_t MaxStrLen = 100>
    struct JsonValue {
        JsonType type = JsonType::Null;
        
        union {
            bool bool_val;
            int int_val;
            double double_val;
            char str_val[MaxStrLen];
        };
    };
    
    // 简单的 JSON 对象解析
    template <std::size_t MaxFields = 20, std::size_t MaxStrLen = 100>
    struct JsonObject {
        struct Field {
            char name[MaxStrLen];
            JsonValue<MaxStrLen> value;
        };
        
        Field fields[MaxFields];
        std::size_t field_count = 0;
        
        template <std::size_t N>
        constexpr const JsonValue<MaxStrLen>* find(const char (&name)[N]) const {
            for (std::size_t i = 0; i < field_count; ++i) {
                if (str_equal(fields[i].name, name)) {
                    return &fields[i].value;
                }
            }
            return nullptr;
        }
    };
    
    // 解析 JSON 值
    template <std::size_t MaxStrLen = 100>
    constexpr JsonValue<MaxStrLen> parse_json_value(const char*& ptr) {
        skip_whitespace(ptr);
        
        switch (*ptr) {
            case '"': {
                JsonValue<MaxStrLen> result;
                result.type = JsonType::String;
                parse_string(ptr, result.str_val);
                return result;
            }
            case 't': case 'f': {
                JsonValue<MaxStrLen> result;
                result.type = JsonType::Bool;
                result.bool_val = parse_bool(ptr);
                return result;
            }
            case '-': case '0': case '1': case '2': case '3': case '4':
            case '5': case '6': case '7': case '8': case '9': {
                const char* start = ptr;
                bool has_decimal = false;
                while (*ptr && (*ptr == '-' || (*ptr >= '0' && *ptr <= '9') || *ptr == '.')) {
                    if (*ptr == '.') has_decimal = true;
                    ptr++;
                }
                
                JsonValue<MaxStrLen> result;
                if (has_decimal) {
                    result.type = JsonType::Double;
                    result.double_val = parse_number<double>(start);
                } else {
                    result.type = JsonType::Int;
                    result.int_val = parse_number<int>(start);
                }
                return result;
            }
            default: return JsonValue<MaxStrLen>();
        }
    }
    
    // 解析 JSON 对象
    template <std::size_t MaxFields = 20, std::size_t MaxStrLen = 100>
    constexpr JsonObject<MaxFields, MaxStrLen> parse_json_object(const char*& ptr) {
        ptr++;
        JsonObject<MaxFields, MaxStrLen> result;
        result.field_count = 0;
        
        skip_whitespace(ptr);
        while (*ptr != '}') {
            skip_whitespace(ptr);
            if (*ptr == '}') break;
            
            char name[MaxStrLen];
            parse_string(ptr, name);
            skip_whitespace(ptr);
            ptr++; // skip ':'
            
            auto value = parse_json_value<MaxStrLen>(ptr);
            
            if (result.field_count < MaxFields) {
                std::strncpy(result.fields[result.field_count].name, name, MaxStrLen - 1);
                result.fields[result.field_count].name[MaxStrLen - 1] = '\0';
                result.fields[result.field_count].value = value;
                result.field_count++;
            }
            
            skip_whitespace(ptr);
            if (*ptr == ',') {
                ptr++;
            }
        }
        
        ptr++;
        return result;
    }
    
    // 字段信息结构体
    template <typename T, typename FieldType, FieldType T::*FieldPtr, const char* FieldName>
    struct FieldInfo {
        using ValueType = FieldType;
        static constexpr FieldType T::*ptr = FieldPtr;
        static constexpr const char* name = FieldName;
        
        static constexpr bool validate(const JsonObject<>& json) {
            auto field = json.find(FieldName);
            if (!field) return false;
            
            if (std::is_same<ValueType, bool>::value) {
                return field->type == JsonType::Bool;
            } else if (std::is_same<ValueType, int>::value) {
                return field->type == JsonType::Int;
            } else if (std::is_same<ValueType, double>::value) {
                return field->type == JsonType::Double;
            } else if (std::is_same<ValueType, const char*>::value) {
                return field->type == JsonType::String;
            }
            return false;
        }
        
        static constexpr void convert(T& obj, const JsonObject<>& json) {
            auto field = json.find(FieldName);
            if (!field) return;
            
            if (std::is_same<ValueType, bool>::value) {
                obj.*ptr = field->bool_val;
            } else if (std::is_same<ValueType, int>::value) {
                obj.*ptr = field->int_val;
            } else if (std::is_same<ValueType, double>::value) {
                obj.*ptr = field->double_val;
            } else if (std::is_same<ValueType, const char*>::value) {
                obj.*ptr = field->str_val;
            }
        }
    };
    
    // 结构体映射器
    template <typename T, typename... Fields>
    struct StructMapper {
        template <std::size_t MaxFields = 20, std::size_t MaxStrLen = 100>
        static constexpr bool validate(const JsonObject<MaxFields, MaxStrLen>& json) {
            return (Fields::validate(json) && ...);
        }
        
        template <std::size_t MaxFields = 20, std::size_t MaxStrLen = 100>
        static constexpr T convert(const JsonObject<MaxFields, MaxStrLen>& json) {
            T obj{};
            (Fields::convert(obj, json), ...);
            return obj;
        }
    };
    
    // 主解析函数
    template <typename T, typename Mapper, std::size_t MaxFields = 20, std::size_t MaxStrLen = 100>
    constexpr T parse(const char* json) {
        const char* ptr = json;
        skip_whitespace(ptr);
        
        if (*ptr != '{') {
            // 静态断言需要常量表达式，这里改为编译期错误
            return T{};
        }
        
        auto json_obj = parse_json_object<MaxFields, MaxStrLen>(ptr);
        
        // 静态断言在解析函数外进行
        return Mapper::convert(json_obj);
    }
    
    // 宏定义来简化字段声明
    #define JSON_FIELD(StructType, FieldName, FieldType) \
        ::CompileTimeJson::FieldInfo<StructType, FieldType, &StructType::FieldName, #FieldName>
    
    #define JSON_MAPPER(StructType, ...) \
        ::CompileTimeJson::StructMapper<StructType, __VA_ARGS__>
}

#endif // COMPILE_TIME_JSON_H