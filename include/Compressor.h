#ifndef COMPRESSOR_H
#define COMPRESSOR_H

#include <string>
#include "CodeList.h"

class Compressor {
private:
    CodeList lastCodeTable;
    double lastRatio;

public:
    Compressor() : lastRatio(0.0) {}
    bool compress(const std::string& inputPath, const std::string& outputPath);
    bool decompress(const std::string& inputPath, const std::string& outputPath);
    double compressionRatio() const { return lastRatio; }
    void showCodeTable() const;
    bool verifyIdentical(const std::string& fileA, const std::string& fileB) const;
};

#endif
