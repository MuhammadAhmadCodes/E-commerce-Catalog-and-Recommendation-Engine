// HashTable.h
// Hash table template that maps a string key to a value. Collisions are handled by separate
// chaining (each bucket is a linked list). The table doubles when the load factor passes 0.75,
// so find, insert and remove take O(1) on average. Used for lookup of products by SKU.

#pragma once
#include <string>

// buckets is a dynamic array of linked-list heads.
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

    // djb2 string hash: hash = hash * 33 + character.
    static unsigned long hashOf(const std::string& key) {
        unsigned long hash = 5381;
        for (char c : key) hash = hash * 33 + static_cast<unsigned char>(c);
        return hash;
    }

    // Allocates an array of empty buckets.
    static Node** createBuckets(int size) {
        Node** created = new Node*[size];
        for (int i = 0; i < size; i++) created[i] = nullptr;
        return created;
    }

    // Resizing: allocates a larger bucket array and moves every node to its new bucket
    // (the hash index depends on the capacity, so every node is re-inserted).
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

    // The destructor frees all nodes and then the bucket array.
    ~HashTable() {
        clear();
        delete[] buckets;
    }

    // Walks the chain of the key's bucket. Returns a pointer to the value or nullptr.
    V* find(const std::string& key) {
        for (Node* node = buckets[hashOf(key) % capacity]; node != nullptr; node = node->next) {
            if (node->key == key) return &node->value;
        }
        return nullptr;
    }

    // Inserts at the head of the bucket. Returns false for a duplicate key.
    // Grows the table first if the load factor would exceed 0.75.
    bool insert(const std::string& key, const V& value) {
        if (find(key) != nullptr) return false;
        if ((count + 1) * 4 > capacity * 3) grow();
        int index = hashOf(key) % capacity;
        buckets[index] = new Node{key, value, buckets[index]};
        count++;
        return true;
    }

    // Unlinks and deletes the node, handling the head of the chain separately.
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

    // Deletes every node but keeps the bucket array.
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

    // Length of the longest chain (shown on the Statistics screen to prove hashing is even).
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
