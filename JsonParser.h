#ifndef JSON_PARSER_H
#define JSON_PARSER_H

#include <cstdint>
#include <cstring>
#include <stdexcept>

namespace Json {
    
    // 编译期字符串比较
    template <std::size_t N1, std::size_t N2>
    constexpr bool str_equal(const char (&s1)[N1], const char (&s2)[N2]) {
        if (N1 != N2) return false;
        for (std::size_t i = 0; i < N1; ++i) {
            if (s1[i] != s2[i]) return false;
        }
        return true;
    }
    
    // 编译期字符串长度
    template <std::size_t N>
    constexpr std::size_t str_len(const char (&)[N]) { return N - 1; }
    
    // 编译期字符匹配
    constexpr bool is_whitespace(char c) {
        return c == ' ' || c == '\t' || c == '\n' || c == '\r';
    }
    
    // 编译期转义字符处理
    constexpr char unescape(char c) {
        switch(c) {
            case 'n': return '\n';
            case 't': return '\t';
            case 'r': return '\r';
            case '\': return '\\';
            case '"': return '"';
            default: return c;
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
                buf[len++] = unescape(*ptr++);
            } else {
                buf[len++] = *ptr++;
            }
        }
        
        ptr++;
        buf[len] = '\0';
        return len;
    }
    
    // 编译期跳过空白字符
    constexpr void skip_whitespace(const char*& ptr) {
        while (is_whitespace(*ptr)) {
            ptr++;
        }
    }
    
    // JSON 类型标签
    enum class TypeTag {
        Null,
        Bool,
        Number,
        String,
        Array,
        Object
    };
    
    // 通用 JSON 值基类
    template <std::size_t MaxDepth = 10, std::size_t MaxStrLen = 100>
    class Value {
    public:
        TypeTag type = TypeTag::Null;
        
        union {
            bool bool_val;
            double num_val;
            char str_val[MaxStrLen];
        };
        
        Value() = default;
        
        explicit Value(bool b) : type(TypeTag::Bool), bool_val(b) {}
        explicit Value(double n) : type(TypeTag::Number), num_val(n) {}
        explicit Value(const char* s) : type(TypeTag::String) {
            std::strncpy(str_val, s, MaxStrLen - 1);
            str_val[MaxStrLen - 1] = '\0';
        }
    };
    
    // JSON 对象
    template <std::size_t MaxFields = 20, std::size_t MaxDepth = 10, std::size_t MaxStrLen = 100>
    class Object {
    public:
        struct Field {
            char name[MaxStrLen];
            Value<MaxDepth, MaxStrLen> value;
        };
        
        Field fields[MaxFields];
        std::size_t field_count = 0;
        
        template <std::size_t N>
        constexpr const Value<MaxDepth, MaxStrLen>* find(const char (&name)[N]) const {
            for (std::size_t i = 0; i < field_count; ++i) {
                if (str_equal(fields[i].name, name)) {
                    return &fields[i].value;
                }
            }
            return nullptr;
        }
        
        template <std::size_t N>
        constexpr void add(const char (&name)[N], Value<MaxDepth, MaxStrLen> value) {
            if (field_count < MaxFields) {
                std::strncpy(fields[field_count].name, name, MaxStrLen - 1);
                fields[field_count].name[MaxStrLen - 1] = '\0';
                fields[field_count].value = value;
                field_count++;
            }
        }
    };
    
    // JSON 数组
    template <std::size_t MaxElements = 50, std::size_t MaxDepth = 10, std::size_t MaxStrLen = 100>
    class Array {
    public:
        Value<MaxDepth, MaxStrLen> elements[MaxElements];
        std::size_t element_count = 0;
        
        constexpr void add(Value<MaxDepth, MaxStrLen> value) {
            if (element_count < MaxElements) {
                elements[element_count++] = value;
            }
        }
        
        constexpr const Value<MaxDepth, MaxStrLen>& operator[](std::size_t index) const {
            return elements[index];
        }
    };
    
    // 递归 JSON 解析器
    template <std::size_t MaxDepth = 10, std::size_t MaxStrLen = 100, std::size_t MaxFields = 20, std::size_t MaxElements = 50>
    constexpr Value<MaxDepth, MaxStrLen> parse_value(const char*& ptr) {
        skip_whitespace(ptr);
        
        switch (*ptr) {
            case '{': return parse_object(ptr);
            case '[': return parse_array(ptr);
            case '"': {
                char buf[MaxStrLen];
                parse_string(ptr, buf);
                return Value<MaxDepth, MaxStrLen>(buf);
            }
            case 't':
            case 'f': return Value<MaxDepth, MaxStrLen>(parse_bool(ptr));
            case 'n': {
                ptr += 4; // "null"
                return Value<MaxDepth, MaxStrLen>();
            }
            default: return Value<MaxDepth, MaxStrLen>(parse_number<double>(ptr));
        }
    }
    
    template <std::size_t MaxDepth = 10, std::size_t MaxStrLen = 100, std::size_t MaxFields = 20, std::size_t MaxElements = 50>
    constexpr Value<MaxDepth, MaxStrLen> parse_object(const char*& ptr) {
        ptr++;
        Object<MaxFields, MaxDepth, MaxStrLen> obj;
        
        skip_whitespace(ptr);
        while (*ptr != '}') {
            skip_whitespace(ptr);
            if (*ptr == '}') break;
            
            char name[MaxStrLen];
            parse_string(ptr, name);
            skip_whitespace(ptr);
            ptr++; // skip ':'
            
            auto value = parse_value<MaxDepth, MaxStrLen, MaxFields, MaxElements>(ptr);
            obj.add(name, value);
            
            skip_whitespace(ptr);
            if (*ptr == ',') {
                ptr++;
            }
        }
        
        ptr++;
        return Value<MaxDepth, MaxStrLen>(); // 简化处理
    }
    
    template <std::size_t MaxDepth = 10, std::size_t MaxStrLen = 100, std::size_t MaxFields = 20, std::size_t MaxElements = 50>
    constexpr Value<MaxDepth, MaxStrLen> parse_array(const char*& ptr) {
        ptr++;
        Array<MaxElements, MaxDepth, MaxStrLen> arr;
        
        skip_whitespace(ptr);
        while (*ptr != ']') {
            skip_whitespace(ptr);
            if (*ptr == ']') break;
            
            auto value = parse_value<MaxDepth, MaxStrLen, MaxFields, MaxElements>(ptr);
            arr.add(value);
            
            skip_whitespace(ptr);
            if (*ptr == ',') {
                ptr++;
            }
        }
        
        ptr++;
        return Value<MaxDepth, MaxStrLen>(); // 简化处理
    }
    
    // 编译期 JSON 解析主函数
    template <typename T, std::size_t MaxDepth = 10, std::size_t MaxStrLen = 100, std::size_t MaxFields = 20, std::size_t MaxElements = 50>
    constexpr T parse(const char* json) {
        const char* ptr = json;
        return T(); // 简化处理，需要根据 T 类型进行映射
    }
    
    // 类型映射和验证
    template <typename T>
    struct TypeMapper;
    
    template <>
    struct TypeMapper<bool> {
        static constexpr TypeTag tag = TypeTag::Bool;
        static constexpr bool is_valid(const Value<>& v) { return v.type == tag; }
        static constexpr bool get(const Value<>& v) { return v.bool_val; }
    };
    
    template <>
    struct TypeMapper<int> {
        static constexpr TypeTag tag = TypeTag::Number;
        static constexpr bool is_valid(const Value<>& v) { return v.type == tag; }
        static constexpr int get(const Value<>& v) { return static_cast<int>(v.num_val); }
    };
    
    template <>
    struct TypeMapper<double> {
        static constexpr TypeTag tag = TypeTag::Number;
        static constexpr bool is_valid(const Value<>& v) { return v.type == tag; }
        static constexpr double get(const Value<>& v) { return v.num_val; }
    };
    
    template <std::size_t N>
    struct TypeMapper<const char[N]> {
        static constexpr TypeTag tag = TypeTag::String;
        static constexpr bool is_valid(const Value<>& v) { return v.type == tag; }
        static constexpr const char* get(const Value<>& v) { return v.str_val; }
    };
    
    // 用户定义结构体的类型映射
    template <typename T>
    struct TypeMapper<T*> {
        static constexpr TypeTag tag = TypeTag::Object;
        static constexpr bool is_valid(const Value<>& v) { return v.type == tag; }
        static constexpr T* get(const Value<>& v) { return nullptr; }
    };
}

#endif // JSON_PARSER_H