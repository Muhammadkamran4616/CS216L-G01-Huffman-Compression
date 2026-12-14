#include "BitWriter.h"
BitWriter::BitWriter(std::ofstream& outStream)
    : out(outStream), buffer(0), bitCount(0) {}
void BitWriter::writeBit(int bit) {
    buffer = static_cast<unsigned char>((buffer << 1) | (bit & 1));
    bitCount++;
    if (bitCount == 8) {
        out.put(static_cast<char>(buffer));
        buffer = 0;
        bitCount = 0;
    }
}
void BitWriter::writeBits(const std::string& bitString) {
    for (size_t i = 0; i < bitString.size(); ++i) {
        writeBit(bitString[i] == '1' ? 1 : 0);
    }
}
void BitWriter::writeByte(unsigned char byte) {
    for (int i = 7; i >= 0; --i) {
        writeBit((byte >> i) & 1);
    }
}
void BitWriter::flush() {
    if (bitCount > 0) {
        buffer = static_cast<unsigned char>(buffer << (8 - bitCount));
        out.put(static_cast<char>(buffer));
        buffer = 0;
        bitCount = 0;
    }
}