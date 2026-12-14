#ifndef CODELIST_H
#define CODELIST_H
#include <string>
#include "LinkedList.h"
#include "CodeEntry.h"
class CodeList {
private:
    LinkedList<CodeEntry> entries;
public:
    void addEntry(unsigned char symbol, long long frequency, const std::string& code);
    std::string getCode(unsigned char symbol) const;
    void clear();
    int size() const;
    void displayTable() const;
    const LinkedList<CodeEntry>& getEntries() const;
};
#endif