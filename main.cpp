#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include "lz77.h"
#include "lz78.h"
#include "lzw.h"

// 计算压缩率
double calculate_compression_ratio(const std::string& original, const std::vector<uint8_t>& compressed) {
    return 100.0 * (1.0 - static_cast<double>(compressed.size()) / original.size());
}

// 测试压缩算法
void test_compressor(Compressor& compressor, const std::string& name, const std::string& data) {
    std::cout << "Testing " << name << "..." << std::endl;
    
    // 压缩
    auto compressed = compressor.compress(data);
    
    // 解压缩
    auto decompressed = compressor.decompress(compressed);
    
    // 验证解压缩结果
    if (decompressed == data) {
        std::cout << "  Decompression successful!" << std::endl;
    } else {
        std::cout << "  Decompression failed!" << std::endl;
        return;
    }
    
    // 计算压缩率
    double ratio = calculate_compression_ratio(data, compressed);
    std::cout << "  Original size: " << data.size() << " bytes" << std::endl;
    std::cout << "  Compressed size: " << compressed.size() << " bytes" << std::endl;
    std::cout << "  Compression ratio: " << std::fixed << std::setprecision(2) << ratio << "%" << std::endl;
    std::cout << std::endl;
}

int main() {
    // 测试数据
    std::string test_data = "abracadabraabracadabraabracadabraabracadabraabracadabra";
    
    std::cout << "Test data: " << test_data << std::endl;
    std::cout << "Original size: " << test_data.size() << " bytes" << std::endl;
    std::cout << std::endl;
    
    // 创建压缩器实例
    LZ77 lz77;
    LZ78 lz78;
    LZW lzw;
    
    // 测试LZ77
    test_compressor(lz77, "LZ77", test_data);
    
    // 测试LZ78
    test_compressor(lz78, "LZ78", test_data);
    
    // 测试LZW
    test_compressor(lzw, "LZW", test_data);
    
    // 输出压缩率对比表
    std::cout << "Compression Ratio Comparison:" << std::endl;
    std::cout << "-----------------------------" << std::endl;
    std::cout << std::setw(10) << "Algorithm" << std::setw(20) << "Compression Ratio" << std::endl;
    std::cout << "-----------------------------" << std::endl;
    
    // 计算并显示LZ77的压缩率
    auto lz77_compressed = lz77.compress(test_data);
    double lz77_ratio = calculate_compression_ratio(test_data, lz77_compressed);
    std::cout << std::setw(10) << "LZ77" << std::setw(20) << std::fixed << std::setprecision(2) << lz77_ratio << "%" << std::endl;
    
    // 计算并显示LZ78的压缩率
    auto lz78_compressed = lz78.compress(test_data);
    double lz78_ratio = calculate_compression_ratio(test_data, lz78_compressed);
    std::cout << std::setw(10) << "LZ78" << std::setw(20) << std::fixed << std::setprecision(2) << lz78_ratio << "%" << std::endl;
    
    // 计算并显示LZW的压缩率
    auto lzw_compressed = lzw.compress(test_data);
    double lzw_ratio = calculate_compression_ratio(test_data, lzw_compressed);
    std::cout << std::setw(10) << "LZW" << std::setw(20) << std::fixed << std::setprecision(2) << lzw_ratio << "%" << std::endl;
    
    std::cout << "-----------------------------" << std::endl;
    
    return 0;
}