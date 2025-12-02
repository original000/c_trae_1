#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cassert>
#include <filesystem>
#include "lz77.h"
#include "lz78.h"
#include "lzw.h"

namespace fs = std::filesystem;

// 读取文件内容
std::string read_file(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }
    
    std::string content;
    file.seekg(0, std::ios::end);
    content.resize(file.tellg());
    file.seekg(0, std::ios::beg);
    file.read(&content[0], content.size());
    
    return content;
}

// 写入文件内容
void write_file(const std::string& filename, const std::vector<uint8_t>& content) {
    std::ofstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + filename);
    }
    
    file.write(reinterpret_cast<const char*>(content.data()), content.size());
}

// 测试压缩和解压缩文件
void test_file_compression(Compressor& compressor, const std::string& algorithm_name, const std::string& input_filename) {
    std::cout << "Testing " << algorithm_name << " on file: " << input_filename << std::endl;
    
    try {
        // 读取文件内容
        std::string original = read_file(input_filename);
        
        // 压缩
        auto compressed = compressor.compress(original);
        
        // 解压缩
        auto decompressed = compressor.decompress(compressed);
        
        // 验证结果
        assert(decompressed == original);
        std::cout << "  Compression and decompression successful!" << std::endl;
        
        // 显示压缩率
        double compression_ratio = 100.0 * (1.0 - static_cast<double>(compressed.size()) / original.size());
        std::cout << "  Original size: " << original.size() << " bytes" << std::endl;
        std::cout << "  Compressed size: " << compressed.size() << " bytes" << std::endl;
        std::cout << "  Compression ratio: " << compression_ratio << "%" << std::endl;
        
        // 保存压缩后的文件
        std::string compressed_filename = input_filename + "." + algorithm_name + ".compressed";
        write_file(compressed_filename, compressed);
        std::cout << "  Compressed file saved as: " << compressed_filename << std::endl;
        
        // 保存解压缩后的文件
        std::string decompressed_filename = input_filename + "." + algorithm_name + ".decompressed";
        std::ofstream decompressed_file(decompressed_filename, std::ios::binary);
        decompressed_file.write(decompressed.data(), decompressed.size());
        std::cout << "  Decompressed file saved as: " << decompressed_filename << std::endl;
        
        std::cout << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "  Error: " << e.what() << std::endl;
        std::cout << std::endl;
    }
}

int main() {
    // 获取测试文件列表
    std::vector<std::string> test_files;
    for (const auto& entry : fs::directory_iterator("test_data")) {
        if (entry.is_regular_file()) {
            test_files.push_back(entry.path().string());
        }
    }
    
    if (test_files.empty()) {
        std::cout << "No test files found in test_data directory." << std::endl;
        return 1;
    }
    
    // 创建压缩器实例
    LZ77 lz77;
    LZ78 lz78;
    LZW lzw;
    
    // 测试每个文件
    for (const auto& file : test_files) {
        test_file_compression(lz77, "lz77", file);
        test_file_compression(lz78, "lz78", file);
        test_file_compression(lzw, "lzw", file);
    }
    
    std::cout << "All file tests completed!" << std::endl;
    return 0;
}