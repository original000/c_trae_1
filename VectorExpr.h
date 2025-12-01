#ifndef VECTOREXPR_H
#define VECTOREXPR_H

#include <type_traits>
#include <cstddef>
#include <cmath>

// 表达式模板基类
template <typename T, typename Expr>
class VectorExpr {
public:
    inline T operator[](size_t i) const {
        return static_cast<const Expr&>(*this)[i];
    }
    inline size_t size() const {
        return static_cast<const Expr&>(*this).size();
    }
};

// 向量类
template <typename T, size_t N>
class Vector : public VectorExpr<T, Vector<T, N>> {
private:
    T data[N];
public:
    // 构造函数
    Vector() = default;
    Vector(const Vector& other) = default;
    Vector(Vector&& other) = default;
    
    // 初始化列表构造函数
    template <typename... Args,
              typename = typename std::enable_if<sizeof...(Args) == N>::type>
    Vector(Args&&... args) : data{std::forward<Args>(args)...} {}
    
    // 赋值运算符
    Vector& operator=(const Vector& other) = default;
    Vector& operator=(Vector&& other) = default;
    
    // 从表达式赋值
    template <typename Expr>
    Vector& operator=(const VectorExpr<T, Expr>& expr) {
        const Expr& e = static_cast<const Expr&>(expr);
        static constexpr size_t UNROLL = 4;
        static constexpr size_t ALIGN = 64;
        
        // 使用循环展开
        for (size_t i = 0; i < N; i += UNROLL) {
            // 展开循环
            data[i] = e[i];
            if (i + 1 < N) data[i + 1] = e[i + 1];
            if (i + 2 < N) data[i + 2] = e[i + 2];
            if (i + 3 < N) data[i + 3] = e[i + 3];
        }
        return *this;
    }
    
    // 访问元素
    inline T operator[](size_t i) const {
        return data[i];
    }
    inline T& operator[](size_t i) {
        return data[i];
    }
    
    // 获取大小
    inline size_t size() const {
        return N;
    }
    
    // 切片操作
    template <size_t Start, size_t End>
    class Slice : public VectorExpr<T, Slice<Start, End>> {
    private:
        const Vector& vec;
    public:
        Slice(const Vector& v) : vec(v) {}
        inline T operator[](size_t i) const {
            return vec[Start + i];
        }
        inline size_t size() const {
            return End - Start;
        }
    };
    
    template <size_t Start, size_t End>
    Slice<Start, End> slice() const {
        static_assert(Start < End && End <= N, "Invalid slice range");
        return Slice<Start, End>(*this);
    }
    
    // Reduce操作
    template <typename Op = std::plus<T>>
    T reduce(T init = T()) const {
        T result = init;
        Op op;
        for (size_t i = 0; i < N; ++i) {
            result = op(result, data[i]);
        }
        return result;
    }
};

// 二元操作表达式
template <typename T, typename Op, typename Lhs, typename Rhs>
class BinaryExpr : public VectorExpr<T, BinaryExpr<T, Op, Lhs, Rhs>> {
private:
    const Lhs& lhs;
    const Rhs& rhs;
public:
    BinaryExpr(const Lhs& l, const Rhs& r) : lhs(l), rhs(r) {}
    inline T operator[](size_t i) const {
        return Op::apply(lhs[i], rhs[i]);
    }
    inline size_t size() const {
        return lhs.size();
    }
};

// 一元操作表达式
template <typename T, typename Op, typename Expr>
class UnaryExpr : public VectorExpr<T, UnaryExpr<T, Op, Expr>> {
private:
    const Expr& expr;
public:
    UnaryExpr(const Expr& e) : expr(e) {}
    inline T operator[](size_t i) const {
        return Op::apply(expr[i]);
    }
    inline size_t size() const {
        return expr.size();
    }
};

// 广播表达式（标量到向量）
template <typename T, typename Expr>
class BroadcastExpr : public VectorExpr<T, BroadcastExpr<T, Expr>> {
private:
    const Expr& expr;
    size_t n;
public:
    BroadcastExpr(const Expr& e, size_t size) : expr(e), n(size) {}
    inline T operator[](size_t i) const {
        return expr[0];
    }
    inline size_t size() const {
        return n;
    }
};

// 操作符定义

// 加法
struct AddOp {
    template <typename T>
    static inline T apply(const T& a, const T& b) {
        return a + b;
    }
};

template <typename T, typename Lhs, typename Rhs>
inline BinaryExpr<T, AddOp, Lhs, Rhs> operator+(const VectorExpr<T, Lhs>& lhs,
                                                       const VectorExpr<T, Rhs>& rhs) {
    return BinaryExpr<T, AddOp, Lhs, Rhs>(static_cast<const Lhs&>(lhs),
                                               static_cast<const Rhs&>(rhs));
}

// 减法
struct SubOp {
    template <typename T>
    static inline T apply(const T& a, const T& b) {
        return a - b;
    }
};

template <typename T, typename Lhs, typename Rhs>
inline BinaryExpr<T, SubOp, Lhs, Rhs> operator-(const VectorExpr<T, Lhs>& lhs,
                                                       const VectorExpr<T, Rhs>& rhs) {
    return BinaryExpr<T, SubOp, Lhs, Rhs>(static_cast<const Lhs&>(lhs),
                                               static_cast<const Rhs&>(rhs));
}

// 乘法
struct MulOp {
    template <typename T>
    static inline T apply(const T& a, const T& b) {
        return a * b;
    }
};

template <typename T, typename Lhs, typename Rhs>
inline BinaryExpr<T, MulOp, Lhs, Rhs> operator*(const VectorExpr<T, Lhs>& lhs,
                                                       const VectorExpr<T, Rhs>& rhs) {
    return BinaryExpr<T, MulOp, Lhs, Rhs>(static_cast<const Lhs&>(lhs),
                                               static_cast<const Rhs&>(rhs));
}

// 除法
struct DivOp {
    template <typename T>
    static inline T apply(const T& a, const T& b) {
        return a / b;
    }
};

template <typename T, typename Lhs, typename Rhs>
inline BinaryExpr<T, DivOp, Lhs, Rhs> operator/(const VectorExpr<T, Lhs>& lhs,
                                                       const VectorExpr<T, Rhs>& rhs) {
    return BinaryExpr<T, DivOp, Lhs, Rhs>(static_cast<const Lhs&>(lhs),
                                               static_cast<const Rhs&>(rhs));
}

// 标量操作符（左）
template <typename T, typename Rhs>
inline BinaryExpr<T, AddOp, Vector<T, 1>, Rhs> operator+(const T& lhs,
                                                               const VectorExpr<T, Rhs>& rhs) {
    Vector<T, 1> vec(lhs);
    return BinaryExpr<T, AddOp, Vector<T, 1>, Rhs>(vec, static_cast<const Rhs&>(rhs));
}

template <typename T, typename Rhs>
inline BinaryExpr<T, SubOp, Vector<T, 1>, Rhs> operator-(const T& lhs,
                                                               const VectorExpr<T, Rhs>& rhs) {
    Vector<T, 1> vec(lhs);
    return BinaryExpr<T, SubOp, Vector<T, 1>, Rhs>(vec, static_cast<const Rhs&>(rhs));
}

template <typename T, typename Rhs>
inline BinaryExpr<T, MulOp, Vector<T, 1>, Rhs> operator*(const T& lhs,
                                                               const VectorExpr<T, Rhs>& rhs) {
    Vector<T, 1> vec(lhs);
    return BinaryExpr<T, MulOp, Vector<T, 1>, Rhs>(vec, static_cast<const Rhs&>(rhs));
}

template <typename T, typename Rhs>
inline BinaryExpr<T, DivOp, Vector<T, 1>, Rhs> operator/(const T& lhs,
                                                               const VectorExpr<T, Rhs>& rhs) {
    Vector<T, 1> vec(lhs);
    return BinaryExpr<T, DivOp, Vector<T, 1>, Rhs>(vec, static_cast<const Rhs&>(rhs));
}

// 标量操作符（右）
template <typename T, typename Lhs>
inline BinaryExpr<T, AddOp, Lhs, Vector<T, 1>> operator+(const VectorExpr<T, Lhs>& lhs,
                                                               const T& rhs) {
    Vector<T, 1> vec(rhs);
    return BinaryExpr<T, AddOp, Lhs, Vector<T, 1>>(static_cast<const Lhs&>(lhs), vec);
}

template <typename T, typename Lhs>
inline BinaryExpr<T, SubOp, Lhs, Vector<T, 1>> operator-(const VectorExpr<T, Lhs>& lhs,
                                                               const T& rhs) {
    Vector<T, 1> vec(rhs);
    return BinaryExpr<T, SubOp, Lhs, Vector<T, 1>>(static_cast<const Lhs&>(lhs), vec);
}

template <typename T, typename Lhs>
inline BinaryExpr<T, MulOp, Lhs, Vector<T, 1>> operator*(const VectorExpr<T, Lhs>& lhs,
                                                               const T& rhs) {
    Vector<T, 1> vec(rhs);
    return BinaryExpr<T, MulOp, Lhs, Vector<T, 1>>(static_cast<const Lhs&>(lhs), vec);
}

template <typename T, typename Lhs>
inline BinaryExpr<T, DivOp, Lhs, Vector<T, 1>> operator/(const VectorExpr<T, Lhs>& lhs,
                                                               const T& rhs) {
    Vector<T, 1> vec(rhs);
    return BinaryExpr<T, DivOp, Lhs, Vector<T, 1>>(static_cast<const Lhs&>(lhs), vec);
}

// 一元操作符

// 正弦
struct SinOp {
    template <typename T>
    static inline T apply(const T& x) {
        return std::sin(x);
    }
};

template <typename T, typename Expr>
inline UnaryExpr<T, SinOp, Expr> sin(const VectorExpr<T, Expr>& expr) {
    return UnaryExpr<T, SinOp, Expr>(static_cast<const Expr&>(expr));
}

// 余弦
struct CosOp {
    template <typename T>
    static inline T apply(const T& x) {
        return std::cos(x);
    }
};

template <typename T, typename Expr>
inline UnaryExpr<T, CosOp, Expr> cos(const VectorExpr<T, Expr>& expr) {
    return UnaryExpr<T, CosOp, Expr>(static_cast<const Expr&>(expr));
}

// 正切
struct TanOp {
    template <typename T>
    static inline T apply(const T& x) {
        return std::tan(x);
    }
};

template <typename T, typename Expr>
inline UnaryExpr<T, TanOp, Expr> tan(const VectorExpr<T, Expr>& expr) {
    return UnaryExpr<T, TanOp, Expr>(static_cast<const Expr&>(expr));
}

// 指数
struct ExpOp {
    template <typename T>
    static inline T apply(const T& x) {
        return std::exp(x);
    }
};

template <typename T, typename Expr>
inline UnaryExpr<T, ExpOp, Expr> exp(const VectorExpr<T, Expr>& expr) {
    return UnaryExpr<T, ExpOp, Expr>(static_cast<const Expr&>(expr));
}

// 对数
struct LogOp {
    template <typename T>
    static inline T apply(const T& x) {
        return std::log(x);
    }
};

template <typename T, typename Expr>
inline UnaryExpr<T, LogOp, Expr> log(const VectorExpr<T, Expr>& expr) {
    return UnaryExpr<T, LogOp, Expr>(static_cast<const Expr&>(expr));
}

// 平方根
struct SqrtOp {
    template <typename T>
    static inline T apply(const T& x) {
        return std::sqrt(x);
    }
};

template <typename T, typename Expr>
inline UnaryExpr<T, SqrtOp, Expr> sqrt(const VectorExpr<T, Expr>& expr) {
    return UnaryExpr<T, SqrtOp, Expr>(static_cast<const Expr&>(expr));
}

// 幂
struct PowOp {
    template <typename T>
    static inline T apply(const T& a, const T& b) {
        return std::pow(a, b);
    }
};

template <typename T, typename Lhs, typename Rhs>
inline BinaryExpr<T, PowOp, Lhs, Rhs> pow(const VectorExpr<T, Lhs>& lhs,
                                               const VectorExpr<T, Rhs>& rhs) {
    return BinaryExpr<T, PowOp, Lhs, Rhs>(static_cast<const Lhs&>(lhs),
                                               static_cast<const Rhs&>(rhs));
}

// 绝对值
struct AbsOp {
    template <typename T>
    static inline T apply(const T& x) {
        return std::abs(x);
    }
};

template <typename T, typename Expr>
inline UnaryExpr<T, AbsOp, Expr> abs(const VectorExpr<T, Expr>& expr) {
    return UnaryExpr<T, AbsOp, Expr>(static_cast<const Expr&>(expr));
}

#endif // VECTOREXPR_H
