#pragma once

template <typename T>
class SinglyLinkedList {
    struct Node {
        T data;
        Node* next;
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    int count = 0;

public:
    SinglyLinkedList() = default;
    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;
    ~SinglyLinkedList() { clear(); }

    void pushBack(const T& value) {
        Node* node = new Node{value, nullptr};
        if (tail == nullptr) {
            head = node;
        } else {
            tail->next = node;
        }
        tail = node;
        count++;
    }

    template <typename Predicate>
    T* findIf(Predicate matches) {
        for (Node* node = head; node != nullptr; node = node->next) {
            if (matches(node->data)) return &node->data;
        }
        return nullptr;
    }

    template <typename Predicate>
    int removeIf(Predicate matches) {
        int removed = 0;
        Node* previous = nullptr;
        Node* node = head;
        while (node != nullptr) {
            Node* next = node->next;
            if (matches(node->data)) {
                if (previous == nullptr) head = next;
                else previous->next = next;
                if (node == tail) tail = previous;
                delete node;
                count--;
                removed++;
            } else {
                previous = node;
            }
            node = next;
        }
        return removed;
    }

    template <typename Function>
    void forEach(Function visit) const {
        for (Node* node = head; node != nullptr; node = node->next) visit(node->data);
    }

    void clear() {
        while (head != nullptr) {
            Node* next = head->next;
            delete head;
            head = next;
        }
        tail = nullptr;
        count = 0;
    }

    int size() const { return count; }
    bool empty() const { return count == 0; }
};
