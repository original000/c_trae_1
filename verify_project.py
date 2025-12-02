#!/usr/bin/env python3
"""
Project Verification Script for Suffix Automaton Implementation
"""

import os
import subprocess

def check_file_exists(file_path):
    """Check if a file exists."""
    return os.path.exists(file_path)

def check_file_content(file_path, required_content):
    """Check if a file contains required content."""
    if not check_file_exists(file_path):
        return False
    
    with open(file_path, 'r', encoding='utf-8') as f:
        content = f.read()
        return all(required in content for required in required_content)

def check_build_system():
    """Check if build system is properly configured."""
    return check_file_exists('CMakeLists.txt')

def check_function_implementation():
    """Check if all required functions are implemented."""
    required_functions = [
        'add_string',
        'find_all_occurrences', 
        'longest_common_substring',
        'count_occurrences'
    ]
    
    return check_file_content('SuffixAutomaton_new.cpp', required_functions)

def check_header_file():
    """Check if header file is properly defined."""
    required_content = [
        'class SuffixAutomaton',
        'struct State',
        'transitions',
        'link',
        'length',
        'cnt'
    ]
    
    return check_file_content('SuffixAutomaton_new.h', required_content)

def check_test_cases():
    """Check if test cases are present."""
    required_tests = [
        'Test 1: Occurrences of ',
        'Test 2: Count of ',
        'Test 3: Longest common substring'
    ]
    
    return check_file_content('main.cpp', required_tests)

def run_compilation_test():
    """Test if the project compiles correctly."""
    try:
        result = subprocess.run([
            'g++', '-std=c++14', '-o', 'suffix_automaton', 
            'main.cpp', 'SuffixAutomaton_new.cpp'
        ], capture_output=True, text=True, check=True)
        print("✓ Compilation successful")
        return True
    except subprocess.CalledProcessError as e:
        print(f"✗ Compilation failed: {e.stderr}")
        return False

def run_program_test():
    """Test if the program runs correctly."""
    try:
        result = subprocess.run([
            './suffix_automaton'
        ], capture_output=True, text=True, check=True)
        
        # Check if output contains expected results
        output = result.stdout
        expected_results = [
            'Number of states in automaton: 1006',
            'Test 1: Occurrences of "malware"',
            'Test 2: Count of "malware"',
            'Test 3: Longest common substring'
        ]
        
        if all(expected in output for expected in expected_results):
            print("✓ Program execution successful")
            return True
        else:
            print(f"✗ Program execution failed. Expected: {expected_results}")
            print(f"Output: {output}")
            return False
            
    except subprocess.CalledProcessError as e:
        print(f"✗ Program execution failed: {e.stderr}")
        return False

def main():
    """Main verification function."""
    print("Project Verification: Suffix Automaton Implementation")
    print("=" * 50)
    
    # Change to project directory
    project_dir = os.path.abspath(os.path.dirname(__file__))
    os.chdir(project_dir)
    
    print(f"Checking project: {project_dir}")
    print()
    
    # File existence checks
    print("1. Checking File Existence:")
    files_to_check = [
        ('main.cpp', 'Main program file'),
        ('SuffixAutomaton_new.h', 'Header file'),
        ('SuffixAutomaton_new.cpp', 'Implementation file'),
        ('CMakeLists.txt', 'CMake build file'),
        ('README.md', 'README file'),
        ('.gitignore', 'Git ignore file')
    ]
    
    all_files_present = True
    for file_path, description in files_to_check:
        if check_file_exists(file_path):
            print(f"  ✓ {description} exists")
        else:
            print(f"  ✗ {description} missing")
            all_files_present = False
    
    print()
    
    # Content checks
    print("2. Checking File Content:")
    
    # Check header file
    if check_header_file():
        print("  ✓ Header file properly defined")
    else:
        print("  ✗ Header file not properly defined")
    
    # Check implementation
    if check_function_implementation():
        print("  ✓ All required functions implemented")
    else:
        print("  ✗ Some functions not implemented")
    
    # Check test cases
    if check_test_cases():
        print("  ✓ Test cases present")
    else:
        print("  ✗ Test cases missing")
    
    print()
    
    # Build system check
    print("3. Checking Build System:")
    if check_build_system():
        print("  ✓ CMake build system configured")
    else:
        print("  ✗ Build system not configured")
    
    print()
    
    # Compilation test
    print("4. Testing Compilation:")
    compilation_success = run_compilation_test()
    
    print()
    
    # Program execution test
    print("5. Testing Program Execution:")
    execution_success = False
    if compilation_success:
        execution_success = run_program_test()
    else:
        print("  - Skipping due to compilation failure")
    
    print()
    print("=" * 50)
    
    # Final verdict
    if (all_files_present and check_header_file() and 
        check_function_implementation() and check_test_cases() and 
        check_build_system() and compilation_success and execution_success):
        print("✅ PROJECT VERIFICATION SUCCESSFUL!")
        print("All requirements have been met.")
        return True
    else:
        print("❌ PROJECT VERIFICATION FAILED!")
        print("Some requirements have not been met.")
        return False

if __name__ == "__main__":
    success = main()
    exit(0 if success else 1)