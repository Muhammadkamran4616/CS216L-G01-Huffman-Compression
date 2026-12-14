#include "../include/Menu.h"
#include "../include/DatasetGenerator.h"
#include <iostream>
#include <cstdlib>

int Menu::readInt(int lo, int hi) {
    std::string line;
    while (true) {
        std::cout << "Enter choice (" << lo << "-" << hi << "): ";
        if (!std::getline(std::cin, line)) {
            return lo;
        }
        if (line.empty()) {
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        bool valid = true;
        for (size_t i = 0; i < line.size(); i++) {
            if (i == 0 && (line[i] == '-' || line[i] == '+')) continue;
            if (line[i] < '0' || line[i] > '9') {
                valid = false;
                break;
            }
        }
        if (!valid) {
            std::cout << "Invalid input. Numbers only.\n";
            continue;
        }
        int val = std::atoi(line.c_str());
        if (val < lo || val > hi) {
            std::cout << "Out of range. Try again.\n";
            continue;
        }
        return val;
    }
}

std::string Menu::readPath(const std::string& prompt) {
    std::string path;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, path)) return "";
        if (!path.empty()) return path;
        std::cout << "Path cannot be empty. Try again.\n";
    }
}

void Menu::run() {
    while (true) {
        std::cout << "\n========================================\n";
        std::cout << "   HUFFMAN FILE COMPRESSION UTILITY\n";
        std::cout << "========================================\n";
        std::cout << "1. Generate Test Dataset (1,000+ records)\n";
        std::cout << "2. Generate Large Benchmark File (1 MB+)\n";
        std::cout << "3. Compress a File (.huf)\n";
        std::cout << "4. Decompress a File (.huf)\n";
        std::cout << "5. Show Huffman Code Table\n";
        std::cout << "6. Verify Two Files Byte-by-Byte\n";
        std::cout << "7. Exit\n";

        int choice = readInt(1, 7);

        if (choice == 1) {
            std::string path = readPath("Enter output path (e.g., data/dataset_1000.txt): ");
            std::cout << "Number of records (minimum 1000): ";
            int recs = readInt(1000, 1000000);
            if (DatasetGenerator::generateText(path, recs)) {
                std::cout << "Dataset generated successfully at: " << path << "\n";
            } else {
                std::cout << "Failed to create dataset file.\n";
            }
        } else if (choice == 2) {
            std::string path = readPath("Enter output path (e.g., data/large_1mb.txt): ");
            std::cout << "Size in KB (minimum 1024 KB = 1 MB): ";
            int kb = readInt(1024, 102400);
            if (DatasetGenerator::generateLargeFile(path, static_cast<long long>(kb) * 1024LL)) {
                std::cout << "Large benchmark file generated (" << kb << " KB) at: " << path << "\n";
            } else {
                std::cout << "Failed to generate large file.\n";
            }
        } else if (choice == 3) {
            std::string inPath = readPath("Enter input file path: ");
            std::string outPath = readPath("Enter compressed output path (e.g., data/out.huf): ");
            if (engine.compress(inPath, outPath)) {
                std::cout << "Compression successful!\n";
                std::cout << "Space Saved (Compression Ratio): " << engine.compressionRatio() << "%\n";
            }
        } else if (choice == 4) {
            std::string inPath = readPath("Enter compressed (.huf) file path: ");
            std::string outPath = readPath("Enter decompressed output path: ");
            if (engine.decompress(inPath, outPath)) {
                std::cout << "Decompression successful! Output saved to: " << outPath << "\n";
            }
        } else if (choice == 5) {
            engine.showCodeTable();
        } else if (choice == 6) {
            std::string fileA = readPath("Enter original file path: ");
            std::string fileB = readPath("Enter decompressed file path: ");
            engine.verifyIdentical(fileA, fileB);
        } else if (choice == 7) {
            std::cout << "Exiting program. Goodbye!\n";
            break;
        }
    }
}