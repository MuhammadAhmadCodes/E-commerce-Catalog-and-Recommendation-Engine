// StoreFiles.cpp
// File persistence: saving the store to text files and loading it back,
// plus importing products and orders from any file the user points to.
//
// Formats (one record per line, fields separated by '|' or ','):
//   products.txt        id|sku|name|category|price
//   carts.txt           customerId|productId|quantity
//   pending_orders.txt  orderId|customerId|productId:quantity|productId:quantity|...
//   orders.txt          same as pending_orders.txt (processed orders)
// The graph is not saved. It is rebuilt from orders.txt, so the two never disagree.

#include "../include/Store.h"
#include <fstream>
#include "../include/Console.h"

static const char* PRODUCTS_FILE = "products.txt";
static const char* CARTS_FILE = "carts.txt";
static const char* PENDING_FILE = "pending_orders.txt";
static const char* ORDERS_FILE = "orders.txt";

static const int MAX_FIELDS = MAX_ORDER_LINES + 2;

// Splits a line into fields. The delimiter is '|' if the line contains one,
// otherwise ','. Returns the number of fields, or maxFields + 1 if there are too many.
static int split(const std::string& line, std::string fields[], int maxFields) {
    char delimiter = line.find('|') != std::string::npos ? '|' : ',';
    int count = 0;
    std::size_t start = 0;
    while (count < maxFields) {
        std::size_t end = line.find(delimiter, start);
        if (end == std::string::npos) {
            fields[count++] = console::trim(line.substr(start));
            return count;
        }
        fields[count++] = console::trim(line.substr(start, end - start));
        start = end + 1;
    }
    return maxFields + 1;
}

// Parses text as a whole number and checks that it lies in [minimum, maximum].
static bool parseInRange(const std::string& text, int minimum, int maximum, int& out) {
    return console::parseInt(text, out) && out >= minimum && out <= maximum;
}

bool Store::saveProducts(const std::string& path) {
    std::ofstream file(path);
    if (!file) return false;
    // In-order traversal writes the products sorted by ID.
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

// Saves all four data files into the data folder. Returns false if any write failed.
bool Store::save() {
    bool products = saveProducts(pathOf(PRODUCTS_FILE));
    bool carts = saveCarts(pathOf(CARTS_FILE));
    bool pending = saveOrders(pathOf(PENDING_FILE), true);
    bool processed = saveOrders(pathOf(ORDERS_FILE), false);
    return products && carts && pending && processed;
}

// Reads products from a file. Damaged lines, duplicate IDs and duplicate SKUs are
// skipped and counted. SKUs are stored in upper case so lookups are not case sensitive.
ImportResult Store::importProducts(const std::string& path) {
    std::ifstream file(path);
    ImportResult result{file.is_open(), 0, 0};
    if (!result.opened) return result;

    std::string line;
    while (std::getline(file, line)) {
        line = console::trim(line);
        if (line.empty()) continue;
        std::string fields[5];
        Product product;
        if (split(line, fields, 5) != 5 ||
            !parseInRange(fields[0], 1, MAX_PRODUCT_ID, product.id) || fields[1].empty() ||
            !parseInRange(fields[4], 1, MAX_PRICE, product.price)) {
            result.skipped++;
            continue;
        }
        product.sku = console::toUpper(fields[1]);
        product.name = fields[2];
        product.category = fields[3];
        if (addProduct(product)) result.loaded++;
        else result.skipped++;
    }
    return result;
}

ImportResult Store::loadCarts(const std::string& path) {
    std::ifstream file(path);
    ImportResult result{file.is_open(), 0, 0};
    if (!result.opened) return result;

    std::string line;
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
            result.skipped++;
        } else {
            result.loaded++;
        }
    }
    return result;
}

// Reads orders from a file. If pending is true they join the order queue, otherwise
// they become processed orders and strengthen the "bought together" graph.
// A line is skipped if it is damaged, has too many lines, or names an unknown product.
// A product listed twice in one order is merged into one line.
// A line item may be written as "productId:quantity" or just "productId" (quantity 1).
ImportResult Store::importOrders(const std::string& path, bool pending) {
    std::ifstream file(path);
    ImportResult result{file.is_open(), 0, 0};
    if (!result.opened) return result;

    std::string line;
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
            CartItem item{0, 1};
            std::size_t colon = fields[i].find(':');
            std::string idText = colon == std::string::npos ? fields[i] : fields[i].substr(0, colon);
            valid = parseInRange(console::trim(idText), 1, MAX_PRODUCT_ID, item.productId) &&
                    (colon == std::string::npos ||
                     parseInRange(console::trim(fields[i].substr(colon + 1)), 1, MAX_QUANTITY,
                                  item.quantity)) &&
                    productsById.find(item.productId) != nullptr;
            if (!valid) break;

            bool merged = false;
            for (int j = 0; j < order.lineCount; j++) {
                if (order.lines[j].productId == item.productId) {
                    int total = order.lines[j].quantity + item.quantity;
                    order.lines[j].quantity = total > MAX_QUANTITY ? MAX_QUANTITY : total;
                    merged = true;
                }
            }
            if (!merged) order.lines[order.lineCount++] = item;
        }

        if (!valid || order.lineCount == 0) {
            result.skipped++;
            continue;
        }
        if (pending) pendingOrders.enqueue(order);
        else recordProcessed(order);
        if (order.id >= nextOrderId) nextOrderId = order.id + 1;
        result.loaded++;
    }
    return result;
}

// Loads every data file from the data folder, replacing what is in memory.
// Products are loaded first because carts and orders refer to them.
// Returns the number of damaged lines that were skipped.
int Store::load() {
    clear();
    int skipped = importProducts(pathOf(PRODUCTS_FILE)).skipped;
    skipped += loadCarts(pathOf(CARTS_FILE)).skipped;
    skipped += importOrders(pathOf(PENDING_FILE), true).skipped;
    skipped += importOrders(pathOf(ORDERS_FILE), false).skipped;
    return skipped;
}
