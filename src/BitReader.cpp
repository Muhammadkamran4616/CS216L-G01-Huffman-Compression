#include "BitReader.h"
BitReader::BitReader(std::ifstream& inStream)
    : in(inStream), buffer(0), bitsRemaining(0) {}
int BitReader::readBit() {
    if (bitsRemaining == 0) {
        char ch;
        if (!in.get(ch)) {
            return -1;
        }
        buffer = static_cast<unsigned char>(ch);
        bitsRemaining = 8;
    }
    int bit = (buffer >> (bitsRemaining - 1)) & 1;
    bitsRemaining--;
    return bit;
}
bool BitReader::readByte(unsigned char& outByte) {
    unsigned char val = 0;
    for (int i = 0; i < 8; ++i) {
        int bit = readBit();
        if (bit == -1) return false;
        val = static_cast<unsigned char>((val << 1) | bit);
    }
    outByte = val;
    return true;
}