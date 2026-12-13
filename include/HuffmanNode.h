#ifndef HUFFMANNODE_H
#define HUFFMANNODE_H

class HuffmanNode {
public:
    unsigned char symbol;
    long long freq;
    HuffmanNode* left;
    HuffmanNode* right;

    HuffmanNode(unsigned char s, long long f)
        : symbol(s), freq(f), left(nullptr), right(nullptr) {}

    HuffmanNode(long long f, HuffmanNode* l, HuffmanNode* r)
        : symbol(0), freq(f), left(l), right(r) {}

    bool isLeaf() const {
        return (left == nullptr && right == nullptr);
    }

    bool operator<(const HuffmanNode& other) const {
        return freq < other.freq;
    }
};

#endif