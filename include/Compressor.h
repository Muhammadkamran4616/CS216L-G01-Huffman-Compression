#ifndef COMPRESSOR_H
#define COMPRESSOR_H
#include <string>
#include "CodeList.h"
class Compressor {
private:
CodeList lastCodeTable;
public:
bool compressFile(const std::string& inputPath, const std::string& outputPath);
bool decompressFile(const std::string& inputPath, const std::string& outputPath);
bool verifyFiles(const std::string& fileA, const std::string& fileB) const;
void displayLastCodeTable() const;
};
#endif

