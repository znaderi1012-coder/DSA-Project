#include "HashTable.hpp"

HashTable::HashTable() {
    // TODO
}

HashTable::~HashTable() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        auto* current = buckets_[i].head();

        while (current != nullptr) {
            delete current->value;
            current = current->next;
        }

        buckets_[i].clear();
    }
}

void HashTable::insert(Node* node) {
    if (node == nullptr) {
        return;
    }

    if (find(node->number) != nullptr) {
        return;
    }

    int index = hash(node->number);

    buckets_[index].pushBack(node);}

Node* HashTable::find(int number) const {
    int index = hash(number);

    auto* current = buckets_[index].head();

    while (current != nullptr) {
        if (current->value->number == number) {
            return current->value;
        }

        current = current->next;
    }
    return nullptr;
}

int HashTable::hash(int number) const {
    int index = number % TABLE_SIZE;

    if (index < 0) {
        index += TABLE_SIZE;
    }

    return index;
}