#ifndef BITONIC_SORTER_H
#define BITONIC_SORTER_H

#include "ThreadPoolSimple.h"
#include <vector>
#include <functional>
#include <type_traits>

// 模板元编程实现Bitonic排序网络生成
namespace detail {
    // 交换两个元素（如果需要）
    template<typename T, typename Compare>
    void compare_and_swap(T& a, T& b, Compare comp) {
        if (!comp(a, b)) {
            std::swap(a, b);
        }
    }

    // 并行执行比较交换操作
    template<typename T, typename Compare>
    void parallel_compare_swap(std::vector<T>& arr, int i, int j, bool up, Compare comp, ThreadPoolSimple& pool) {
        int l = i ^ j;
        if (i < l) {
            if (up) {
                pool.enqueue([&arr, i, l, &comp]() {
                    compare_and_swap(arr[i], arr[l], comp);
                });
            } else {
                pool.enqueue([&arr, i, l, &comp]() {
                    compare_and_swap(arr[l], arr[i], comp);
                });
            }
        }
    }
}

// BitonicSorter类模板
template<int N, typename T = double, typename Compare = std::less<T>>
class BitonicSorter {
public:
    static_assert(N >= 1 && (N & (N - 1)) == 0, "N must be a power of 2");
    static_assert(N <= 256, "N must be <= 256 (n <= 8)");

    // 并行排序（多线程执行每一层）
    void sort(std::vector<T>& arr, Compare comp = Compare()) {
        if (arr.size() != N) {
            throw std::invalid_argument("Array size must be equal to N");
        }

        // 创建线程池，线程数等于CPU核心数
        ThreadPoolSimple pool(std::thread::hardware_concurrency());

        // 执行所有排序层
        for (int k = 2; k <= N; k <<= 1) {
            // 对于每个k，执行m = k/2的比较交换
            for (int j = k / 2; j > 0; j >>= 1) {
                // 并行执行所有i的比较交换
                for (int i = 0; i < N; ++i) {
                    int l = i ^ j;
                    if (i < l) {
                        // 确定比较方向（根据k和i的关系）
                        bool up = ((i & k) == 0);
                        if (up) {
                            pool.enqueue([&arr, i, l, &comp]() {
                                detail::compare_and_swap(arr[i], arr[l], comp);
                            });
                        } else {
                            pool.enqueue([&arr, i, l, &comp]() {
                                // 反向比较
                                detail::compare_and_swap(arr[l], arr[i], comp);
                            });
                        }
                    }
                }
                // 等待当前层所有任务完成
                pool.~ThreadPoolSimple();
                new (&pool) ThreadPoolSimple(std::thread::hardware_concurrency());
            }
        }
    }

    // 串行排序（用于比较）
    void sort_serial(std::vector<T>& arr, Compare comp = Compare()) {
        if (arr.size() != N) {
            throw std::invalid_argument("Array size must be equal to N");
        }

        for (int k = 2; k <= N; k <<= 1) {
            for (int j = k / 2; j > 0; j >>= 1) {
                for (int i = 0; i < N; ++i) {
                    int l = i ^ j;
                    if (i < l) {
                        bool up = ((i & k) == 0);
                        if (up) {
                            detail::compare_and_swap(arr[i], arr[l], comp);
                        } else {
                            detail::compare_and_swap(arr[l], arr[i], comp);
                        }
                    }
                }
            }
        }
    }
};

#endif // BITONIC_SORTER_H