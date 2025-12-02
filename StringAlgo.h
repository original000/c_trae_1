#ifndef STRING_ALGO_H
#define STRING_ALGO_H

#include <vector>
#include <string>
#include <algorithm>
#include <iostream>

namespace StringAlgo {

    // 1. Manacher算法：计算回文半径数组
    std::vector<int> manacher(const std::string &s) {
        std::string t = "^";
        for (char c : s) {
            t += "#";
            t += c;
        }
        t += "#$";
        int n = t.size();
        std::vector<int> p(n, 0);
        int C = 0, R = 0;
        
        for (int i = 1; i < n - 1; ++i) {
            int mirror = 2 * C - i;
            if (i < R) {
                p[i] = std::min(R - i, p[mirror]);
            }
            
            // 尝试扩展
            while (t[i + p[i] + 1] == t[i - (p[i] + 1)]) {
                p[i]++;
            }
            
            // 更新中心和边界
            if (i + p[i] > R) {
                C = i;
                R = i + p[i];
            }
        }
        
        return p;
    }

    // 2. Z算法：计算Z数组
    std::vector<int> z_function(const std::string &s) {
        int n = s.size();
        std::vector<int> z(n, 0);
        int l = 0, r = 0;
        
        for (int i = 1; i < n; ++i) {
            if (i <= r) {
                z[i] = std::min(r - i + 1, z[i - l]);
            }
            
            while (i + z[i] < n && s[z[i]] == s[i + z[i]]) {
                z[i]++;
            }
            
            if (i + z[i] - 1 > r) {
                l = i;
                r = i + z[i] - 1;
            }
        }
        
        return z;
    }

    // 3. KMP算法的前缀函数（π数组）
    std::vector<int> kmp_pi(const std::string &s) {
        int n = s.size();
        std::vector<int> pi(n, 0);
        
        for (int i = 1; i < n; ++i) {
            int j = pi[i - 1];
            while (j > 0 && s[i] != s[j]) {
                j = pi[j - 1];
            }
            if (s[i] == s[j]) {
                j++;
            }
            pi[i] = j;
        }
        
        return pi;
    }

    // 4. 最小周期计算（基于KMP前缀函数）
    int minimal_period(const std::string &s) {
        int n = s.size();
        if (n == 0) return 0;
        
        std::vector<int> pi = kmp_pi(s);
        int k = n - pi[n - 1];
        
        return (n % k == 0) ? k : n;
    }

    // 5. 生成所有回文子串（生成器类）
    class PalindromeGenerator {
    private:
        const std::string &s;
        int n;
        int i; // 当前处理的中心位置
        bool even; // 是否处理偶数长度回文
        bool started;
        
        std::pair<int, int> find_next() {
            while (i < n) {
                int l = i;
                int r = even ? i + 1 : i;
                
                while (l >= 0 && r < n && s[l] == s[r]) {
                    l--;
                    r++;
                }
                
                l++;
                r--;
                
                if (l <= r) {
                    std::pair<int, int> result = {l, r};
                    i++;
                    return result;
                }
                i++;
            }
            return {-1, -1}; // 无更多元素
        }

    public:
        PalindromeGenerator(const std::string &str, bool is_even)
            : s(str), n(str.size()), even(is_even), i(0), started(false) {}

        bool has_next() const {
            if (!started) return true;
            return i < n;
        }

        std::pair<int, int> next() {
            if (!started) {
                started = true;
                return find_next();
            }
            return find_next();
        }
    };

    // 6. 生成所有回文子串的辅助类
    class AllPalindromicSubstrings {
    private:
        const std::string &s;
        
    public:
        AllPalindromicSubstrings(const std::string &str) : s(str) {}

        PalindromeGenerator begin() const {
            return {s, false};
        }

        PalindromeGenerator end() const {
            return {s, true};
        }
    };

    // 7. 最小字典序旋转（Booth算法）
    int minimal_rotation(const std::string &s) {
        std::string t = s + s;
        int n = t.size();
        std::vector<int> f(n, -1);
        int k = 0;
        
        for (int j = 1; j < n; ++j) {
            char sj = t[j];
            int i = f[j - k - 1];
            
            while (i != -1 && sj != t[k + i + 1]) {
                if (sj < t[k + i + 1]) {
                    k = j - i - 1;
                }
                i = f[i];
            }
            
            if (i == -1 && sj != t[k + i + 1]) {
                if (sj < t[k]) {
                    k = j;
                }
                f[j - k] = -1;
            } else {
                f[j - k] = i + 1;
            }
        }
        
        return k;
    }

    // 辅助函数：格式化输出向量
    void print_vector(const std::vector<int> &v, const std::string &name) {
        std::cout << name << ": [";
        for (size_t i = 0; i < v.size(); ++i) {
            if (i > 0) std::cout << ", ";
            std::cout << v[i];
        }
        std::cout << "]\n";
    }

} // namespace StringAlgo

#endif // STRING_ALGO_H