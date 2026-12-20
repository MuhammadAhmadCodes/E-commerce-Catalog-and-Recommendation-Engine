// StoreCatalog.cpp
// Product catalog operations. One Product object is shared by the ID tree, the price tree and
// the SKU hash table, so adding or removing a product must update all three.

#include "../include/Store.h"
#include <iostream>

// The destructor frees every product, customer and order.
Store::~Store() {
    clear();
}

// Deletes all data. The Product and Customer objects are owned by the trees that point to them.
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

// Rejects duplicate IDs and duplicate SKUs, then inserts into the ID tree, price tree and hash table.
bool Store::addProduct(const Product& product) {
    if (productsById.find(product.id) != nullptr) return false;
    if (productsBySku.find(product.sku) != nullptr) return false;
    Product* stored = new Product(product);
    productsById.insert(stored->id, stored);
    productsByPrice.insert(PriceKey{stored->price, stored->id}, stored);
    productsBySku.insert(stored->sku, stored);
    return true;
}

// Removes a product everywhere: both trees, the hash table, the graph, every cart and every order.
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

// The price tree is keyed by price, so the old key is removed and a new key is inserted.
bool Store::updatePrice(int id, int price) {
    Product** found = productsById.find(id);
    if (found == nullptr) return false;
    Product* product = *found;
    productsByPrice.remove(PriceKey{product->price, product->id});
    product->price = price;
    productsByPrice.insert(PriceKey{product->price, product->id}, product);
    return true;
}

// O(log n) search in the ID tree.
const Product* Store::findById(int id) {
    Product** found = productsById.find(id);
    return found == nullptr ? nullptr : *found;
}

// O(1) average lookup in the hash table.
const Product* Store::findBySku(const std::string& sku) {
    Product** found = productsBySku.find(sku);
    return found == nullptr ? nullptr : *found;
}

// Prints sizes and balance information for every structure.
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
