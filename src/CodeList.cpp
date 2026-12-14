#include "CodeList.h"
#include <iostream>
#include <iomanip>
void CodeList::addEntry(unsigned char symbol, long long frequency, const std::string& 
code) {
    entries.pushBack(CodeEntry(symbol, frequency, code));
}
std::string CodeList::getCode(unsigned char symbol) const {
    ListNode<CodeEntry>* curr = entries.getHead();
    while (curr != nullptr) {
        if (curr->data.symbol == symbol) {
            return curr->data.code;
        }
        curr = curr->next;
    }
    return "";
}
void CodeList::clear() {
    entries.clear();
}
int CodeList::size() const {
    return entries.size();
}
const LinkedList<CodeEntry>& CodeList::getEntries() const {
    return entries;
}
void CodeList::displayTable() const {
    std::cout << "\n------------------------------------------------------------\n";
    std::cout << std::left << std::setw(12) << "ASCII"
              << std::setw(14) << "Character"
              << std::setw(16) << "Frequency"
              << "Huffman Code\n";
    std::cout << "------------------------------------------------------------\n";
    ListNode<CodeEntry>* curr = entries.getHead();
    while (curr != nullptr) {
        unsigned char ch = curr->data.symbol;
        std::string label;
        if (ch == '\n') label = "\\n";
        else if (ch == '\r') label = "\\r";
        else if (ch == '\t') label = "\\t";
        else if (ch == ' ') label = "' ' (space)";
        else if (ch >= 32 && ch <= 126) label = std::string(1, static_cast<char>(ch));
        else label = "NON-PRINT";
        std::cout << std::left << std::setw(12) << static_cast<int>(ch)
                  << std::setw(14) << label
                  << std::setw(16) << curr->data.frequency
                  << curr->data.code << "\n";
        curr = curr->next;
    }    std::cout << "------------------------------------------------------------\n";
}
