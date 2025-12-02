# Suffix Automaton Implementation

A C++ implementation of a suffix automaton for efficient string pattern matching and analysis.

## Features

- **Suffix Automaton**: Efficient data structure for string pattern matching
- **String Addition**: Add multiple strings to the automaton
- **Pattern Matching**: Find occurrences of a pattern in the automaton
- **Longest Common Substring**: Find the longest common substring between a test string and the automaton
- **Count Occurrences**: Count occurrences of a pattern in the automaton

## Files

- `SuffixAutomaton_new.h`: Header file for the suffix automaton class
- `SuffixAutomaton_new.cpp`: Implementation file for the suffix automaton class
- `main.cpp`: Main file with test cases
- `CMakeLists.txt`: CMake build configuration file
- `README.md`: This file
- `.gitignore`: Git ignore file

## Build and Run

### Using CMake

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Using g++

```bash
g++ -std=c++14 -o suffix_automaton main.cpp SuffixAutomaton_new.cpp
```

### Run the Program

```bash
./suffix_automaton
```

## Test Cases

The program includes the following test cases:

1. **Find occurrences of "malware" in the automaton**
2. **Count occurrences of "malware" in the automaton**
3. **Find the longest common substring between a test string and the automaton**
4. **(Optional) Find occurrences in a longer text**
5. **(Optional) Count occurrences of a pattern not found in the automaton**

## Project Structure

```
c_trae_1/
├── main.cpp              # Main program with test cases
├── SuffixAutomaton_new.h # Suffix automaton header
├── SuffixAutomaton_new.cpp # Suffix automaton implementation
├── CMakeLists.txt        # CMake build configuration
├── README.md             # This file
└── .gitignore           # Git ignore file
```

## License

MIT