#pragma once
#include <string>
#include "ds/LinkedList.h"

const int MAX_ORDER_LINES = 20;
const int MAX_QUANTITY = 100;
const int MAX_PRODUCT_ID = 999999999;
const int MAX_CUSTOMER_ID = 999999999;
const int MAX_PRICE = 10000000;

struct Product {
    int id;
    std::string sku;
    std::string name;
    std::string category;
    int price;
};

struct PriceKey {
    int price;
    int id;

    bool operator<(const PriceKey& other) const {
        if (price != other.price) return price < other.price;
        return id < other.id;
    }
};

struct CartItem {
    int productId;
    int quantity;
};

struct Customer {
    int id;
    SinglyLinkedList<CartItem> cart;

    explicit Customer(int customerId) : id(customerId) {}
};

struct Order {
    int id = 0;
    int customerId = 0;
    int lineCount = 0;
    CartItem lines[MAX_ORDER_LINES] = {};
};

struct Recommendation {
    int productId;
    int timesTogether;

    bool operator<(const Recommendation& other) const {
        if (timesTogether != other.timesTogether) return timesTogether < other.timesTogether;
        return productId > other.productId;
    }
};
