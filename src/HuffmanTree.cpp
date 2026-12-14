#include "../include/HuffmanTree.h"
#include "../include/CodeList.h"
#include "../include/CodeEntry.h"
#include "../include/BitWriter.h"
#include "../include/BitReader.h"

HuffmanTree::HuffmanTree() : root(nullptr) {}

HuffmanTree::~HuffmanTree() {
    clear();
}

void HuffmanTree::clear() {
    destroy(root);
    root = nullptr;
}

void HuffmanTree::destroy(HuffmanNode* n) {
    if (n == nullptr) return;
    destroy(n->left);
    destroy(n->right);
    delete n;
}

void HuffmanTree::build(HashTable<char, long long>& freq) {
    clear();
    MinHeap<HuffmanNode*> pq(256);

    for (int i = 0; i < 256; i++) {
        char ch = static_cast<char>(i);
        long long count = 0;
        if (freq.get(ch, count) && count > 0) {
            pq.push(new HuffmanNode(static_cast<unsigned char>(i), count));
        }
    }

    if (pq.isEmpty()) {
        return;
    }

    // Edge case: file contains only 1 unique character
    if (pq.size() == 1) {
        HuffmanNode* only = pq.pop();
        root = new HuffmanNode(only->freq, only, nullptr);
        return;
    }

    while (pq.size() > 1) {
        HuffmanNode* left = pq.pop();
        HuffmanNode* right = pq.pop();
        HuffmanNode* parent = new HuffmanNode(left->freq + right->freq, left, right);
        pq.push(parent);
    }

    root = pq.pop();
}

void HuffmanTree::buildCodes(HuffmanNode* n, std::string path, CodeList& out) {
    if (n == nullptr) return;

    if (n->isLeaf()) {
        std::string finalCode = path.empty() ? "0" : path;
        CodeEntry entry(n->symbol, n->freq, finalCode);
        out.addEntry(entry.symbol, entry.frequency, entry.code);
        return;
    }

    buildCodes(n->left, path + "0", out);
    buildCodes(n->right, path + "1", out);
}

void HuffmanTree::generateCodes(CodeList& out) {
    if (root == nullptr) return;
    buildCodes(root, "", out);
}

void HuffmanTree::serializeNode(HuffmanNode* n, BitWriter& bw) {
    if (n == nullptr) return;

    if (n->isLeaf()) {
        bw.writeBit(1);
        bw.writeByte(n->symbol);
    } else {
        bw.writeBit(0);
        serializeNode(n->left, bw);
        serializeNode(n->right, bw);
    }
}

void HuffmanTree::writeHeader(BitWriter& bw) {
    if (root == nullptr) {
        bw.writeBit(0);
        return;
    }
    serializeNode(root, bw);
}

HuffmanNode* HuffmanTree::deserializeNode(BitReader& br) {
    int bit = br.readBit();
    if (bit == -1) return nullptr;

    if (bit == 1) {
        unsigned char sym = 0; br.readByte(sym);
        return new HuffmanNode(sym, 0);
    } else {
        HuffmanNode* left = deserializeNode(br);
        HuffmanNode* right = deserializeNode(br);
        return new HuffmanNode(0, left, right);
    }
}

void HuffmanTree::readHeader(BitReader& br) {
    clear();
    root = deserializeNode(br);
}

unsigned char HuffmanTree::decodeSymbol(BitReader& br) {
    HuffmanNode* curr = root;
    if (curr == nullptr) return 0;

    // Single unique character tree
    if (curr->left != nullptr && curr->right == nullptr && curr->left->isLeaf()) {
        br.readBit();
        return curr->left->symbol;
    }

    while (curr != nullptr && !curr->isLeaf()) {
        int bit = br.readBit();
        if (bit == 0) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }

    return (curr != nullptr) ? curr->symbol : 0;
}

HuffmanNode* HuffmanTree::getRoot() const {
    return root;
}
