# Makefile for Persistent AC Automaton

# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = --std=c++14 -Wall -Wextra -pedantic

# Targets
TARGETS = persistent_ac test_persistent_ac test_cpp14

# Default target
all: $(TARGETS)

# Build persistent_ac
persistent_ac: main.cpp persistent_ac.h
	$(CXX) $(CXXFLAGS) main.cpp -o persistent_ac

# Build test_persistent_ac
test_persistent_ac: test_persistent_ac.cpp persistent_ac.h
	$(CXX) $(CXXFLAGS) test_persistent_ac.cpp -o test_persistent_ac

# Build test_cpp14
test_cpp14: test_cpp14.cpp
	$(CXX) $(CXXFLAGS) test_cpp14.cpp -o test_cpp14

# Run all tests
test: all
	@echo "=== Running C++14 feature test ==="
	.	est_cpp14.exe
	@echo "=== Running Persistent AC Automaton demo ==="
	.\persistent_ac.exe
	@echo "=== Running Persistent AC Automaton comprehensive test ==="
	.	est_persistent_ac.exe

# Clean up\clean:
	rm -f $(TARGETS) *.exe

# Phony targets
.PHONY: all test clean