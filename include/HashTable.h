#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "HashNode.h"

template <typename K, typename V>
class HashTable {
private:
    HashNode<K, V>** buckets;
    int capacity;
    int count;

    int hash(K key) const {
        unsigned long h = static_cast<unsigned long>(key);
        return static_cast<int>(h % capacity);
    }

    void rehash() {
        int oldCap = capacity;
        HashNode<K, V>** oldBuckets = buckets;

        capacity *= 2;
        buckets = new HashNode<K, V>*[capacity];
        for (int i = 0; i < capacity; i++) {
            buckets[i] = nullptr;
        }
        count = 0;

        for (int i = 0; i < oldCap; i++) {
            HashNode<K, V>* curr = oldBuckets[i];
            while (curr != nullptr) {
                insert(curr->key, curr->value);
                HashNode<K, V>* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
        delete[] oldBuckets;
    }

public:
    HashTable(int cap = 64) : capacity(cap), count(0) {
        buckets = new HashNode<K, V>*[capacity];
        for (int i = 0; i < capacity; i++) {
            buckets[i] = nullptr;
        }
    }

    ~HashTable() {
        clear();
        delete[] buckets;
    }

    void clear() {
        for (int i = 0; i < capacity; i++) {
            HashNode<K, V>* curr = buckets[i];
            while (curr != nullptr) {
                HashNode<K, V>* temp = curr;
                curr = curr->next;
                delete temp;
            }
            buckets[i] = nullptr;
        }
        count = 0;
    }

    void insert(K key, V value) {
        if (static_cast<double>(count + 1) / capacity > 0.75) {
            rehash();
        }
        int idx = hash(key);
        HashNode<K, V>* curr = buckets[idx];
        while (curr != nullptr) {
            if (curr->key == key) {
                curr->value = value;
                return;
            }
            curr = curr->next;
        }
        HashNode<K, V>* newNode = new HashNode<K, V>(key, value);
        newNode->next = buckets[idx];
        buckets[idx] = newNode;
        count++;
    }

    void increment(K key) {
        int idx = hash(key);
        HashNode<K, V>* curr = buckets[idx];
        while (curr != nullptr) {
            if (curr->key == key) {
                curr->value++;
                return;
            }
            curr = curr->next;
        }
        insert(key, 1);
    }

    bool get(K key, V& out) const {
        int idx = hash(key);
        HashNode<K, V>* curr = buckets[idx];
        while (curr != nullptr) {
            if (curr->key == key) {
                out = curr->value;
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    bool contains(K key) const {
        V dummy;
        return get(key, dummy);
    }

    int size() const {
        return count;
    }
};

#endif