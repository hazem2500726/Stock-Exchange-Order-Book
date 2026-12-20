#pragma once
#include "Order.h"
#include <cstddef>
#include <vector>

// Custom hash table using separate chaining. It stores an order's side and
// current index in the corresponding heap.
class HashMap {
private:
    struct Node {
        int orderId;
        int heapIndex;
        OrderSide side;
        Node* next;

        Node(int id, OrderSide s, int index, Node* n = nullptr)
            : orderId(id), heapIndex(index), side(s), next(n) {}
    };

    std::vector<Node*> buckets;
    std::size_t capacity;
    std::size_t entryCount;

    std::size_t hashFunction(int id) const;
    Node* findNode(int id) const;
    void rehash(std::size_t newCapacity);

public:
    explicit HashMap(std::size_t initialCapacity = 16);
    ~HashMap();

    HashMap(const HashMap&) = delete;
    HashMap& operator=(const HashMap&) = delete;

    bool insert(int id, OrderSide side, int index);
    bool find(int id, int& index, OrderSide& side) const;
    bool update(int id, int index);
    bool remove(int id);
    bool contains(int id) const;
    std::size_t size() const { return entryCount; }
    std::size_t bucketCount() const { return capacity; }
    bool empty() const { return entryCount == 0; }
};
