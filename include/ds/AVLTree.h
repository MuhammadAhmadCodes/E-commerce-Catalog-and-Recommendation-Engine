// AVLTree.h
// Self-balancing binary search tree template (AVL tree). For every node the heights of the
// left and right subtrees differ by at most 1, so insert, remove and find take O(log n).
// Used for products by ID, products by price, customers and the graph's vertex index.

#pragma once

// Each node stores a key, a value, two child pointers and its height.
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

    // Height of an empty subtree is 0.
    static int heightOf(Node* node) { return node == nullptr ? 0 : node->height; }

    // Height = 1 + the taller child.
    static void updateHeight(Node* node) {
        int left = heightOf(node->left);
        int right = heightOf(node->right);
        node->height = 1 + (left > right ? left : right);
    }

    // Right rotation: the left child becomes the root of this subtree.
    static Node* rotateRight(Node* node) {
        Node* pivot = node->left;
        node->left = pivot->right;
        pivot->right = node;
        updateHeight(node);
        updateHeight(pivot);
        return pivot;
    }

    // Left rotation: the right child becomes the root of this subtree.
    static Node* rotateLeft(Node* node) {
        Node* pivot = node->right;
        node->right = pivot->left;
        pivot->left = node;
        updateHeight(node);
        updateHeight(pivot);
        return pivot;
    }

    // Restores the AVL property after an insert or a remove.
    // balance = height(left) - height(right).
    // balance > 1  : left heavy  -> single right rotation (left-left) or left-right double rotation.
    // balance < -1 : right heavy -> single left rotation (right-right) or right-left double rotation.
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

    // Recursive insert. Duplicate keys are ignored (inserted stays false).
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

    // Detaches the smallest node of a subtree and returns the rebalanced remainder.
    static Node* detachMin(Node* node, Node*& smallest) {
        if (node->left == nullptr) {
            smallest = node;
            return node->right;
        }
        node->left = detachMin(node->left, smallest);
        return rebalance(node);
    }

    // Recursive remove. A node with two children is replaced by its in-order successor
    // (the smallest node of the right subtree). This also covers removing the root.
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

    // In-order traversal visits the keys in sorted order.
    template <typename Function>
    static void inOrder(Node* node, Function& visit) {
        if (node == nullptr) return;
        inOrder(node->left, visit);
        visit(node->key, node->value);
        inOrder(node->right, visit);
    }

    // Visits only keys in [low, high], in order. Whole subtrees outside the range are skipped,
    // so the cost is O(log n + k) where k is the number of results.
    template <typename Function>
    static void rangeSearch(Node* node, const K& low, const K& high, Function& visit) {
        if (node == nullptr) return;
        if (low < node->key) rangeSearch(node->left, low, high, visit);
        if (!(node->key < low) && !(high < node->key)) visit(node->key, node->value);
        if (node->key < high) rangeSearch(node->right, low, high, visit);
    }

    // Post-order delete of the whole tree.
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
    // The destructor frees every node.
    ~AVLTree() { clear(); }

    // Inserts a key. Returns false if the key already exists. O(log n).
    bool insert(const K& key, const V& value) {
        bool inserted = false;
        root = insertAt(root, key, value, inserted);
        if (inserted) count++;
        return inserted;
    }

    // Removes a key. Returns false if it is not present. O(log n).
    bool remove(const K& key) {
        bool removed = false;
        root = removeAt(root, key, removed);
        if (removed) count--;
        return removed;
    }

    // Iterative search. Returns a pointer to the stored value or nullptr. O(log n).
    V* find(const K& key) {
        Node* node = root;
        while (node != nullptr) {
            if (key < node->key) node = node->left;
            else if (node->key < key) node = node->right;
            else return &node->value;
        }
        return nullptr;
    }

    // Calls visit(key, value) for every entry in sorted key order.
    template <typename Function>
    void forEach(Function visit) {
        inOrder(root, visit);
    }

    // Calls visit(key, value) for every entry whose key is between low and high (inclusive).
    template <typename Function>
    void forRange(const K& low, const K& high, Function visit) {
        rangeSearch(root, low, high, visit);
    }

    // Deletes every node and resets the tree to empty.
    void clear() {
        destroy(root);
        root = nullptr;
        count = 0;
    }

    int size() const { return count; }
    // Height of the tree (used by the Statistics screen to show it stays balanced).
    int height() const { return heightOf(root); }
};
