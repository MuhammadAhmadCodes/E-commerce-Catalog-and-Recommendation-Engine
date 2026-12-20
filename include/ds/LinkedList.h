// LinkedList.h
// Singly linked list template. Used for customer carts, the processed order history
// and the adjacency lists of the graph. Built from scratch with new and delete.

#pragma once

// Each node holds one value and a pointer to the next node.
// head and tail are both kept so that appending takes O(1).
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
    // The destructor frees every node, so the list never leaks memory.
    ~SinglyLinkedList() { clear(); }

    // Appends a value at the tail. O(1).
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

    // Returns a pointer to the first element for which matches() is true, or nullptr. O(n).
    template <typename Predicate>
    T* findIf(Predicate matches) {
        for (Node* node = head; node != nullptr; node = node->next) {
            if (matches(node->data)) return &node->data;
        }
        return nullptr;
    }

    // Deletes every element for which matches() is true and returns how many were removed.
    // Handles removing the head, the tail and the only node. O(n).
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

    // Calls visit() on each element from head to tail.
    template <typename Function>
    void forEach(Function visit) const {
        for (Node* node = head; node != nullptr; node = node->next) visit(node->data);
    }

    // Deletes every node and resets the list to empty.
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
