#pragma once

template <typename K, typename V>
class AVLTree {
    struct Node {
        K key;
        V value;
        Node* left;
        Node* right;
        int height;
    };

    Node* root = nullptr;
    int count = 0;

    static int heightOf(Node* node) { return node == nullptr ? 0 : node->height; }

    static void updateHeight(Node* node) {
        int left = heightOf(node->left);
        int right = heightOf(node->right);
        node->height = 1 + (left > right ? left : right);
    }

    static Node* rotateRight(Node* node) {
        Node* pivot = node->left;
        node->left = pivot->right;
        pivot->right = node;
        updateHeight(node);
        updateHeight(pivot);
        return pivot;
    }

    static Node* rotateLeft(Node* node) {
        Node* pivot = node->right;
        node->right = pivot->left;
        pivot->left = node;
        updateHeight(node);
        updateHeight(pivot);
        return pivot;
    }

    static Node* rebalance(Node* node) {
        updateHeight(node);
        int balance = heightOf(node->left) - heightOf(node->right);
        if (balance > 1) {
            if (heightOf(node->left->left) < heightOf(node->left->right)) {
                node->left = rotateLeft(node->left);
            }
            return rotateRight(node);
        }
        if (balance < -1) {
            if (heightOf(node->right->right) < heightOf(node->right->left)) {
                node->right = rotateRight(node->right);
            }
            return rotateLeft(node);
        }
        return node;
    }

    Node* insertAt(Node* node, const K& key, const V& value, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            return new Node{key, value, nullptr, nullptr, 1};
        }
        if (key < node->key) {
            node->left = insertAt(node->left, key, value, inserted);
        } else if (node->key < key) {
            node->right = insertAt(node->right, key, value, inserted);
        } else {
            return node;
        }
        return rebalance(node);
    }

    static Node* detachMin(Node* node, Node*& smallest) {
        if (node->left == nullptr) {
            smallest = node;
            return node->right;
        }
        node->left = detachMin(node->left, smallest);
        return rebalance(node);
    }

    Node* removeAt(Node* node, const K& key, bool& removed) {
        if (node == nullptr) return nullptr;
        if (key < node->key) {
            node->left = removeAt(node->left, key, removed);
        } else if (node->key < key) {
            node->right = removeAt(node->right, key, removed);
        } else {
            removed = true;
            Node* left = node->left;
            Node* right = node->right;
            delete node;
            if (right == nullptr) return left;
            Node* successor = nullptr;
            right = detachMin(right, successor);
            successor->left = left;
            successor->right = right;
            return rebalance(successor);
        }
        return rebalance(node);
    }

    template <typename Function>
    static void inOrder(Node* node, Function& visit) {
        if (node == nullptr) return;
        inOrder(node->left, visit);
        visit(node->key, node->value);
        inOrder(node->right, visit);
    }

    template <typename Function>
    static void rangeSearch(Node* node, const K& low, const K& high, Function& visit) {
        if (node == nullptr) return;
        if (low < node->key) rangeSearch(node->left, low, high, visit);
        if (!(node->key < low) && !(high < node->key)) visit(node->key, node->value);
        if (node->key < high) rangeSearch(node->right, low, high, visit);
    }

    static void destroy(Node* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    AVLTree() = default;
    AVLTree(const AVLTree&) = delete;
    AVLTree& operator=(const AVLTree&) = delete;
    ~AVLTree() { clear(); }

    bool insert(const K& key, const V& value) {
        bool inserted = false;
        root = insertAt(root, key, value, inserted);
        if (inserted) count++;
        return inserted;
    }

    bool remove(const K& key) {
        bool removed = false;
        root = removeAt(root, key, removed);
        if (removed) count--;
        return removed;
    }

    V* find(const K& key) {
        Node* node = root;
        while (node != nullptr) {
            if (key < node->key) node = node->left;
            else if (node->key < key) node = node->right;
            else return &node->value;
        }
        return nullptr;
    }

    template <typename Function>
    void forEach(Function visit) {
        inOrder(root, visit);
    }

    template <typename Function>
    void forRange(const K& low, const K& high, Function visit) {
        rangeSearch(root, low, high, visit);
    }

    void clear() {
        destroy(root);
        root = nullptr;
        count = 0;
    }

    int size() const { return count; }
    int height() const { return heightOf(root); }
};
