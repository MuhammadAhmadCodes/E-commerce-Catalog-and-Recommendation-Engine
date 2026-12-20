#include "../include/Store.h"
#include <fstream>
#include "../include/Console.h"

static const char* PRODUCTS_FILE = "products.txt";
static const char* CARTS_FILE = "carts.txt";
static const char* PENDING_FILE = "pending_orders.txt";
static const char* ORDERS_FILE = "orders.txt";

static const int MAX_FIELDS = MAX_ORDER_LINES + 2;

static int split(const std::string& line, std::string fields[], int maxFields) {
    int count = 0;
    std::size_t start = 0;
    while (count < maxFields) {
        std::size_t end = line.find('|', start);
        if (end == std::string::npos) {
            fields[count++] = line.substr(start);
            return count;
        }
        fields[count++] = line.substr(start, end - start);
        start = end + 1;
    }
    return maxFields + 1;
}

static bool parseInRange(const std::string& text, int minimum, int maximum, int& out) {
    return console::parseInt(text, out) && out >= minimum && out <= maximum;
}

bool Store::saveProducts(const std::string& path) {
    std::ofstream file(path);
    if (!file) return false;
    productsById.forEach([&file](int, Product*& p) {
        file << p->id << '|' << p->sku << '|' << p->name << '|' << p->category << '|' << p->price
             << '\n';
    });
    file.flush();
    return file.good();
}

bool Store::saveCarts(const std::string& path) {
    std::ofstream file(path);
    if (!file) return false;
    customers.forEach([&file](int customerId, Customer*& customer) {
        customer->cart.forEach([&file, customerId](const CartItem& item) {
            file << customerId << '|' << item.productId << '|' << item.quantity << '\n';
        });
    });
    file.flush();
    return file.good();
}

bool Store::saveOrders(const std::string& path, bool pending) {
    std::ofstream file(path);
    if (!file) return false;
    auto write = [&file](const Order& order) {
        file << order.id << '|' << order.customerId;
        for (int i = 0; i < order.lineCount; i++) {
            file << '|' << order.lines[i].productId << ':' << order.lines[i].quantity;
        }
        file << '\n';
    };
    if (pending) pendingOrders.forEach(write);
    else processedOrders.forEach(write);
    file.flush();
    return file.good();
}

bool Store::save() {
    bool products = saveProducts(PRODUCTS_FILE);
    bool carts = saveCarts(CARTS_FILE);
    bool pending = saveOrders(PENDING_FILE, true);
    bool processed = saveOrders(ORDERS_FILE, false);
    return products && carts && pending && processed;
}

int Store::loadProducts(const std::string& path) {
    std::ifstream file(path);
    std::string line;
    int skipped = 0;
    while (std::getline(file, line)) {
        line = console::trim(line);
        if (line.empty()) continue;
        std::string fields[5];
        Product product;
        if (split(line, fields, 5) != 5 ||
            !parseInRange(fields[0], 1, MAX_PRODUCT_ID, product.id) || fields[1].empty() ||
            !parseInRange(fields[4], 1, MAX_PRICE, product.price)) {
            skipped++;
            continue;
        }
        product.sku = fields[1];
        product.name = fields[2];
        product.category = fields[3];
        if (!addProduct(product)) skipped++;
    }
    return skipped;
}

int Store::loadCarts(const std::string& path) {
    std::ifstream file(path);
    std::string line;
    int skipped = 0;
    while (std::getline(file, line)) {
        line = console::trim(line);
        if (line.empty()) continue;
        std::string fields[3];
        int customerId = 0;
        int productId = 0;
        int quantity = 0;
        if (split(line, fields, 3) != 3 ||
            !parseInRange(fields[0], 1, MAX_CUSTOMER_ID, customerId) ||
            !parseInRange(fields[1], 1, MAX_PRODUCT_ID, productId) ||
            !parseInRange(fields[2], 1, MAX_QUANTITY, quantity) ||
            addToCart(customerId, productId, quantity) != CartResult::Added) {
            skipped++;
        }
    }
    return skipped;
}

int Store::loadOrders(const std::string& path, bool pending) {
    std::ifstream file(path);
    std::string line;
    int skipped = 0;
    while (std::getline(file, line)) {
        line = console::trim(line);
        if (line.empty()) continue;

        std::string fields[MAX_FIELDS];
        int count = split(line, fields, MAX_FIELDS);
        Order order;
        bool valid = count >= 3 && count <= MAX_FIELDS &&
                     parseInRange(fields[0], 1, 2147483646, order.id) &&
                     parseInRange(fields[1], 1, MAX_CUSTOMER_ID, order.customerId);

        for (int i = 2; valid && i < count; i++) {
            std::size_t colon = fields[i].find(':');
            CartItem item;
            valid = colon != std::string::npos &&
                    parseInRange(fields[i].substr(0, colon), 1, MAX_PRODUCT_ID, item.productId) &&
                    parseInRange(fields[i].substr(colon + 1), 1, MAX_QUANTITY, item.quantity) &&
                    productsById.find(item.productId) != nullptr;
            if (valid) order.lines[order.lineCount++] = item;
        }

        if (!valid) {
            skipped++;
            continue;
        }
        if (pending) pendingOrders.enqueue(order);
        else recordProcessed(order);
        if (order.id >= nextOrderId) nextOrderId = order.id + 1;
    }
    return skipped;
}

int Store::load() {
    clear();
    int skipped = loadProducts(PRODUCTS_FILE);
    skipped += loadCarts(CARTS_FILE);
    skipped += loadOrders(PENDING_FILE, true);
    skipped += loadOrders(ORDERS_FILE, false);
    return skipped;
}
