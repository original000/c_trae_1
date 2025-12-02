#ifndef COMPRESSOR_H
#define COMPRESSOR_H

#include <vector>
#include <string>

class Compressor {
public:
    virtual std::vector<uint8_t> compress(const std::string& data) = 0;
    virtual std::string decompress(const std::vector<uint8_t>& data) = 0;
    virtual ~Compressor() = default;
};

#endif // COMPRESSOR_H