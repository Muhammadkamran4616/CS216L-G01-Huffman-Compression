#ifndef LISTNODE_H
#define LISTNODE_H

template <typename T>
struct ListNode {
    T data;
    ListNode<T>* next;

    ListNode(const T& val) : data(val), next(nullptr) {}
};

#endif
