// StoreOrders.cpp
// Carts (linked lists), the order queue, the bought-together graph and recommendations (max-heap).
// Flow: add to cart -> checkout enqueues an order -> processing dequeues it and updates the graph.

#include "../include/Store.h"
#include "../include/ds/MaxHeap.h"

// Finds the customer in the AVL tree or creates one with an empty cart.
Customer* Store::getOrCreateCustomer(int customerId) {
    Customer** found = customers.find(customerId);
    if (found != nullptr) return *found;
    Customer* customer = new Customer(customerId);
    customers.insert(customerId, customer);
    return customer;
}

// Adds to the cart linked list. If the product is already there the quantity is increased.
CartResult Store::addToCart(int customerId, int productId, int quantity) {
    if (productsById.find(productId) == nullptr) return CartResult::NoSuchProduct;
    if (quantity < 1 || quantity > MAX_QUANTITY) return CartResult::TooMany;

    Customer* customer = getOrCreateCustomer(customerId);
    CartItem* item = customer->cart.findIf(
        [productId](const CartItem& c) { return c.productId == productId; });
    if (item != nullptr) {
        if (item->quantity + quantity > MAX_QUANTITY) return CartResult::TooMany;
        item->quantity += quantity;
        return CartResult::Added;
    }
    if (customer->cart.size() >= MAX_ORDER_LINES) return CartResult::CartFull;
    customer->cart.pushBack(CartItem{productId, quantity});
    return CartResult::Added;
}

// Removes one product from the customer's cart.
bool Store::removeFromCart(int customerId, int productId) {
    Customer** found = customers.find(customerId);
    if (found == nullptr) return false;
    return (*found)->cart.removeIf(
               [productId](const CartItem& c) { return c.productId == productId; }) > 0;
}

// Turns the cart into an order, empties the cart and enqueues the order. Returns the order ID or 0.
int Store::checkout(int customerId) {
    Customer** found = customers.find(customerId);
    if (found == nullptr || (*found)->cart.empty()) return 0;

    Order order;
    order.id = nextOrderId++;
    order.customerId = customerId;
    (*found)->cart.forEach([&order](const CartItem& item) { order.lines[order.lineCount++] = item; });
    (*found)->cart.clear();
    pendingOrders.enqueue(order);
    return order.id;
}

// Stores a processed order and adds 1 to the edge weight of every pair of products in it.
void Store::recordProcessed(const Order& order) {
    processedOrders.pushBack(order);
    for (int i = 0; i < order.lineCount; i++) {
        for (int j = i + 1; j < order.lineCount; j++) {
            boughtTogether.addPurchasePair(order.lines[i].productId, order.lines[j].productId);
        }
    }
}

// Dequeues the oldest pending order (first come, first served) and records it.
bool Store::processNextOrder(Order& processed) {
    if (!pendingOrders.dequeue(processed)) return false;
    recordProcessed(processed);
    return true;
}

// Removes one product's line from an order record.
static void dropLine(Order& order, int productId) {
    int kept = 0;
    for (int i = 0; i < order.lineCount; i++) {
        if (order.lines[i].productId != productId) order.lines[kept++] = order.lines[i];
    }
    order.lineCount = kept;
}

// Used when a product is deleted: removes it from queued orders and from the order history.
void Store::purgeProductFromOrders(int productId) {
    int waiting = pendingOrders.size();
    for (int i = 0; i < waiting; i++) {
        Order order;
        pendingOrders.dequeue(order);
        dropLine(order, productId);
        if (order.lineCount > 0) pendingOrders.enqueue(order);
    }
    processedOrders.removeIf([productId](Order& order) {
        dropLine(order, productId);
        return order.lineCount == 0;
    });
}

// Pushes every neighbour of the product into a max-heap keyed by edge weight,
// then pops the largest 'limit' entries. O(d log d) for d neighbours.
int Store::recommend(int productId, Recommendation results[], int limit) {
    MaxHeap<Recommendation> heap;
    boughtTogether.forEachNeighbor(productId, [&heap](const Edge& edge) {
        heap.push(Recommendation{edge.to, edge.weight});
    });

    int found = 0;
    while (found < limit && heap.pop(results[found])) found++;
    return found;
}
