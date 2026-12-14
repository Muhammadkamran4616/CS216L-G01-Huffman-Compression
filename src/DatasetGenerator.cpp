#include "../include/DatasetGenerator.h"
#include <fstream>
#include <cstdlib>
#include <ctime>

bool DatasetGenerator::generateText(const std::string& path, int records) {
    std::ofstream out(path.c_str());
    if (!out.is_open()) return false;

    const char* words[] = {
        "Islamabad", "Rawalpindi", "Huffman", "Compression", "Algorithm",
        "DataStructure", "BinaryTree", "MinHeap", "HashTable", "LinkedList",
        "University", "Semester", "Student", "Network", "Storage",
        "Efficiency", "Frequency", "Encoding", "Decoding", "BitStream"
    };
    int wordCount = 20;

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    for (int i = 1; i <= records; i++) {
        out << "REC_" << i << " | ";
        for (int j = 0; j < 8; j++) {
            out << words[std::rand() % wordCount] << " ";
        }
        out << "\n";
    }

    out.close();
    return true;
}

bool DatasetGenerator::generateLargeFile(const std::string& path, long long bytes) {
    std::ofstream out(path.c_str(), std::ios::binary);
    if (!out.is_open()) return false;

    const std::string sampleLine =
        "CS216L Data Structures Lab Project - Huffman File Compression Benchmark Line 0123456789 ABCDEFGHIJKLMNOPQRSTUVWXYZ abcdefghijklmnopqrstuvwxyz.\n";

    long long written = 0;
    while (written < bytes) {
        long long remaining = bytes - written;
        if (remaining >= static_cast<long long>(sampleLine.size())) {
            out.write(sampleLine.c_str(), sampleLine.size());
            written += sampleLine.size();
        } else {
            out.write(sampleLine.c_str(), remaining);
            written += remaining;
        }
    }

    out.close();
    return true;
}