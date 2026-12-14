#ifndef BITREADER_H
#define BITREADER_H
#include <fstream>
class BitReader {
private:
    std::ifstream& in;
    unsigned char buffer;
    int bitsRemaining;
public:
    explicit BitReader(std::ifstream& inStream);
    int readBit();
    bool readByte(unsigned char& outByte);
};
#endif