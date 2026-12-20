#include "HashMap.h"
#include <algorithm>
#include <functional>
#include <stdexcept>

HashMap::HashMap(std::size_t initialCapacity)
    : buckets(std::max<std::size_t>(initialCapacity, 8), nullptr),
      capacity(std::max<std::size_t>(initialCapacity, 8)), entryCount(0) {}

HashMap::~HashMap() {
    for (Node* head : buckets) {
        while (head) {
            Node* next = head->next;
            delete head;
            head = next;
        }
    }
}

std::size_t HashMap::hashFunction(int id) const {
    return std::hash<int>{}(id) % capacity;
}

HashMap::Node* HashMap::findNode(int id) const {
    Node* current = buckets[hashFunction(id)];
    while (current) {
        if (current->orderId == id) return current;
        current = current->next;
    }
    return nullptr;
}

bool HashMap::insert(int id, OrderSide side, int index) {
    if (index < 0 || findNode(id)) return false;
    if ((entryCount + 1.0) / capacity > 0.75) rehash(capacity * 2);
    const std::size_t bucket = hashFunction(id);
    buckets[bucket] = new Node(id, side, index, buckets[bucket]);
    ++entryCount;
    return true;
}

bool HashMap::find(int id, int& index, OrderSide& side) const {
    Node* node = findNode(id);
    if (!node) return false;
    index = node->heapIndex;
    side = node->side;
    return true;
}

bool HashMap::update(int id, int index) {
    Node* node = findNode(id);
    if (!node || index < 0) return false;
    node->heapIndex = index;
    return true;
}

bool HashMap::remove(int id) {
    const std::size_t bucket = hashFunction(id);
    Node* current = buckets[bucket];
    Node* previous = nullptr;
    while (current) {
        if (current->orderId == id) {
            if (previous) previous->next = current->next;
            else buckets[bucket] = current->next;
            delete current;
            --entryCount;
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}

bool HashMap::contains(int id) const {
    return findNode(id) != nullptr;
}

void HashMap::rehash(std::size_t newCapacity) {
    std::vector<Node*> newBuckets(newCapacity, nullptr);
    for (Node* head : buckets) {
        while (head) {
            Node* next = head->next;
            const std::size_t index = std::hash<int>{}(head->orderId) % newCapacity;
            head->next = newBuckets[index];
            newBuckets[index] = head;
            head = next;
        }
    }
    buckets.swap(newBuckets);
    capacity = newCapacity;
}
