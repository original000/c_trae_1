#ifndef SUFFIX_AUTOMATON_H
#define SUFFIX_AUTOMATON_H

#include <vector>
#include <unordered_map>
#include <string>
#include <algorithm>
#include <climits>

struct State {
    std::unordered_map<char, int> transitions;
    int link; // suffix link
    int length; // length of the longest substring in this state
    int cnt; // number of occurrences
    int endpos_size; // size of endpos set
    bool is_clone; // whether this state is a clone
    
    State() : link(-1), length(0), cnt(0), endpos_size(0), is_clone(false) {}
    State(int l) : link(-1), length(l), cnt(0), endpos_size(0), is_clone(false) {}
};

class SuffixAutomaton {
public:
    SuffixAutomaton();
    
    // Add a string to the automaton
    void add_string(const std::string& s);
    
    // Find all occurrences of a pattern in the automaton
    std::vector<int> find_all_occurrences(const std::string& pattern) const;
    
    // Find the longest common substring between the automaton and a given string
    std::string longest_common_substring(const std::string& s) const;
    
    // Get the number of occurrences of a pattern
    int count_occurrences(const std::string& pattern) const;
    
    // Get the total number of states in the automaton
    int size() const { return states.size(); }
    
private:
    std::vector<State> states;
    int last; // index of the last state
    
    // Helper function to build the automaton
    void sa_extend(char c);
    
    // Helper function to compute endpos sizes
    void compute_endpos_sizes();
    
    // Helper function to find the end state of a pattern
    int find_end_state(const std::string& pattern) const;
};

#endif // SUFFIX_AUTOMATON_H