#pragma once

template <typename T>
class MaxHeap {
    T* items;
    int capacity;
    int count = 0;

    void swapAt(int a, int b) {
        T temp = items[a];
        items[a] = items[b];
        items[b] = temp;
    }

    void siftUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (!(items[parent] < items[index])) return;
            swapAt(parent, index);
            index = parent;
        }
    }

    void siftDown(int index) {
        while (true) {
            int left = 2 * index + 1;
            int right = left + 1;
            int largest = index;
            if (left < count && items[largest] < items[left]) largest = left;
            if (right < count && items[largest] < items[right]) largest = right;
            if (largest == index) return;
            swapAt(index, largest);
            index = largest;
        }
    }

    void grow() {
        T* bigger = new T[capacity * 2];
        for (int i = 0; i < count; i++) bigger[i] = items[i];
        delete[] items;
        items = bigger;
        capacity *= 2;
    }

public:
    MaxHeap() : items(new T[16]), capacity(16) {}
    MaxHeap(const MaxHeap&) = delete;
    MaxHeap& operator=(const MaxHeap&) = delete;
    ~MaxHeap() { delete[] items; }

    void push(const T& value) {
        if (count == capacity) grow();
        items[count] = value;
        siftUp(count);
        count++;
    }

    bool pop(T& out) {
        if (count == 0) return false;
        out = items[0];
        count--;
        items[0] = items[count];
        siftDown(0);
        return true;
    }

    int size() const { return count; }
};
