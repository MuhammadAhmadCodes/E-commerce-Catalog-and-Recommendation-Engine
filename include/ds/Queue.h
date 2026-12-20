// Queue.h
// First-in first-out queue template built on a singly linked list with front and rear pointers.
// Used for pending orders: the oldest order is always processed first.

#pragma once

// enqueue() adds at the rear and dequeue() removes from the front, both in O(1).
template <typename T>
class Queue {
    struct Node {
        T data;
        Node* next;
    };

    Node* front = nullptr;
    Node* rear = nullptr;
    int count = 0;

public:
    Queue() = default;
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;
    // The destructor frees every node, so the queue never leaks memory.
    ~Queue() { clear(); }

    // Adds a value at the rear. O(1).
    void enqueue(const T& value) {
        Node* node = new Node{value, nullptr};
        if (rear == nullptr) {
            front = node;
        } else {
            rear->next = node;
        }
        rear = node;
        count++;
    }

    // Removes the front value into out. Returns false if the queue is empty. O(1).
    bool dequeue(T& out) {
        if (front == nullptr) return false;
        Node* node = front;
        out = node->data;
        front = node->next;
        if (front == nullptr) rear = nullptr;
        delete node;
        count--;
        return true;
    }

    // Calls visit() on each element from front to rear without removing anything.
    template <typename Function>
    void forEach(Function visit) const {
        for (Node* node = front; node != nullptr; node = node->next) visit(node->data);
    }

    // Deletes every node.
    void clear() {
        while (front != nullptr) {
            Node* next = front->next;
            delete front;
            front = next;
        }
        rear = nullptr;
        count = 0;
    }

    int size() const { return count; }
    bool empty() const { return count == 0; }
};
