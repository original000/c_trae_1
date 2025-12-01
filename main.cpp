#include "BitonicSorter.h"
#include <iostream>
#include <vector>
#include <random>
#include <chrono>

int main() {
    const int N = 16; // 2^4
    std::vector<double> arr(N);
    std::vector<double> arr_serial(N);

    // 生成随机数
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(0.0, 100.0);

    for (int i = 0; i < N; ++i) {
        arr[i] = dis(gen);
        arr_serial[i] = arr[i];
    }

    // 打印原始数组
    std::cout << "Original array: ";
    for (double x : arr) {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    // 并行排序
    BitonicSorter<N, double> sorter;
    auto start_parallel = std::chrono::high_resolution_clock::now();
    sorter.sort(arr);
    auto end_parallel = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> parallel_time = end_parallel - start_parallel;

    // 串行排序
    auto start_serial = std::chrono::high_resolution_clock::now();
    sorter.sort_serial(arr_serial);
    auto end_serial = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> serial_time = end_serial - start_serial;

    // 打印并行排序结果
    std::cout << "Parallel sorted array: ";
    for (double x : arr) {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    // 打印串行排序结果
    std::cout << "Serial sorted array: ";
    for (double x : arr_serial) {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    // 验证排序结果是否正确
    bool correct = true;
    for (int i = 0; i < N; ++i) {
        if (arr[i] != arr_serial[i]) {
            correct = false;
            break;
        }
    }

    if (correct) {
        std::cout << "Sorting result is correct!" << std::endl;
    } else {
        std::cout << "Sorting result is incorrect!" << std::endl;
    }

    // 打印排序时间
    std::cout << "Parallel sorting time: " << parallel_time.count() << " ms" << std::endl;
    std::cout << "Serial sorting time: " << serial_time.count() << " ms" << std::endl;

    return 0;
}