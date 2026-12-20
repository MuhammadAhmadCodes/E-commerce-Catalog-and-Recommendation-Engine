# E-commerce Catalog and Recommendation Engine (P27)

Data Structures lab project (CS 216L), Air University, Department of Computer Science.

Muhammad Ahmad, BSCSev-III-C, Reg. No. 2501822

A console program in C++17 that manages a product catalog, customer carts and an order queue, and recommends products that are frequently bought together. Every data structure is written from scratch. No STL containers or algorithms are used.

## Build and run

```
g++ -std=c++17 -Wall -Wextra src/*.cpp -o shop
./shop data
```

`./shop data` uses the ready-made dataset in the `data` folder (1000 products, 2000 processed orders, 25 pending orders). `./shop` alone uses the data files in the current folder and offers to generate a dataset on the first run. On Windows run `shop.exe`.

## Data structures

| Structure | Used for | File |
|---|---|---|
| AVL tree | Products by ID, products by (price, ID), customers, graph vertex index | `include/ds/AVLTree.h` |
| Hash table (separate chaining) | Product lookup by SKU | `include/ds/HashTable.h` |
| Undirected weighted graph | "Frequently bought together" | `include/ds/Graph.h` |
| Max-heap | Top 5 recommendations | `include/ds/MaxHeap.h` |
| Queue | Pending orders, first come first served | `include/ds/Queue.h` |
| Singly linked list | Carts, processed order history, graph adjacency lists | `include/ds/LinkedList.h` |

## How the requirements are met

| Requirement | Implementation |
|---|---|
| Products in an AVL tree by product ID | `productsById`, an AVL tree keyed by ID |
| Lookup by SKU through a hash table | `productsBySku`, a hash table with chaining that resizes at 75% load |
| Price range filter using range search on the tree | `productsByPrice`, an AVL tree keyed by (price, ID); range search is O(log n + k) |
| Cart per customer as a linked list | Each `Customer` owns a singly linked list of cart items |
| Orders processed from a queue | Checkout enqueues an order, processing dequeues it |
| Graph from at least 1000 generated orders | 2000 generated orders; the weight of an edge is the number of orders containing both products |
| Top 5 recommendations using a heap | Neighbours are pushed into a max-heap and the 5 largest weights are popped |

## Menu

1. **Products**: add, remove, update price, find by ID, find by SKU, price range filter, list by ID range
2. **Customer cart**: add item, view cart, remove item, checkout
3. **Orders**: process next order, process all, view the pending queue, processed orders of a customer
4. **Top 5 recommendations** for a product
5. **Statistics**: tree heights, hash load factor, queue and graph sizes
6. **Dataset**: generate a dataset of any size, or import products and orders from files

## Using another dataset

Choose **6 Dataset**. Import products first (`id|sku|name|category|price`), then orders (`orderId|customerId|productId:quantity|...`). The separator can be `|` or `,`. Damaged lines are skipped and counted.

The generator is also available as a separate program:

```
g++ -std=c++17 data/generate_dataset.cpp src/Console.cpp src/StoreCatalog.cpp src/StoreFiles.cpp src/StoreGenerator.cpp src/StoreOrders.cpp -o generate_dataset
./generate_dataset 5000 20000 100 data
```

## Tests

19 automated test cases (inputs in `data/tests`, outputs saved in `data/tests/output`):

```
bash data/tests/run_tests.sh
```

## Folders

| Folder | Contents |
|---|---|
| `src` | All `.cpp` files |
| `include` | All `.h` files; `include/ds` holds the six data structures |
| `data` | Sample dataset, dataset generator, test cases |
| `docs` | `Report.pdf` and screenshots |

## Memory management

Every `new` has a matching `delete`, and all structures have destructors. Checked with valgrind (`All heap blocks were freed`) and AddressSanitizer.

## Limitations

- Prices are whole rupees.
- An order or cart holds at most 30 different products and 100 units of one product.
- Data files are rewritten on every change, so killing the program in the middle of a save could damage a file. Damaged lines are skipped on the next start.
