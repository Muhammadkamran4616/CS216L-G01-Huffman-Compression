#ifndef HUFFMANTREE_H
#define HUFFMANTREE_H

#include <string>
#include "HuffmanNode.h"
#include "HashTable.h"
#include "MinHeap.h"

class CodeList;
class BitWriter;
class BitReader;

class HuffmanTree {
private:
    HuffmanNode* root;

    void destroy(HuffmanNode* n);
    void buildCodes(HuffmanNode* n, std::string path, CodeList& out);
    void serializeNode(HuffmanNode* n, BitWriter& bw);
    HuffmanNode* deserializeNode(BitReader& br);

public:
    HuffmanTree();
    ~HuffmanTree();

    void clear();
    void build(HashTable<char, long long>& freq);
    void generateCodes(CodeList& out);
    void writeHeader(BitWriter& bw);
    void readHeader(BitReader& br);
    unsigned char decodeSymbol(BitReader& br);
    HuffmanNode* getRoot() const;
};

#endif