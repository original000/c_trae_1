#include "StringAlgo.h"

void test_manacher(const std::string &s) {
    std::cout << "Manacher算法测试: " << s << std::endl;
    
    std::vector<int> p = StringAlgo::manacher(s);
    std::cout << "  回文半径数组: ";
    for (int i = 0; i < p.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << p[i];
    }
    std::cout << std::endl;
    
    // 找出最大回文子串
    int max_len = 0;
    int center = 0;
    for (int i = 0; i < p.size(); ++i) {
        if (p[i] > max_len) {
            max_len = p[i];
            center = i;
        }
    }
    
    int start = (center - max_len) / 2;
    std::string longest_palindrome = s.substr(start, max_len);
    std::cout << "  最长回文子串: " << longest_palindrome << " (长度: " << max_len << ")" << std::endl;
    std::cout << std::endl;
}

void test_z_function(const std::string &s) {
    std::cout << "Z算法测试: " << s << std::endl;
    
    std::vector<int> z = StringAlgo::z_function(s);
    std::cout << "  Z数组: [";
    for (int i = 0; i < z.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << z[i];
    }
    std::cout << "]" << std::endl;
    
    // 找出最长相等前后缀
    int max_z = 0;
    for (int i = 1; i < z.size(); ++i) {
        if (z[i] > max_z) {
            max_z = z[i];
        }
    }
    
    std::cout << "  最长相等前后缀长度: " << max_z << std::endl;
    std::cout << std::endl;
}

void test_kmp_pi(const std::string &s) {
    std::cout << "KMP前缀函数测试: " << s << std::endl;
    
    std::vector<int> pi = StringAlgo::kmp_pi(s);
    std::cout << "  π数组: [";
    for (int i = 0; i < pi.size(); ++i) {
        if (i > 0) std::cout << ", ";
        std::cout << pi[i];
    }
    std::cout << "]" << std::endl;
    
    int period = StringAlgo::minimal_period(s);
    std::cout << "  最小周期: " << period << std::endl;
    std::cout << std::endl;
}

void test_all_palindromic_substrings(const std::string &s) {
    std::cout << "生成所有回文子串: " << s << std::endl;
    
    StringAlgo::AllPalindromicSubstrings palindromes(s);
    
    // 处理奇数长度回文
    StringAlgo::PalindromeGenerator odd_gen = palindromes.begin();
    while (odd_gen.has_next()) {
        std::pair<int, int> result = odd_gen.next();
        int l = result.first;
        int r = result.second;
        if (l == -1 && r == -1) break;
        std::cout << "  奇数长度: ";
        std::cout << "[" << l << ", " << r << "] ";
        std::cout << s.substr(l, r - l + 1) << " (长度: " << (r - l + 1) << ")" << std::endl;
    }
    
    // 处理偶数长度回文
    StringAlgo::PalindromeGenerator even_gen = palindromes.end();
    while (even_gen.has_next()) {
        std::pair<int, int> result = even_gen.next();
        int l = result.first;
        int r = result.second;
        if (l == -1 && r == -1) break;
        std::cout << "  偶数长度: ";
        std::cout << "[" << l << ", " << r << "] ";
        std::cout << s.substr(l, r - l + 1) << " (长度: " << (r - l + 1) << ")" << std::endl;
    }
    
    std::cout << std::endl;
}

void test_minimal_rotation(const std::string &s) {
    std::cout << "最小字典序旋转测试: " << s << std::endl;
    
    int rot_index = StringAlgo::minimal_rotation(s);
    std::string rotated = s.substr(rot_index) + s.substr(0, rot_index);
    
    std::cout << "  最小字典序旋转起点: " << rot_index << std::endl;
    std::cout << "  最小旋转结果: " << rotated << std::endl;
    std::cout << std::endl;
}

// 经典例题1: 最长回文子串问题
void classic_problem_1(const std::string &s) {
    std::cout << "【经典例题1】最长回文子串问题" << std::endl;
    std::cout << "输入字符串: " << s << std::endl;
    
    std::vector<int> p = StringAlgo::manacher(s);
    
    int max_len = 0;
    int center = 0;
    for (int i = 0; i < p.size(); ++i) {
        if (p[i] > max_len) {
            max_len = p[i];
            center = i;
        }
    }
    
    int start = (center - max_len) / 2;
    std::string longest_palindrome = s.substr(start, max_len);
    
    std::cout << "最长回文子串: " << longest_palindrome << std::endl;
    std::cout << "长度: " << max_len << std::endl;
    std::cout << std::endl;
}

// 经典例题2: 最小字典序旋转问题
void classic_problem_2(const std::string &s) {
    std::cout << "【经典例题2】最小字典序旋转问题" << std::endl;
    std::cout << "输入字符串: " << s << std::endl;
    
    int rot_index = StringAlgo::minimal_rotation(s);
    std::string rotated = s.substr(rot_index) + s.substr(0, rot_index);
    
    std::cout << "最小字典序旋转起点: " << rot_index << std::endl;
    std::cout << "最小旋转结果: " << rotated << std::endl;
    std::cout << std::endl;
}

int main() {
    std::cout << "=== C++14字符串算法全家桶演示 ===\n" << std::endl;
    
    // 测试用例
    std::string test_str1 = "abacaba";
    std::string test_str2 = "abcabx";
    std::string test_str3 = "aabbaa";
    std::string test_str4 = "banana";
    std::string test_str5 = "cba";
    
    // 测试Manacher算法
    test_manacher(test_str1);
    test_manacher(test_str3);
    
    // 测试Z算法
    test_z_function(test_str1);
    test_z_function(test_str2);
    
    // 测试KMP前缀函数和最小周期
    test_kmp_pi(test_str2);
    test_kmp_pi(test_str4);
    
    // 测试生成所有回文子串
    test_all_palindromic_substrings(test_str3);
    
    // 测试最小字典序旋转
    test_minimal_rotation(test_str5);
    test_minimal_rotation("dcba");
    
    // 经典例题测试
    classic_problem_1("babad");
    classic_problem_2("cba");
    
    std::cout << "=== 所有算法测试完成 ===" << std::endl;
    
    return 0;
}