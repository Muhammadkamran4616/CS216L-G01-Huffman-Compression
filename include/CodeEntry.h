#ifndef CODEENTRY_H
#define CODEENTRY_H
#include <string>
struct CodeEntry {
    unsigned char symbol;
    long long frequency;
    std::string code;
    CodeEntry() : symbol(0), frequency(0), code("") {}
    CodeEntry(unsigned char sym, long long freq, const std::string& c)
        : symbol(sym), frequency(freq), code(c) {}
};
#endif