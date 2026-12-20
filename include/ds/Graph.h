#pragma once
#include "AVLTree.h"
#include "LinkedList.h"

struct Edge {
    int to;
    int weight;
};

class Graph {
    AVLTree<int, SinglyLinkedList<Edge>*> adjacency;
    int edges = 0;

    SinglyLinkedList<Edge>* listOf(int vertex) {
        SinglyLinkedList<Edge>** found = adjacency.find(vertex);
        if (found != nullptr) return *found;
        SinglyLinkedList<Edge>* list = new SinglyLinkedList<Edge>();
        adjacency.insert(vertex, list);
        return list;
    }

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

    void addPurchasePair(int a, int b) {
        if (a == b) return;
        bool isNew = strengthen(a, b);
        strengthen(b, a);
        if (isNew) edges++;
    }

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

    template <typename Function>
    void forEachNeighbor(int vertex, Function visit) {
        SinglyLinkedList<Edge>** found = adjacency.find(vertex);
        if (found != nullptr) (*found)->forEach(visit);
    }

    void clear() {
        adjacency.forEach([](int, SinglyLinkedList<Edge>*& list) { delete list; });
        adjacency.clear();
        edges = 0;
    }

    int vertexCount() const { return adjacency.size(); }
    int edgeCount() const { return edges; }
};
