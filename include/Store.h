// Store.h
// The Store class connects all six data structures into one system.
//   AVL tree     : products by ID, products by (price, ID), customers
//   Hash table   : product lookup by SKU
//   Linked list  : customer carts and processed order history
//   Queue        : pending orders
//   Graph        : "frequently bought together" (edge weight = times bought together)
//   Max-heap     : used inside recommend() to pick the Top 5

#pragma once
#include <string>
#include "Models.h"
#include "ds/AVLTree.h"
#include "ds/Graph.h"
#include "ds/HashTable.h"
#include "ds/Queue.h"

enum class CartResult { Added, NoSuchProduct, CartFull, TooMany };

// Result of reading a data file: whether it could be opened, and how many lines
// were accepted or skipped because they were damaged or invalid.
struct ImportResult {
    bool opened;
    int loaded;
    int skipped;
};

class Store {
    AVLTree<int, Product*> productsById;
    AVLTree<PriceKey, Product*> productsByPrice;
    HashTable<Product*> productsBySku;
    AVLTree<int, Customer*> customers;
    Queue<Order> pendingOrders;
    SinglyLinkedList<Order> processedOrders;
    Graph boughtTogether;
    int nextOrderId = 1;
    std::string dataFolder;

    Customer* getOrCreateCustomer(int customerId);
    void recordProcessed(const Order& order);
    void purgeProductFromOrders(int productId);

    std::string pathOf(const char* fileName) const { return dataFolder + fileName; }
    bool saveProducts(const std::string& path);
    bool saveCarts(const std::string& path);
    bool saveOrders(const std::string& path, bool pending);
    ImportResult loadCarts(const std::string& path);

public:
    Store() = default;
    Store(const Store&) = delete;
    Store& operator=(const Store&) = delete;
    ~Store();

    // Products
    bool addProduct(const Product& product);
    bool removeProduct(int id);
    bool updatePrice(int id, int price);
    const Product* findById(int id);
    const Product* findBySku(const std::string& sku);
    int productCount() const { return productsById.size(); }

    // Calls visit(product) for every product with low <= price <= high, in price order.
    template <typename Function>
    void forEachInPriceRange(int low, int high, Function visit) {
        productsByPrice.forRange(PriceKey{low, 0}, PriceKey{high, 2147483647},
                                 [&visit](const PriceKey&, Product*& p) { visit(*p); });
    }

    // Calls visit(product) for every product with low <= id <= high, in ID order.
    template <typename Function>
    void forEachInIdRange(int low, int high, Function visit) {
        productsById.forRange(low, high, [&visit](int, Product*& p) { visit(*p); });
    }

    // Carts and orders
    CartResult addToCart(int customerId, int productId, int quantity);
    bool removeFromCart(int customerId, int productId);

    template <typename Function>
    void forEachCartItem(int customerId, Function visit) {
        Customer** found = customers.find(customerId);
        if (found != nullptr) (*found)->cart.forEach(visit);
    }

    int checkout(int customerId);
    bool processNextOrder(Order& processed);
    int pendingCount() const { return pendingOrders.size(); }
    int processedCount() const { return processedOrders.size(); }

    template <typename Function>
    void forEachPending(Function visit) const {
        pendingOrders.forEach(visit);
    }

    template <typename Function>
    void forEachProcessed(Function visit) const {
        processedOrders.forEach(visit);
    }

    // Fills results[] with up to limit products most often bought with productId.
    int recommend(int productId, Recommendation results[], int limit);

    // Persistence and datasets
    void setDataFolder(const std::string& folder) { dataFolder = folder; }
    const std::string& getDataFolder() const { return dataFolder; }
    void clear();
    bool save();
    int load();
    ImportResult importProducts(const std::string& path);
    ImportResult importOrders(const std::string& path, bool pending);
    void generateDataset(int productTotal, int orderTotal, int pendingTotal);
    void printStatistics();
};
