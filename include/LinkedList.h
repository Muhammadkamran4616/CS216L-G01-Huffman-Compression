#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "ListNode.h"

template <typename T>
class LinkedList {
private:
    ListNode<T>* head;
    ListNode<T>* tail;
    int count;

    void copyFrom(const LinkedList<T>& other) {
        ListNode<T>* curr = other.head;
        while (curr != nullptr) {
            pushBack(curr->data);
            curr = curr->next;
        }
    }

public:
    LinkedList() : head(nullptr), tail(nullptr), count(0) {}

    LinkedList(const LinkedList<T>& other) : head(nullptr), tail(nullptr), count(0) {
        copyFrom(other);
    }

    LinkedList<T>& operator=(const LinkedList<T>& other) {
        if (this != &other) {
            clear();
            copyFrom(other);
        }
        return *this;
    }

    ~LinkedList() {
        clear();
    }

    void pushBack(const T& val) {
        ListNode<T>* node = new ListNode<T>(val);
        if (tail == nullptr) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
        count++;
    }

    void clear() {
        ListNode<T>* curr = head;
        while (curr != nullptr) {
            ListNode<T>* nxt = curr->next;
            delete curr;
            curr = nxt;
        }
        head = tail = nullptr;
        count = 0;
    }

    ListNode<T>* getHead() const { return head; }
    int size() const { return count; }
    bool isEmpty() const { return count == 0; }
};

#endif
