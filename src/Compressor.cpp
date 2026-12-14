#include "Compressor.h"
#include "HashTable.h"
#include "HuffmanTree.h"
#include "BitWriter.h"
#include "BitReader.h"
#include <fstream>
#include <iostream>
#include <iomanip>
#include <chrono>

bool Compressor::compress(const std::string& inputPath, const std::string& outputPath) {
    auto startTime = std::chrono::high_resolution_clock::now();
    std::ifstream in(inputPath, std::ios::binary);
    if (!in.is_open()) {
        std::cerr << "Error: Cannot open input file: " << inputPath << "\n";
        return false;
    }

    HashTable<char, long long> freqTable(256);
    long long totalBytes = 0;
    char ch;
    while (in.get(ch)) {
        freqTable.increment(ch);
        totalBytes++;
    }

    if (totalBytes == 0) {
        std::cerr << "Error: Input file is empty.\n";
        return false;
    }

    HuffmanTree tree;
    tree.build(freqTable);
    lastCodeTable.clear();
    tree.generateCodes(lastCodeTable);

    std::string codeMap[256];
    ListNode<CodeEntry>* curr = lastCodeTable.getEntries().getHead();
    while (curr != nullptr) {
        codeMap[curr->data.symbol] = curr->data.code;
        curr = curr->next;
    }

    std::ofstream out(outputPath, std::ios::binary);
    if (!out.is_open()) {
        std::cerr << "Error: Cannot create output file: " << outputPath << "\n";
        return false;
    }

    out.write("HUF1", 4);
    out.write(reinterpret_cast<const char*>(&totalBytes), sizeof(long long));

    BitWriter writer(out);
    tree.writeHeader(writer);

    in.clear();
    in.seekg(0, std::ios::beg);
    while (in.get(ch)) {
        unsigned char uch = static_cast<unsigned char>(ch);
        writer.writeBits(codeMap[uch]);
    }
    writer.flush();
    in.close();
    out.close();

    std::ifstream outCheck(outputPath, std::ios::binary | std::ios::ate);
    long long compressedBytes = outCheck.is_open() ? static_cast<long long>(outCheck.tellg()) : 0;
    outCheck.close();

    lastRatio = (1.0 - (static_cast<double>(compressedBytes) / static_cast<double>(totalBytes))) * 100.0;
    auto endTime = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(endTime - startTime).count();

    std::cout << "Original Size: " << totalBytes << " bytes | Compressed Size: " << compressedBytes << " bytes\n";
    std::cout << std::fixed << std::setprecision(2) << "Compression Time: " << ms << " ms\n";
    return true;
}

bool Compressor::decompress(const std::string& inputPath, const std::string& outputPath) {
    auto startTime = std::chrono::high_resolution_clock::now();
    std::ifstream in(inputPath, std::ios::binary);
    if (!in.is_open()) {
        std::cerr << "Error: Cannot open compressed file: " << inputPath << "\n";
        return false;
    }

    char magic[4];
    in.read(magic, 4);
    if (in.gcount() != 4 || magic[0] != 'H' || magic[1] != 'U' || magic[2] != 'F' || magic[3] != '1') {
        std::cerr << "Error: Invalid .huf file format.\n";
        return false;
    }

    long long totalBytes = 0;
    in.read(reinterpret_cast<char*>(&totalBytes), sizeof(long long));

    BitReader reader(in);
    HuffmanTree tree;
    tree.readHeader(reader);
    lastCodeTable.clear();
    tree.generateCodes(lastCodeTable);

    std::ofstream out(outputPath, std::ios::binary);
    if (!out.is_open()) {
        std::cerr << "Error: Cannot create output file: " << outputPath << "\n";
        return false;
    }

    for (long long i = 0; i < totalBytes; i++) {
        unsigned char sym = tree.decodeSymbol(reader);
        out.put(static_cast<char>(sym));
    }

    in.close();
    out.close();
    auto endTime = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(endTime - startTime).count();
    std::cout << std::fixed << std::setprecision(2) << "Decompression Time: " << ms << " ms\n";
    return true;
}

void Compressor::showCodeTable() const {
    if (lastCodeTable.size() == 0) {
        std::cout << "No Huffman code table available yet. Compress or decompress a file first.\n";
        return;
    }
    lastCodeTable.displayTable();
}

bool Compressor::verifyIdentical(const std::string& fileA, const std::string& fileB) const {
    std::ifstream a(fileA, std::ios::binary);
    std::ifstream b(fileB, std::ios::binary);
    if (!a.is_open() || !b.is_open()) {
        std::cerr << "Error: Could not open one or both files for verification.\n";
        return false;
    }
    char ca, cb;
    long long pos = 0;
    while (true) {
        bool ra = static_cast<bool>(a.get(ca));
        bool rb = static_cast<bool>(b.get(cb));
        if (ra != rb) {
            std::cout << "MISMATCH: Files have different sizes (differs at byte " << pos << ").\n";
            return false;
        }
        if (!ra && !rb) break;
        if (ca != cb) {
            std::cout << "MISMATCH: Byte difference at offset " << pos << ".\n";
            return false;
        }
        pos++;
    }
    std::cout << "VERIFIED IDENTICAL: Both files match byte-for-byte (" << pos << " bytes).\n";
    return true;
}
