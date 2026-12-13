#ifndef MINHEAP_H
#define MINHEAP_H

template <typename T>
class MinHeap {
private:
    T* arr;
    int capacity;
    int count;

    void heapifyUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (*arr[i] < *arr[parent]) {
                T temp = arr[i];
                arr[i] = arr[parent];
                arr[parent] = temp;
                i = parent;
            } else {
                break;
            }
        }
    }

    void heapifyDown(int i) {
        while (true) {
            int smallest = i;
            int left = 2 * i + 1;
            int right = 2 * i + 2;

            if (left < count && *arr[left] < *arr[smallest]) {
                smallest = left;
            }
            if (right < count && *arr[right] < *arr[smallest]) {
                smallest = right;
            }
            if (smallest != i) {
                T temp = arr[i];
                arr[i] = arr[smallest];
                arr[smallest] = temp;
                i = smallest;
            } else {
                break;
            }
        }
    }

    void resize() {
        int newCap = capacity * 2;
        T* newArr = new T[newCap];
        for (int i = 0; i < count; i++) {
            newArr[i] = arr[i];
        }
        delete[] arr;
        arr = newArr;
        capacity = newCap;
    }

public:
    MinHeap(int cap = 64) : capacity(cap), count(0) {
        arr = new T[capacity];
    }

    ~MinHeap() {
        delete[] arr;
    }

    void push(T item) {
        if (count == capacity) {
            resize();
        }
        arr[count] = item;
        heapifyUp(count);
        count++;
    }

    T pop() {
        if (count == 0) {
            return nullptr;
        }
        T topItem = arr[0];
        count--;
        if (count > 0) {
            arr[0] = arr[count];
            heapifyDown(0);
        }
        return topItem;
    }

    T top() const {
        if (count == 0) {
            return nullptr;
        }
        return arr[0];
    }

    bool isEmpty() const {
        return count == 0;
    }

    int size() const {
        return count;
    }
};

#endif