// Models.h
// Plain data types shared by the whole system: product, cart item, customer, order.

#pragma once
#include <string>
#include "ds/LinkedList.h"

// Limits used by input validation, file loading and the fixed-size order record.
const int MAX_ORDER_LINES = 30;
const int MAX_QUANTITY = 100;
const int MAX_PRODUCT_ID = 999999999;
const int MAX_CUSTOMER_ID = 999999999;
const int MAX_PRICE = 10000000;

// One catalog entry. The same Product object is referenced by the ID tree,
// the price tree and the SKU hash table, so each product exists only once in memory.
struct Product {
    int id;
    std::string sku;
    std::string name;
    std::string category;
    int price;
};

// Key of the price tree. The ID breaks ties so two products with the same price
// can both be stored, and the tree stays ordered by (price, id).
struct PriceKey {
    int price;
    int id;

    bool operator<(const PriceKey& other) const {
        if (price != other.price) return price < other.price;
        return id < other.id;
    }
};

// One line of a cart or an order.
struct CartItem {
    int productId;
    int quantity;
};

// A customer owns a cart stored as a singly linked list.
struct Customer {
    int id;
    SinglyLinkedList<CartItem> cart;

    explicit Customer(int customerId) : id(customerId) {}
};

// An order created at checkout. It waits in the queue until it is processed.
struct Order {
    int id = 0;
    int customerId = 0;
    int lineCount = 0;
    CartItem lines[MAX_ORDER_LINES] = {};
};

// One recommendation candidate. The max-heap orders them by how often the product
// was bought together with the query product; ties go to the smaller product ID.
struct Recommendation {
    int productId;
    int timesTogether;

    bool operator<(const Recommendation& other) const {
        if (timesTogether != other.timesTogether) return timesTogether < other.timesTogether;
        return productId > other.productId;
    }
};
