#pragma once
#include <string>

template <typename V>
class HashTable {
    struct Node {
        std::string key;
        V value;
        Node* next;
    };

    static const int INITIAL_CAPACITY = 101;

    Node** buckets;
    int capacity;
    int count = 0;

    static unsigned long hashOf(const std::string& key) {
        unsigned long hash = 5381;
        for (char c : key) hash = hash * 33 + static_cast<unsigned char>(c);
        return hash;
    }

    static Node** createBuckets(int size) {
        Node** created = new Node*[size];
        for (int i = 0; i < size; i++) created[i] = nullptr;
        return created;
    }

    void grow() {
        int newCapacity = capacity * 2 + 1;
        Node** newBuckets = createBuckets(newCapacity);
        for (int i = 0; i < capacity; i++) {
            Node* node = buckets[i];
            while (node != nullptr) {
                Node* next = node->next;
                int index = hashOf(node->key) % newCapacity;
                node->next = newBuckets[index];
                newBuckets[index] = node;
                node = next;
            }
        }
        delete[] buckets;
        buckets = newBuckets;
        capacity = newCapacity;
    }

public:
    HashTable() : buckets(createBuckets(INITIAL_CAPACITY)), capacity(INITIAL_CAPACITY) {}
    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    ~HashTable() {
        clear();
        delete[] buckets;
    }

    V* find(const std::string& key) {
        for (Node* node = buckets[hashOf(key) % capacity]; node != nullptr; node = node->next) {
            if (node->key == key) return &node->value;
        }
        return nullptr;
    }

    bool insert(const std::string& key, const V& value) {
        if (find(key) != nullptr) return false;
        if ((count + 1) * 4 > capacity * 3) grow();
        int index = hashOf(key) % capacity;
        buckets[index] = new Node{key, value, buckets[index]};
        count++;
        return true;
    }

    bool remove(const std::string& key) {
        int index = hashOf(key) % capacity;
        Node* previous = nullptr;
        for (Node* node = buckets[index]; node != nullptr; node = node->next) {
            if (node->key == key) {
                if (previous == nullptr) buckets[index] = node->next;
                else previous->next = node->next;
                delete node;
                count--;
                return true;
            }
            previous = node;
        }
        return false;
    }

    void clear() {
        for (int i = 0; i < capacity; i++) {
            while (buckets[i] != nullptr) {
                Node* next = buckets[i]->next;
                delete buckets[i];
                buckets[i] = next;
            }
        }
        count = 0;
    }

    int size() const { return count; }
    int bucketCount() const { return capacity; }

    int longestChain() const {
        int longest = 0;
        for (int i = 0; i < capacity; i++) {
            int length = 0;
            for (Node* node = buckets[i]; node != nullptr; node = node->next) length++;
            if (length > longest) longest = length;
        }
        return longest;
    }
};
