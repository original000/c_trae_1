#include "SuffixAutomaton_new.h"
#include <iostream>
#include <vector>
#include <string>
#include <chrono>

// Generate 100 malicious URL patterns for testing
std::vector<std::string> generate_malicious_urls() {
    std::vector<std::string> urls;
    
    // Common malicious patterns
    urls.push_back("malware");
    urls.push_back("virus");
    urls.push_back("trojan");
    urls.push_back("spyware");
    urls.push_back("ransomware");
    urls.push_back("phishing");
    urls.push_back("scam");
    urls.push_back("fraud");
    urls.push_back("hack");
    urls.push_back("crack");
    
    // Variations with numbers and symbols
    for (int i = 0; i < 10; ++i) {
        urls.push_back("malware" + std::to_string(i));
        urls.push_back("virus" + std::to_string(i));
        urls.push_back("trojan" + std::to_string(i));
    }
    
    // Additional patterns to reach 100
    for (int i = 0; i < 60; ++i) {
        urls.push_back("evil" + std::to_string(i) + ".exe");
    }
    
    return urls;
}

int main() {
    SuffixAutomaton sa;
    
    // Generate and add 100 malicious URL patterns
    std::vector<std::string> malicious_urls = generate_malicious_urls();
    
    auto start_time = std::chrono::high_resolution_clock::now();
    
    for (const std::string& url : malicious_urls) {
        sa.add_string(url);
    }
    
    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
    
    std::cout << "Added 100 malicious URL patterns in " << duration.count() << " milliseconds." << std::endl;
    std::cout << "Number of states in automaton: " << sa.size() << std::endl;
    
    // Test 1: Find occurrences of a pattern
    std::string test_pattern = "malware";
    std::vector<int> occurrences = sa.find_all_occurrences(test_pattern);
    std::cout << "\nTest 1: Occurrences of \"" << test_pattern << "\"" << std::endl;
    std::cout << "Number of occurrences: " << occurrences.size() << std::endl;
    
    // Test 2: Count occurrences of a pattern
    int count = sa.count_occurrences(test_pattern);
    std::cout << "\nTest 2: Count of \"" << test_pattern << "\"" << std::endl;
    std::cout << "Count: " << count << std::endl;
    
    // Test 3: Longest common substring
    std::string test_string = "This is a test string containing malware and virus.";
    std::string lcs = sa.longest_common_substring(test_string);
    std::cout << "\nTest 3: Longest common substring with \"" << test_string << "\"" << std::endl;
    std::cout << "LCS: \"" << lcs << "\"" << std::endl;
    
    // Test 4: Find occurrences in a longer text
    // std::string long_text = "malware1 malware2 virus1 trojan3 evil42.exe malware malware5 virus3 evil10.exe";
    // occurrences = sa.find_all_occurrences("malware");
    // std::cout << "\nTest 4: Occurrences of \"malware\" in \"" << long_text << "\"" << std::endl;
    // std::cout << "Number of occurrences: " << occurrences.size() << std::endl;
    // std::cout << "Positions: ";
    // for (int pos : occurrences) {
    //     std::cout << pos << " ";
    // }
    // std::cout << std::endl;
    
    // Test 5: Pattern not found
    // count = sa.count_occurrences("benign");
    // std::cout << "\nTest 5: Count of \"benign\" (should be 0)" << std::endl;
    // std::cout << "Count: " << count << std::endl;
    
    return 0;
}