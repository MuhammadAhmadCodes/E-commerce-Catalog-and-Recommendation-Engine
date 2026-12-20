#include "../include/Store.h"
#include <iostream>

Store::~Store() {
    clear();
}

void Store::clear() {
    productsById.forEach([](int, Product*& product) { delete product; });
    productsById.clear();
    productsByPrice.clear();
    productsBySku.clear();
    customers.forEach([](int, Customer*& customer) { delete customer; });
    customers.clear();
    pendingOrders.clear();
    processedOrders.clear();
    boughtTogether.clear();
    nextOrderId = 1;
}

bool Store::addProduct(const Product& product) {
    if (productsById.find(product.id) != nullptr) return false;
    if (productsBySku.find(product.sku) != nullptr) return false;
    Product* stored = new Product(product);
    productsById.insert(stored->id, stored);
    productsByPrice.insert(PriceKey{stored->price, stored->id}, stored);
    productsBySku.insert(stored->sku, stored);
    return true;
}

bool Store::removeProduct(int id) {
    Product** found = productsById.find(id);
    if (found == nullptr) return false;
    Product* product = *found;

    productsByPrice.remove(PriceKey{product->price, product->id});
    productsBySku.remove(product->sku);
    productsById.remove(id);
    boughtTogether.removeVertex(id);
    customers.forEach([id](int, Customer*& customer) {
        customer->cart.removeIf([id](const CartItem& item) { return item.productId == id; });
    });
    purgeProductFromOrders(id);

    delete product;
    return true;
}

bool Store::updatePrice(int id, int price) {
    Product** found = productsById.find(id);
    if (found == nullptr) return false;
    Product* product = *found;
    productsByPrice.remove(PriceKey{product->price, product->id});
    product->price = price;
    productsByPrice.insert(PriceKey{product->price, product->id}, product);
    return true;
}

const Product* Store::findById(int id) {
    Product** found = productsById.find(id);
    return found == nullptr ? nullptr : *found;
}

const Product* Store::findBySku(const std::string& sku) {
    Product** found = productsBySku.find(sku);
    return found == nullptr ? nullptr : *found;
}

void Store::printStatistics() {
    int percent = productsBySku.size() * 100 / productsBySku.bucketCount();
    int activeCarts = 0;
    customers.forEach([&activeCarts](int, Customer*& customer) {
        if (!customer->cart.empty()) activeCarts++;
    });
    std::cout << "\n  Products                : " << productsById.size()
              << "\n  AVL height (by ID)      : " << productsById.height()
              << "\n  AVL height (by price)   : " << productsByPrice.height()
              << "\n  Hash buckets            : " << productsBySku.bucketCount()
              << "\n  Hash load factor        : " << percent << "%"
              << "\n  Longest hash chain      : " << productsBySku.longestChain()
              << "\n  Customers with carts    : " << activeCarts
              << "\n  Pending orders (queue)  : " << pendingOrders.size()
              << "\n  Processed orders        : " << processedOrders.size()
              << "\n  Graph vertices          : " << boughtTogether.vertexCount()
              << "\n  Graph edges             : " << boughtTogether.edgeCount() << "\n";
}
