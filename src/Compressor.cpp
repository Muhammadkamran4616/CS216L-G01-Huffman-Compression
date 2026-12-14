#include "Compressor.h"
#include "HashTable.h"
#include "HuffmanTree.h"
#include "BitWriter.h"
#include "BitReader.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <chrono>
bool Compressor::compressFile(const std::string& inputPath, const std::string& 
outputPath) {
    auto startTime = std::chrono::high_resolution_clock::now();
    std::ifstream in(inputPath, std::ios::binary);
    if (!in.is_open()) {
        std::cerr << "Error: Cannot open input file: " << inputPath << "\n";
        return false;
    }
    HashTable<unsigned char, long long> freqTable(256);
    long long totalBytes = 0;
    char ch;
    while (in.get(ch)) {
        unsigned char uch = static_cast<unsigned char>(ch);
        long long* existing = freqTable.find(uch);
        if (existing != nullptr) {
            (*existing)++;
        } else {
            freqTable.insert(uch, 1);
        }
        totalBytes++;
    }
    if (totalBytes == 0) {
        std::cerr << "Error: Input file is empty.\n";
        return false;
    }
    HuffmanTree tree;
    tree.build(freqTable);
    std::string codeMap[256];
    lastCodeTable.clear();
    tree.generateCodes(codeMap, lastCodeTable);
    std::ofstream out(outputPath, std::ios::binary);
    if (!out.is_open()) {
        std::cerr << "Error: Cannot create output file: " << outputPath << "\n";
        return false;
    }
    // Write magic header "HUF1" and 8-byte original file size
    out.write("HUF1", 4);
    out.write(reinterpret_cast<const char*>(&totalBytes), sizeof(long long));
    BitWriter writer(out);