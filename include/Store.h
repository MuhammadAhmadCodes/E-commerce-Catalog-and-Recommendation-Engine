#pragma once
#include <string>
#include "Models.h"
#include "ds/AVLTree.h"
#include "ds/Graph.h"
#include "ds/HashTable.h"
#include "ds/Queue.h"

enum class CartResult { Added, NoSuchProduct, CartFull, TooMany };

class Store {
    AVLTree<int, Product*> productsById;
    AVLTree<PriceKey, Product*> productsByPrice;
    HashTable<Product*> productsBySku;
    AVLTree<int, Customer*> customers;
    Queue<Order> pendingOrders;
    SinglyLinkedList<Order> processedOrders;
    Graph boughtTogether;
    int nextOrderId = 1;

    Customer* getOrCreateCustomer(int customerId);
    void recordProcessed(const Order& order);
    void purgeProductFromOrders(int productId);

    bool saveProducts(const std::string& path);
    bool saveCarts(const std::string& path);
    bool saveOrders(const std::string& path, bool pending);
    int loadProducts(const std::string& path);
    int loadCarts(const std::string& path);
    int loadOrders(const std::string& path, bool pending);

public:
    Store() = default;
    Store(const Store&) = delete;
    Store& operator=(const Store&) = delete;
    ~Store();

    bool addProduct(const Product& product);
    bool removeProduct(int id);
    bool updatePrice(int id, int price);
    const Product* findById(int id);
    const Product* findBySku(const std::string& sku);
    int productCount() const { return productsById.size(); }

    template <typename Function>
    void forEachInPriceRange(int low, int high, Function visit) {
        productsByPrice.forRange(PriceKey{low, 0}, PriceKey{high, 2147483647},
                                 [&visit](const PriceKey&, Product*& p) { visit(*p); });
    }

    template <typename Function>
    void forEachInIdRange(int low, int high, Function visit) {
        productsById.forRange(low, high, [&visit](int, Product*& p) { visit(*p); });
    }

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

    int recommend(int productId, Recommendation results[], int limit);

    void clear();
    bool save();
    int load();

    void generateDataset(int productTotal, int orderTotal, int pendingTotal);
    void printStatistics();
};
