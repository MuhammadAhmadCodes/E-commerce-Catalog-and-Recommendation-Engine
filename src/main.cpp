// main.cpp
// Console user interface for the E-commerce Catalog and Recommendation Engine.
// Every screen only reads input, calls the Store class and prints the result.
// Usage: ./shop            uses the data files in the current folder
//        ./shop data       uses the data files in the folder named "data"

#include <iostream>
#include "../include/Console.h"
#include "../include/Store.h"

using console::padLeft;
using console::padRight;

static const int PAGE_SIZE = 20;
static const int ORDER_PAGE_SIZE = 4;
static const int TOP_COUNT = 5;
static const int DEFAULT_PRODUCTS = 1000;
static const int DEFAULT_ORDERS = 2000;
static const int DEFAULT_PENDING = 25;

// Saves all data to the files. Called after every change so nothing is lost.
static void saveNow(Store& store) {
    if (!store.save()) std::cout << "  WARNING: could not save data files (check the folder).\n";
}

static void printProductHeader() {
    std::cout << "\n  " << padRight("ID", 11) << padRight("SKU", 16) << padRight("Name", 30)
              << padRight("Category", 14) << padLeft("Price", 10) << "\n  "
              << std::string(81, '-') << "\n";
}

static void printProduct(const Product& p) {
    std::cout << "  " << padRight(std::to_string(p.id), 11) << padRight(p.sku, 16)
              << padRight(p.name, 30) << padRight(p.category, 14)
              << padLeft(std::to_string(p.price), 10) << "\n";
}

static void showOne(const Product* product) {
    if (product == nullptr) {
        std::cout << "  No such product.\n";
        return;
    }
    printProductHeader();
    printProduct(*product);
}

static bool askProductId(int& id) {
    return console::readInt("  Product ID: ", 1, MAX_PRODUCT_ID, id);
}

static bool askCustomerId(int& id) {
    return console::readInt("  Customer ID: ", 1, MAX_CUSTOMER_ID, id);
}

// Shows long lists one page at a time. allow() returns false once the user stops.
struct Pager {
    int pageSize = PAGE_SIZE;
    int shown = 0;
    bool stopped = false;

    bool allow() {
        if (stopped) return false;
        if (shown > 0 && shown % pageSize == 0) {
            std::string answer;
            if (!console::readLine("  Enter = next page, q = stop: ", answer) || answer == "q" ||
                answer == "Q") {
                stopped = true;
                return false;
            }
        }
        shown++;
        return true;
    }
};

// Asks for every field of a new product and rejects duplicate IDs and SKUs.
static void addProductScreen(Store& store) {
    Product product;
    if (!askProductId(product.id)) return;
    if (store.findById(product.id) != nullptr) {
        std::cout << "  A product with this ID already exists.\n";
        return;
    }
    if (!console::readText("  SKU: ", 15, product.sku)) return;
    product.sku = console::toUpper(product.sku);
    if (store.findBySku(product.sku) != nullptr) {
        std::cout << "  A product with this SKU already exists.\n";
        return;
    }
    if (!console::readText("  Name: ", 29, product.name)) return;
    if (!console::readText("  Category: ", 13, product.category)) return;
    if (!console::readInt("  Price (Rs): ", 1, MAX_PRICE, product.price)) return;

    store.addProduct(product);
    saveNow(store);
    std::cout << "  Product added.\n";
}

// Price range filter. It uses the range search on the price AVL tree.
static void priceFilterScreen(Store& store) {
    int low = 0;
    int high = 0;
    if (!console::readInt("  Minimum price: ", 0, MAX_PRICE, low)) return;
    if (!console::readInt("  Maximum price: ", 0, MAX_PRICE, high)) return;
    if (low > high) {
        std::cout << "  Minimum cannot be greater than maximum.\n";
        return;
    }
    int total = 0;
    store.forEachInPriceRange(low, high, [&total](const Product&) { total++; });
    std::cout << "  " << total << " product(s) found.\n";
    if (total == 0) return;

    Pager pager;
    printProductHeader();
    store.forEachInPriceRange(low, high, [&pager](const Product& p) {
        if (pager.allow()) printProduct(p);
    });
}

// Lists products whose IDs lie between two values, using range search on the ID tree.
static void listByIdScreen(Store& store) {
    int low = 0;
    int high = 0;
    if (!console::readInt("  From ID: ", 1, MAX_PRODUCT_ID, low)) return;
    if (!console::readInt("  To ID: ", low, MAX_PRODUCT_ID, high)) return;

    Pager pager;
    printProductHeader();
    store.forEachInIdRange(low, high, [&pager](const Product& p) {
        if (pager.allow()) printProduct(p);
    });
    if (pager.shown == 0) std::cout << "  No products in this range.\n";
}

static void productMenu(Store& store) {
    while (!console::inputClosed()) {
        std::cout << "\n--- Products ---\n"
                     "  1. Add product\n"
                     "  2. Remove product\n"
                     "  3. Update price\n"
                     "  4. Find by ID (AVL tree)\n"
                     "  5. Find by SKU (hash table)\n"
                     "  6. Filter by price range (AVL range search)\n"
                     "  7. List by ID range\n"
                     "  0. Back\n";
        std::string choice;
        if (!console::readLine("Choice: ", choice) || choice == "0") return;

        int id = 0;
        if (choice == "1") {
            addProductScreen(store);
        } else if (choice == "2") {
            if (!askProductId(id)) continue;
            showOne(store.findById(id));
            if (store.findById(id) != nullptr && console::confirm("  Remove this product?")) {
                store.removeProduct(id);
                saveNow(store);
                std::cout << "  Removed from catalog, carts, orders and graph.\n";
            }
        } else if (choice == "3") {
            if (!askProductId(id)) continue;
            if (store.findById(id) == nullptr) {
                std::cout << "  No such product.\n";
                continue;
            }
            int price = 0;
            if (!console::readInt("  New price (Rs): ", 1, MAX_PRICE, price)) continue;
            store.updatePrice(id, price);
            saveNow(store);
            std::cout << "  Price updated.\n";
        } else if (choice == "4") {
            if (askProductId(id)) showOne(store.findById(id));
        } else if (choice == "5") {
            std::string sku;
            if (console::readText("  SKU: ", 15, sku)) {
                showOne(store.findBySku(console::toUpper(sku)));
            }
        } else if (choice == "6") {
            priceFilterScreen(store);
        } else if (choice == "7") {
            listByIdScreen(store);
        } else {
            std::cout << "  Invalid choice.\n";
        }
    }
}

// Table of product lines used by both the cart view and the order view.
static void printLineHeader() {
    std::cout << "  " << padRight("ID", 10) << padRight("SKU", 15) << padRight("Name", 28)
              << padRight("Category", 13) << padLeft("Qty", 5) << padLeft("Price", 9)
              << padLeft("Subtotal", 11) << "\n  " << std::string(91, '-') << "\n";
}

// Prints one product line and returns its subtotal (price x quantity).
static long long printLine(const Product& p, int quantity) {
    long long subtotal = static_cast<long long>(p.price) * quantity;
    std::cout << "  " << padRight(std::to_string(p.id), 10) << padRight(p.sku, 15)
              << padRight(p.name, 28) << padRight(p.category, 13)
              << padLeft(std::to_string(quantity), 5) << padLeft(std::to_string(p.price), 9)
              << padLeft(std::to_string(subtotal), 11) << "\n";
    return subtotal;
}

static void viewCart(Store& store, int customerId) {
    long long total = 0;
    int lines = 0;
    store.forEachCartItem(customerId, [&](const CartItem& item) {
        const Product* p = store.findById(item.productId);
        if (p == nullptr) return;
        if (lines == 0) printLineHeader();
        total += printLine(*p, item.quantity);
        lines++;
    });
    if (lines == 0) std::cout << "  Cart is empty.\n";
    else std::cout << "  " << std::string(91, '-') << "\n  Total: Rs " << total << "\n";
}

static void cartMenu(Store& store) {
    int customerId = 0;
    if (!askCustomerId(customerId)) return;

    while (!console::inputClosed()) {
        std::cout << "\n--- Cart of customer " << customerId << " ---\n"
                  << "  1. Add item\n"
                     "  2. View cart\n"
                     "  3. Remove item\n"
                     "  4. Checkout (send to order queue)\n"
                     "  0. Back\n";
        std::string choice;
        if (!console::readLine("Choice: ", choice) || choice == "0") return;

        int productId = 0;
        if (choice == "1") {
            if (!askProductId(productId)) continue;
            if (store.findById(productId) == nullptr) {
                std::cout << "  No such product.\n";
                continue;
            }
            int quantity = 0;
            if (!console::readInt("  Quantity: ", 1, MAX_QUANTITY, quantity)) continue;
            CartResult result = store.addToCart(customerId, productId, quantity);
            if (result == CartResult::Added) {
                saveNow(store);
                std::cout << "  Added.\n";
            } else if (result == CartResult::CartFull) {
                std::cout << "  Cart is full (" << MAX_ORDER_LINES << " different products).\n";
            } else {
                std::cout << "  Limit is " << MAX_QUANTITY << " units of one product.\n";
            }
        } else if (choice == "2") {
            viewCart(store, customerId);
        } else if (choice == "3") {
            if (!askProductId(productId)) continue;
            if (store.removeFromCart(customerId, productId)) {
                saveNow(store);
                std::cout << "  Removed.\n";
            } else {
                std::cout << "  That product is not in the cart.\n";
            }
        } else if (choice == "4") {
            int orderId = store.checkout(customerId);
            if (orderId == 0) {
                std::cout << "  Cart is empty.\n";
            } else {
                saveNow(store);
                std::cout << "  Order #" << orderId << " added to the queue.\n";
            }
        } else {
            std::cout << "  Invalid choice.\n";
        }
    }
}

static void printOrder(Store& store, const Order& order) {
    std::cout << "\n  Order #" << order.id << "   Customer " << order.customerId << "\n";
    printLineHeader();
    long long total = 0;
    for (int i = 0; i < order.lineCount; i++) {
        const Product* p = store.findById(order.lines[i].productId);
        if (p != nullptr) total += printLine(*p, order.lines[i].quantity);
    }
    std::cout << "  " << std::string(91, '-') << "\n  Order total: Rs " << total << "\n";
}

static void orderMenu(Store& store) {
    while (!console::inputClosed()) {
        std::cout << "\n--- Orders (" << store.pendingCount() << " pending, "
                  << store.processedCount() << " processed) ---\n"
                  << "  1. Process next order\n"
                     "  2. Process all orders\n"
                     "  3. View pending queue\n"
                     "  4. View processed orders of a customer\n"
                     "  0. Back\n";
        std::string choice;
        if (!console::readLine("Choice: ", choice) || choice == "0") return;

        Order order;
        if (choice == "1") {
            if (store.processNextOrder(order)) {
                saveNow(store);
                std::cout << "  Processed:\n";
                printOrder(store, order);
            } else {
                std::cout << "  Queue is empty.\n";
            }
        } else if (choice == "2") {
            int processed = 0;
            while (store.processNextOrder(order)) processed++;
            saveNow(store);
            std::cout << "  " << processed << " order(s) processed.\n";
        } else if (choice == "3") {
            if (store.pendingCount() == 0) std::cout << "  Queue is empty.\n";
            Pager pager;
            pager.pageSize = ORDER_PAGE_SIZE;
            store.forEachPending([&](const Order& o) {
                if (pager.allow()) printOrder(store, o);
            });
        } else if (choice == "4") {
            int customerId = 0;
            if (!askCustomerId(customerId)) continue;
            Pager pager;
            pager.pageSize = ORDER_PAGE_SIZE;
            store.forEachProcessed([&](const Order& o) {
                if (o.customerId == customerId && pager.allow()) printOrder(store, o);
            });
            if (pager.shown == 0) std::cout << "  No processed orders for this customer.\n";
        } else {
            std::cout << "  Invalid choice.\n";
        }
    }
}

// Top 5 recommendations: the Store pushes every neighbour of the product into a
// max-heap and pops the five with the highest "bought together" count.
static void recommendationScreen(Store& store) {
    int id = 0;
    if (!askProductId(id)) return;
    const Product* product = store.findById(id);
    if (product == nullptr) {
        std::cout << "  No product with ID " << id << " exists. Use Products > Find, or try 1001.\n";
        return;
    }
    Recommendation results[TOP_COUNT];
    int found = store.recommend(id, results, TOP_COUNT);
    if (found == 0) {
        std::cout << "  No recommendations yet for \"" << product->name << "\".\n"
                  << "  They are built from PROCESSED orders that contain this product together\n"
                  << "  with another product. Orders waiting in the queue do not count until you\n"
                  << "  process them (Orders menu, option 1 or 2).\n"
                  << "  Tip: products 1001 to 2000 from the generated dataset all have recommendations.\n";
        return;
    }
    std::cout << "\n  Frequently bought together with: " << product->name << " (ID "
              << product->id << ", SKU " << product->sku << ", " << product->category << ")\n\n  "
              << padRight("#", 4) << padRight("ID", 10) << padRight("SKU", 15)
              << padRight("Name", 28) << padRight("Category", 13) << padLeft("Price", 9)
              << padLeft("Bought together", 17) << "\n  " << std::string(96, '-') << "\n";
    for (int i = 0; i < found; i++) {
        const Product* other = store.findById(results[i].productId);
        std::cout << "  " << padRight(std::to_string(i + 1), 4)
                  << padRight(std::to_string(other->id), 10) << padRight(other->sku, 15)
                  << padRight(other->name, 28) << padRight(other->category, 13)
                  << padLeft(std::to_string(other->price), 9)
                  << padLeft(std::to_string(results[i].timesTogether) + " time(s)", 17) << "\n";
    }
}

// Replaces all data with a freshly generated dataset and saves it.
static void generateAndSave(Store& store, int products, int orders, int pending) {
    std::cout << "  Generating, please wait...\n";
    store.generateDataset(products, orders, pending);
    saveNow(store);
    std::cout << "  Generated " << store.productCount() << " products, " << store.processedCount()
              << " processed orders and " << store.pendingCount() << " pending orders.\n";
}

static void generateScreen(Store& store) {
    int products = 0;
    int orders = 0;
    int pending = 0;
    std::cout << "  (Press Enter at any question to cancel.)\n";
    if (!console::readInt("  Number of products (10 to 100000): ", 10, 100000, products)) return;
    if (!console::readInt("  Number of processed orders (0 to 100000): ", 0, 100000, orders)) return;
    if (!console::readInt("  Number of pending orders (0 to 5000): ", 0, 5000, pending)) return;
    if (store.productCount() > 0 && !console::confirm("  This REPLACES all current data. Continue?")) {
        return;
    }
    generateAndSave(store, products, orders, pending);
}

static void printResult(const char* what, const ImportResult& result, const std::string& path) {
    if (!result.opened) {
        std::cout << "  Cannot open the file \"" << path << "\".\n";
        return;
    }
    std::cout << "  " << what << ": " << result.loaded << " loaded, " << result.skipped
              << " skipped (damaged, duplicate or unknown product).\n";
}

static void formatHelp() {
    std::cout << "\n  Accepted file formats (one record per line, '|' or ',' as separator):\n"
                 "    products : id|sku|name|category|price\n"
                 "    orders   : orderId|customerId|productId:quantity|productId:quantity|...\n"
                 "               (\"productId\" alone means quantity 1)\n"
                 "  Import the products file first, because orders refer to products.\n"
                 "  Lines that are damaged, duplicated or refer to unknown products are skipped.\n";
}

// Lets the evaluator use a different dataset: generate any size, or import files.
static void datasetMenu(Store& store) {
    while (!console::inputClosed()) {
        std::cout << "\n--- Dataset ---\n"
                     "  1. Generate a test dataset (choose the size)\n"
                     "  2. Import products from a file\n"
                     "  3. Import orders from a file (processed orders, builds the graph)\n"
                     "  4. Import orders from a file (pending queue)\n"
                     "  5. Show accepted file formats\n"
                     "  0. Back\n";
        std::string choice;
        if (!console::readLine("Choice: ", choice) || choice == "0") return;

        std::string path;
        if (choice == "1") {
            generateScreen(store);
        } else if (choice == "2" || choice == "3" || choice == "4") {
            if (!console::readText("  File path: ", 200, path)) continue;
            if (choice == "2") {
                printResult("Products", store.importProducts(path), path);
            } else {
                printResult("Orders", store.importOrders(path, choice == "4"), path);
            }
            saveNow(store);
        } else if (choice == "5") {
            formatHelp();
        } else {
            std::cout << "  Invalid choice.\n";
        }
    }
}

int main(int argc, char** argv) {
    Store store;

    // An optional argument names the folder that holds the data files.
    if (argc > 1) {
        std::string folder = argv[1];
        char last = folder.empty() ? '/' : folder[folder.size() - 1];
        if (last != '/' && last != '\\') folder += '/';
        store.setDataFolder(folder);
    }

    int skipped = store.load();

    std::cout << "=== E-commerce Catalog and Recommendation Engine ===\n";
    std::cout << "Data folder: "
              << (store.getDataFolder().empty() ? "(current folder)" : store.getDataFolder())
              << "\n";
    std::cout << "Loaded " << store.productCount() << " products and " << store.processedCount()
              << " processed orders.\n";
    if (skipped > 0) std::cout << "Skipped " << skipped << " damaged line(s) in data files.\n";
    if (store.productCount() == 0 && console::confirm("No data found. Generate test dataset?")) {
        generateAndSave(store, DEFAULT_PRODUCTS, DEFAULT_ORDERS, DEFAULT_PENDING);
    }

    while (!console::inputClosed()) {
        std::cout << "\n===== Main Menu =====\n"
                     "  1. Products\n"
                     "  2. Customer cart\n"
                     "  3. Orders\n"
                     "  4. Top 5 recommendations\n"
                     "  5. Statistics\n"
                     "  6. Dataset (generate or import)\n"
                     "  0. Save and exit\n";
        std::string choice;
        if (!console::readLine("Choice: ", choice) || choice == "0") break;

        if (choice == "1") productMenu(store);
        else if (choice == "2") cartMenu(store);
        else if (choice == "3") orderMenu(store);
        else if (choice == "4") recommendationScreen(store);
        else if (choice == "5") store.printStatistics();
        else if (choice == "6") datasetMenu(store);
        else std::cout << "  Invalid choice.\n";
    }

    saveNow(store);
    std::cout << "Data saved. Goodbye.\n";
    return 0;
}
