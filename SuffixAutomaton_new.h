#ifndef SUFFIX_AUTOMATON_NEW_H
#define SUFFIX_AUTOMATON_NEW_H

#include <vector>
#include <unordered_map>
#include <string>
#include <algorithm>

struct State {
    std::unordered_map<char, int> transitions;
    int link;
    int length;
    int cnt;
    
    State() : link(-1), length(0), cnt(0) {}
    State(int l) : link(-1), length(l), cnt(0) {}
};

class SuffixAutomaton {
public:
    SuffixAutomaton();
    
    void add_string(const std::string& s);
    
    std::vector<int> find_all_occurrences(const std::string& pattern) const;
    
    std::string longest_common_substring(const std::string& s) const;
    
    int count_occurrences(const std::string& pattern) const;
    
    int size() const { return states.size(); }
    
private:
    std::vector<State> states;
    int last;
    
    void sa_extend(char c);
    
    int find_end_state(const std::string& pattern) const;
};

#endif // SUFFIX_AUTOMATON_NEW_H