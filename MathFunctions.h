#ifndef MATHFUNCTIONS_H
#define MATHFUNCTIONS_H

#include <cmath>

// 数学函数的实现，这些函数会被表达式模板调用

// 正弦函数
template <typename T>
inline T sin_func(const T& x) {
    return std::sin(x);
}

// 余弦函数
template <typename T>
inline T cos_func(const T& x) {
    return std::cos(x);
}

// 正切函数
template <typename T>
inline T tan_func(const T& x) {
    return std::tan(x);
}

// 指数函数
template <typename T>
inline T exp_func(const T& x) {
    return std::exp(x);
}

// 对数函数
template <typename T>
inline T log_func(const T& x) {
    return std::log(x);
}

// 平方根函数
template <typename T>
inline T sqrt_func(const T& x) {
    return std::sqrt(x);
}

// 幂函数
template <typename T>
inline T pow_func(const T& a, const T& b) {
    return std::pow(a, b);
}

// 绝对值函数
template <typename T>
inline T abs_func(const T& x) {
    return std::abs(x);
}

#endif // MATHFUNCTIONS_H
