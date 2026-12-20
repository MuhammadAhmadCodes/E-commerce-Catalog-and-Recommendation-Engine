// generate_dataset.cpp
// Standalone dataset generator. It creates products.txt, carts.txt, pending_orders.txt and
// orders.txt with random data produced by the program itself (no hand-typed records).
//
// Build (from the project root):
//   g++ -std=c++17 data/generate_dataset.cpp src/Console.cpp src/StoreCatalog.cpp src/StoreFiles.cpp src/StoreGenerator.cpp src/StoreOrders.cpp -o generate_dataset
// Run:
//   ./generate_dataset                       1000 products, 2000 orders, 25 pending, files in the current folder
//   ./generate_dataset 5000 20000 100 data   5000 products, 20000 orders, 100 pending, files in the folder "data"

#include <iostream>
#include "../include/Console.h"
#include "../include/Store.h"

// Reads argv[index] as a whole number in [minimum, maximum], or returns the default.
static bool readArgument(int argc, char** argv, int index, int minimum, int maximum, int& value) {
    if (index >= argc) return true;
    if (console::parseInt(argv[index], value) && value >= minimum && value <= maximum) return true;
    std::cout << "Argument " << index << " must be a whole number from " << minimum << " to "
              << maximum << ".\n";
    return false;
}

int main(int argc, char** argv) {
    int products = 1000;
    int orders = 2000;
    int pending = 25;
    if (!readArgument(argc, argv, 1, 10, 100000, products)) return 1;
    if (!readArgument(argc, argv, 2, 0, 100000, orders)) return 1;
    if (!readArgument(argc, argv, 3, 0, 5000, pending)) return 1;

    Store store;
    if (argc > 4) {
        std::string folder = argv[4];
        char last = folder.empty() ? '/' : folder[folder.size() - 1];
        if (last != '/' && last != '\\') folder += '/';
        store.setDataFolder(folder);
    }

    store.generateDataset(products, orders, pending);
    if (!store.save()) {
        std::cout << "Could not write the data files. Does the folder exist?\n";
        return 1;
    }
    std::cout << "Generated " << store.productCount() << " products, " << store.processedCount()
              << " processed orders and " << store.pendingCount() << " pending orders.\n";
    return 0;
}
