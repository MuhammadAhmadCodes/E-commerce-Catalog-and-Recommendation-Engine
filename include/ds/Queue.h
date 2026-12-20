#pragma once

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
    ~Queue() { clear(); }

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

    template <typename Function>
    void forEach(Function visit) const {
        for (Node* node = front; node != nullptr; node = node->next) visit(node->data);
    }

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
