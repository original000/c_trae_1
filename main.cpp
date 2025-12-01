#include <iostream>
#include <chrono>
#include "VectorExpr.h"

using namespace std;
using namespace std::chrono;

// 定义向量大小
constexpr size_t VECTOR_SIZE = 10000;

// 测试函数：计算 (a+b)*(c-d)+sin(e) 100次
void test_expression_template() {
    // 创建测试向量
    Vector<double, VECTOR_SIZE> a, b, c, d, e, result;
    
    // 初始化向量
    for (size_t i = 0; i < VECTOR_SIZE; ++i) {
        a[i] = i * 0.01;
        b[i] = (i + 1) * 0.01;
        c[i] = (i + 2) * 0.01;
        d[i] = (i + 3) * 0.01;
        e[i] = (i + 4) * 0.01;
    }
    
    // 开始计时
    auto start = high_resolution_clock::now();
    
    // 计算100次
    for (int iter = 0; iter < 100; ++iter) {
        result = (a + b) * (c - d) + sin(e);
    }
    
    // 结束计时
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(end - start).count();
    
    // 输出结果和时间
    cout << "Expression Template Test:" << endl;
    cout << "Result[0]: " << result[0] << endl;
    cout << "Result[1000]: " << result[1000] << endl;
    cout << "Time taken: " << duration << " ms" << endl;
}

// 传统方法测试：计算 (a+b)*(c-d)+sin(e) 100次
void test_traditional_method() {
    // 创建测试数组
    double a[VECTOR_SIZE], b[VECTOR_SIZE], c[VECTOR_SIZE], d[VECTOR_SIZE], e[VECTOR_SIZE], result[VECTOR_SIZE];
    
    // 初始化数组
    for (size_t i = 0; i < VECTOR_SIZE; ++i) {
        a[i] = i * 0.01;
        b[i] = (i + 1) * 0.01;
        c[i] = (i + 2) * 0.01;
        d[i] = (i + 3) * 0.01;
        e[i] = (i + 4) * 0.01;
    }
    
    // 开始计时
    auto start = high_resolution_clock::now();
    
    // 计算100次
    for (int iter = 0; iter < 100; ++iter) {
        for (size_t i = 0; i < VECTOR_SIZE; ++i) {
            double temp1 = a[i] + b[i];
            double temp2 = c[i] - d[i];
            double temp3 = temp1 * temp2;
            double temp4 = sin(e[i]);
            result[i] = temp3 + temp4;
        }
    }
    
    // 结束计时
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(end - start).count();
    
    // 输出结果和时间
    cout << endl << "Traditional Method Test:" << endl;
    cout << "Result[0]: " << result[0] << endl;
    cout << "Result[1000]: " << result[1000] << endl;
    cout << "Time taken: " << duration << " ms" << endl;
}

// 测试切片功能
void test_slice() {
    Vector<double, 10> vec;
    for (size_t i = 0; i < 10; ++i) {
        vec[i] = i;
    }
    
    auto slice = vec.slice<2, 7>();
    cout << endl << "Slice Test (indices 2-6):" << endl;
    for (size_t i = 0; i < slice.size(); ++i) {
        cout << slice[i] << " ";
    }
    cout << endl;
}

// 测试Reduce功能
void test_reduce() {
    Vector<double, 10> vec;
    for (size_t i = 0; i < 10; ++i) {
        vec[i] = i + 1; // 1-10
    }
    
    double sum = vec.reduce<std::plus<double>>();
    double product = vec.reduce<std::multiplies<double>>(1.0);
    
    cout << endl << "Reduce Test:" << endl;
    cout << "Sum: " << sum << endl;
    cout << "Product: " << product << endl;
}

int main() {
    // 运行测试
    test_expression_template();
    test_traditional_method();
    test_slice();
    test_reduce();
    
    return 0;
}
