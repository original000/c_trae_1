#include "SuffixAutomaton.h"
#include <queue>
#include <iostream>

SuffixAutomaton::SuffixAutomaton() {
    states.emplace_back(0);
    last = 0;
}

void SuffixAutomaton::sa_extend(char c) {
    int p = last;
    int curr = states.size();
    states.emplace_back(states[last].length + 1);
    states[curr].cnt = 1; // initial count is 1 for a new state
    
    while (p != -1 && states[p].transitions.find(c) == states[p].transitions.end()) {
        states[p].transitions[c] = curr;
        p = states[p].link;
    }
    
    if (p == -1) {
        states[curr].link = 0;
    } else {
        int q = states[p].transitions[c];
        if (states[p].length + 1 == states[q].length) {
            states[curr].link = q;
        } else {
            int clone = states.size();
            states.push_back(states[q]);
            states[clone].length = states[p].length + 1;
            states[clone].cnt = 0; // clone has no initial count
            states[clone].is_clone = true;
            
            while (p != -1 && states[p].transitions[c] == q) {
                states[p].transitions[c] = clone;
                p = states[p].link;
            }
            
            states[q].link = clone;
            states[curr].link = clone;
        }
    }
    
    last = curr;
}

void SuffixAutomaton::add_string(const std::string& s) {
    for (char c : s) {
        sa_extend(c);
    }
    compute_endpos_sizes();
}

void SuffixAutomaton::compute_endpos_sizes() {
    int n = states.size();
    std::vector<int> order(n);
    
    // Initialize order with indices 0..n-1
    for (int i = 0; i < n; ++i) {
        order[i] = i;
    }
    
    // Sort states in decreasing order of length
    std::sort(order.begin(), order.end(), [this](int a, int b) {
        return states[a].length > states[b].length;
    });
    
    // Propagate cnt to suffix links
    for (int u : order) {
        if (states[u].link != -1) {
            states[states[u].link].cnt += states[u].cnt;
        }
    }
    
    // Set endpos_size to cnt for non-clone states
    for (int u = 0; u < n; ++u) {
        if (states[u].is_clone) {
            states[u].endpos_size = 0;
        } else {
            states[u].endpos_size = states[u].cnt;
        }
    }
}

int SuffixAutomaton::find_end_state(const std::string& pattern) const {
    int current = 0;
    for (char c : pattern) {
        auto it = states[current].transitions.find(c);
        if (it == states[current].transitions.end()) {
            return -1; // pattern not found
        }
        current = it->second;
    }
    return current;
}

std::vector<int> SuffixAutomaton::find_all_occurrences(const std::string& pattern) const {
    std::vector<int> occurrences;
    int end_state = find_end_state(pattern);
    
    if (end_state == -1) {
        return occurrences; // pattern not found
    }
    
    int n = states.size();
    std::vector<int> order(n);
    
    // Initialize order with indices 0..n-1
    for (int i = 0; i < n; ++i) {
        order[i] = i;
    }
    
    // Sort states in increasing order of length
    std::sort(order.begin(), order.end(), [this](int a, int b) {
        return states[a].length < states[b].length;
    });
    
    // Create a vector to store the occurrences for each state
    std::vector<std::vector<int>> state_occurrences(n);
    
    // Find all terminal states (states that are end positions of some string)
    int current = last;
    while (current != -1) {
        state_occurrences[current].push_back(states[current].length);
        current = states[current].link;
    }
    
    // Propagate occurrences to suffix links
    for (int u : order) {
        if (states[u].link != -1) {
            state_occurrences[states[u].link].insert(
                state_occurrences[states[u].link].end(),
                state_occurrences[u].begin(),
                state_occurrences[u].end()
            );
        }
    }
    
    // Collect all occurrences for the end state
    for (int pos : state_occurrences[end_state]) {
        int occurrence_pos = pos - pattern.size();
        if (occurrence_pos >= 0) {
            occurrences.push_back(occurrence_pos);
        }
    }
    
    // Sort occurrences in ascending order
    std::sort(occurrences.begin(), occurrences.end());
    
    return occurrences;
}

std::string SuffixAutomaton::longest_common_substring(const std::string& s) const {
    int current = 0;
    int max_length = 0;
    int current_length = 0;
    int start_index = 0;
    
    for (int i = 0; i < s.size(); ++i) {
        char c = s[i];
        
        // If current state has a transition for c, follow it
        auto it = states[current].transitions.find(c);
        if (it != states[current].transitions.end()) {
            current = it->second;
            current_length++;
        } else {
            // Otherwise, follow suffix links until we find a state with transition for c
            while (current != -1) {
                auto link_it = states[current].transitions.find(c);
                if (link_it != states[current].transitions.end()) {
                    current = link_it->second;
                    current_length = states[current].length;
                    break;
                }
                current = states[current].link;
            }
            
            if (current == -1) {
                // No transition found, start over from initial state
                current = 0;
                current_length = 0;
            }
        }
        
        // Update max_length if current_length is larger
        if (current_length > max_length) {
            max_length = current_length;
            start_index = i - max_length + 1;
        }
    }
    
    // Return the longest common substring
    if (max_length == 0 || start_index < 0 || start_index >= s.size()) {
        return "";
    } else {
        int actual_length = max_length;
        if (start_index + actual_length > s.size()) {
            actual_length = s.size() - start_index;
        }
        if (actual_length < 0) {
            actual_length = 0;
        }
        return s.substr(start_index, actual_length);
    }
}

int SuffixAutomaton::count_occurrences(const std::string& pattern) const {
    int end_state = find_end_state(pattern);
    
    if (end_state == -1) {
        return 0; // pattern not found
    }
    
    // Find the original state (non-clone) corresponding to the end state
    int current = end_state;
    while (current != -1 && states[current].is_clone) {
        current = states[current].link;
    }
    
    if (current == -1) {
        return 0;
    }
    
    return states[current].endpos_size;
}