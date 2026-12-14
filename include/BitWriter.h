#ifndef BITWRITER_H
#define BITWRITER_H
#include <fstream>
#include <string>
class BitWriter {
private:
std::ofstream& out;
unsigned char buffer;
int bitCount;
public:
explicit BitWriter(std::ofstream& outStream);
void writeBit(int bit);
void writeBits(const std::string& bitString);
void writeByte(unsigned char byte);
void flush();
};
#endif