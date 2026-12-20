// Graph.h
// Undirected weighted graph stored as adjacency lists. The vertices are product IDs and the
// weight of an edge is the number of orders in which the two products were bought together.
// The vertex index is an AVL tree, and each adjacency list is a singly linked list.

#pragma once
#include "AVLTree.h"
#include "LinkedList.h"

// One edge as seen from a vertex: the neighbour and the weight.
struct Edge {
    int to;
    int weight;
};

// Every undirected edge is stored twice, once in each endpoint's list.
class Graph {
    AVLTree<int, SinglyLinkedList<Edge>*> adjacency;
    int edges = 0;

    // Returns the adjacency list of a vertex, creating the vertex if it is new.
    SinglyLinkedList<Edge>* listOf(int vertex) {
        SinglyLinkedList<Edge>** found = adjacency.find(vertex);
        if (found != nullptr) return *found;
        SinglyLinkedList<Edge>* list = new SinglyLinkedList<Edge>();
        adjacency.insert(vertex, list);
        return list;
    }

    // Adds 1 to the weight of the edge from -> to, creating it with weight 1 if needed.
    // Returns true if the edge is new.
    bool strengthen(int from, int to) {
        SinglyLinkedList<Edge>* list = listOf(from);
        Edge* edge = list->findIf([to](const Edge& e) { return e.to == to; });
        if (edge != nullptr) {
            edge->weight++;
            return false;
        }
        list->pushBack(Edge{to, 1});
        return true;
    }

public:
    Graph() = default;
    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;
    ~Graph() { clear(); }

    // Records that products a and b were bought together once. Updates both directions.
    void addPurchasePair(int a, int b) {
        if (a == b) return;
        bool isNew = strengthen(a, b);
        strengthen(b, a);
        if (isNew) edges++;
    }

    // Deletes a product from the graph: first from every neighbour's list, then its own list.
    void removeVertex(int vertex) {
        SinglyLinkedList<Edge>** found = adjacency.find(vertex);
        if (found == nullptr) return;
        SinglyLinkedList<Edge>* list = *found;
        list->forEach([this, vertex](const Edge& edge) {
            SinglyLinkedList<Edge>** other = adjacency.find(edge.to);
            if (other != nullptr) {
                (*other)->removeIf([vertex](const Edge& e) { return e.to == vertex; });
            }
            edges--;
        });
        adjacency.remove(vertex);
        delete list;
    }

    // Calls visit(edge) for every neighbour of a vertex.
    template <typename Function>
    void forEachNeighbor(int vertex, Function visit) {
        SinglyLinkedList<Edge>** found = adjacency.find(vertex);
        if (found != nullptr) (*found)->forEach(visit);
    }

    // Frees every adjacency list and empties the graph.
    void clear() {
        adjacency.forEach([](int, SinglyLinkedList<Edge>*& list) { delete list; });
        adjacency.clear();
        edges = 0;
    }

    int vertexCount() const { return adjacency.size(); }
    int edgeCount() const { return edges; }
};
