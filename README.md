# CS216L Data Structures & Algorithms — Final Project (G01)
## Project P5: Huffman File Compression Utility

A console-based lossless file compression and decompression utility implemented in C++ using custom-built data structures from scratch (no STL containers used).

---

### Group Members (Group G01)
* **Kamran** — Custom HashTable, MinHeap, HuffmanTree, DatasetGenerator, CLI Menu
* **Bilal Khalid (2502076)** — Singly LinkedList, CodeList, BitWriter, BitReader, Compressor Pipeline

---

### Custom Data Structures Implemented
1. **HashTable with Separate Chaining (`HashNode.h`, `HashTable.h`):**
   - Stores byte frequencies (`char` → `long long`) in $O(1)$ average time with automatic rehashing when load factor exceeds `0.75`.
2. **Dynamic Array MinHeap (`MinHeap.h`):**
   - Priority queue used to extract the two lowest-frequency `HuffmanNode*` pointers in $O(\log n)$ time during tree construction.
3. **Binary Huffman Tree (`HuffmanNode.h`, `HuffmanTree.h`, `HuffmanTree.cpp`):**
   - Builds optimal prefix-free binary codes and serializes/deserializes the tree header directly into the `.huf` binary stream.
4. **Singly LinkedList & Code Table (`ListNode.h`, `LinkedList.h`, `CodeEntry.h`, `CodeList.h`, `CodeList.cpp`):**
   - Stores generated Huffman codes and prints a formatted symbol-to-code lookup table.
5. **Bit-Level Binary I/O (`BitWriter.h`, `BitWriter.cpp`, `BitReader.h`, `BitReader.cpp`):**
   - Packs variable-length bit strings into 8-bit bytes and unpacks bit-by-bit during decompression.

---

### Project Directory Structure
```text
CS216L-G01-Huffman-Compression/
├── include/          # Header files (.h)
├── src/              # Implementation files (.cpp)
├── data/             # Generated test datasets & compressed .huf files
└── README.md         # Project documentation