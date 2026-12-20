// StoreGenerator.cpp
// Generates a test dataset with the program itself (no hand-typed records).
// Products come in bundles of 5 related items (for example phone, case, charger, earbuds and
// screen guard). Most orders pick items from one bundle, so the graph gets realistic strong edges.

#include "../include/Store.h"
#include <cstdlib>
#include <ctime>
#include "../include/Console.h"

static const int CATEGORY_COUNT = 10;
// Number of related products in one bundle.
static const int BUNDLE_SIZE = 5;
static const int POPULAR_BUNDLES = 40;
static const int CUSTOMER_POOL = 200;
static const int FIRST_PRODUCT_ID = 1001;

// Random integer in [low, high], built from two rand() calls so large ranges work.
static int randomBetween(int low, int high) {
    unsigned long long value = static_cast<unsigned long long>(std::rand());
    value = value * (static_cast<unsigned long long>(RAND_MAX) + 1) + std::rand();
    return low + static_cast<int>(value % (high - low + 1));
}

// Random order of 2 to 4 distinct products, 60% from one of the popular bundles.
static Order randomOrder(int orderId, int productTotal) {
    Order order;
    order.id = orderId;
    order.customerId = randomBetween(1, CUSTOMER_POOL);

    int bundles = productTotal / BUNDLE_SIZE;
    int popular = bundles < POPULAR_BUNDLES ? bundles : POPULAR_BUNDLES;
    int bundle = randomBetween(1, 100) <= 60 ? randomBetween(0, popular - 1)
                                             : randomBetween(0, bundles - 1);
    int wanted = randomBetween(2, 4);

    while (order.lineCount < wanted) {
        int offset = bundle * BUNDLE_SIZE + randomBetween(0, BUNDLE_SIZE - 1);
        if (order.lineCount == wanted - 1 && randomBetween(1, 100) <= 30) {
            offset = randomBetween(0, productTotal - 1);
        }
        int productId = FIRST_PRODUCT_ID + offset;
        bool repeated = false;
        for (int i = 0; i < order.lineCount; i++) {
            if (order.lines[i].productId == productId) repeated = true;
        }
        if (!repeated) order.lines[order.lineCount++] = CartItem{productId, randomBetween(1, 3)};
    }
    return order;
}

// An order that contains a whole bundle, so every product gets at least one edge.
static Order bundleOrder(int orderId, int bundle) {
    Order order;
    order.id = orderId;
    order.customerId = randomBetween(1, CUSTOMER_POOL);
    for (int i = 0; i < BUNDLE_SIZE; i++) {
        int productId = FIRST_PRODUCT_ID + bundle * BUNDLE_SIZE + i;
        order.lines[order.lineCount++] = CartItem{productId, 1};
    }
    return order;
}

// Replaces all data with generated data: products, processed orders (which build the graph)
// and pending orders (which fill the queue).
void Store::generateDataset(int productTotal, int orderTotal, int pendingTotal) {
    static const std::string categories[CATEGORY_COUNT] = {
        "Electronics", "Mobile", "Computers", "Kitchen", "Books",
        "Clothing",    "Sports", "Beauty",    "Toys",    "Grocery"};
    static const std::string items[CATEGORY_COUNT][BUNDLE_SIZE] = {
        {"Television", "Soundbar", "Remote", "HDMI Cable", "Wall Mount"},
        {"Phone", "Phone Case", "Charger", "Earbuds", "Screen Guard"},
        {"Laptop", "Mouse", "Keyboard", "Laptop Bag", "USB Drive"},
        {"Kettle", "Toaster", "Blender", "Knife Set", "Pan"},
        {"Novel", "Notebook", "Dictionary", "Pen Set", "Bookmark"},
        {"Shirt", "Jeans", "Jacket", "Socks", "Belt"},
        {"Cricket Bat", "Ball", "Gloves", "Pads", "Kit Bag"},
        {"Face Wash", "Lotion", "Sunscreen", "Shampoo", "Comb"},
        {"Puzzle", "Toy Car", "Blocks", "Doll", "Board Game"},
        {"Rice", "Cooking Oil", "Tea", "Sugar", "Spices"}};
    static const std::string brands[8] = {"Alpha", "Nova",  "Orbit", "Prime",
                                          "Zenith", "Apex", "Metro", "Pak"};

    if (productTotal < 10) productTotal = 10;
    if (orderTotal < 0) orderTotal = 0;
    if (pendingTotal < 0) pendingTotal = 0;

    clear();
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    for (int i = 0; i < productTotal; i++) {
        int category = (i / BUNDLE_SIZE) % CATEGORY_COUNT;
        Product product;
        product.id = FIRST_PRODUCT_ID + i;
        product.category = categories[category];
        product.sku = console::toUpper(product.category.substr(0, 3)) + "-" +
                      std::to_string(product.id);
        product.name = brands[randomBetween(0, 7)] + " " + items[category][i % BUNDLE_SIZE] + " " +
                       std::to_string(i + 1);
        product.price = randomBetween(2, 500) * 100;
        addProduct(product);
    }

    int bundles = productTotal / BUNDLE_SIZE;
    for (int i = 0; i < orderTotal; i++) {
        int id = nextOrderId++;
        recordProcessed(i < bundles ? bundleOrder(id, i) : randomOrder(id, productTotal));
    }
    for (int i = 0; i < pendingTotal; i++) {
        pendingOrders.enqueue(randomOrder(nextOrderId++, productTotal));
    }
}
