#include <iostream>
#include <vector>
#include <string>
#include <cassert>
#include "lz77.h"
#include "lz78.h"
#include "lzw.h"

// 测试压缩和解压缩是否正确
void test_compression(Compressor& compressor, const std::string& data) {
    std::cout << "Testing compression..." << std::endl;
    
    // 压缩
    auto compressed = compressor.compress(data);
    
    // 解压缩
    auto decompressed = compressor.decompress(compressed);
    
    // 验证结果
    assert(decompressed == data);
    std::cout << "  Compression and decompression successful!" << std::endl;
    
    // 显示压缩率
    double compression_ratio = 100.0 * (1.0 - static_cast<double>(compressed.size()) / data.size());
    std::cout << "  Original size: " << data.size() << " bytes" << std::endl;
    std::cout << "  Compressed size: " << compressed.size() << " bytes" << std::endl;
    std::cout << "  Compression ratio: " << compression_ratio << "%" << std::endl;
    std::cout << std::endl;
}

int main() {
    // 测试数据
    std::string test_data1 = "abracadabraabracadabraabracadabraabracadabraabracadabra";
    std::string test_data2 = "aaaaaabbbbbbccccccddddddaaaaaabbbbbbccccccdddddd";
    std::string test_data3 = "12345678901234567890123456789012345678901234567890";
    
    std::cout << "Testing LZ77 algorithm..." << std::endl;
    LZ77 lz77;
    test_compression(lz77, test_data1);
    test_compression(lz77, test_data2);
    test_compression(lz77, test_data3);
    
    std::cout << "Testing LZ78 algorithm..." << std::endl;
    LZ78 lz78;
    test_compression(lz78, test_data1);
    test_compression(lz78, test_data2);
    test_compression(lz78, test_data3);
    
    std::cout << "Testing LZW algorithm..." << std::endl;
    LZW lzw;
    test_compression(lzw, test_data1);
    test_compression(lzw, test_data2);
    test_compression(lzw, test_data3);
    
    std::cout << "All tests passed!" << std::endl;
    return 0;
}