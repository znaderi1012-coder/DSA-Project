#include <iostream>
#include <cassert>
#include "src/HashTable.hpp"

int main() {
    HashTable table;

    table.insert(new Node(10));
    table.insert(new Node(20));
    table.insert(new Node(30));

    assert(table.find(10) != nullptr);
    assert(table.find(20) != nullptr);
    assert(table.find(30) != nullptr);

    assert(table.find(100) == nullptr);

    // Test collision
    table.insert(new Node(1019));

    assert(table.find(10)->number == 10);
    assert(table.find(1019)->number == 1019);

    // Test negative number
    table.insert(new Node(-5));
    assert(table.find(-5)->number == -5);

    std::cout << "All HashTable tests passed!\n";

    return 0;
}