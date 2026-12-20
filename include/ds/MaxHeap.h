// MaxHeap.h
// Binary max-heap template stored in a dynamic array. The parent of index i is (i - 1) / 2
// and its children are 2i + 1 and 2i + 2. The largest element is always at index 0.
// Used to pick the Top 5 recommendations: push O(log n), pop O(log n).

#pragma once

// items grows by doubling when it is full.
template <typename T>
class MaxHeap {
    T* items;
    int capacity;
    int count = 0;

    // Swaps two elements of the array.
    void swapAt(int a, int b) {
        T temp = items[a];
        items[a] = items[b];
        items[b] = temp;
    }

    // Moves a new element up while it is larger than its parent.
    void siftUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;
            if (!(items[parent] < items[index])) return;
            swapAt(parent, index);
            index = parent;
        }
    }

    // Moves an element down, swapping with its larger child, until the heap order is restored.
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

    // Doubles the capacity and copies the elements.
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
    // The destructor frees the array.
    ~MaxHeap() { delete[] items; }

    // Adds an element at the end and sifts it up. O(log n).
    void push(const T& value) {
        if (count == capacity) grow();
        items[count] = value;
        siftUp(count);
        count++;
    }

    // Removes the largest element: the last element replaces the root and is sifted down. O(log n).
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
