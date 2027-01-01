#include <iostream>
#include <cassert>
#include "src/DynamicList.hpp"

int main() {
    DynamicList<int> list;

    // Test 1: Empty list
    assert(list.isEmpty());
    assert(list.size() == 0);
    assert(list.head() == nullptr);

    // Test 2: Insert elements
    list.pushBack(10);
    list.pushBack(20);
    list.pushBack(30);
    assert(list.size() == 3);

    // Test 3: Remove middle element
    assert(list.removeFirstIf([](int v) {
        return v == 20;
    }));
    assert(list.size() == 2);
    assert(list.head()->next->value == 30);

    // Test 4: Remove first element
    assert(list.removeFirstIf([](int v) {
        return v == 10;
    }));
    assert(list.head()->value == 30);

    // Test 5: Remove last remaining element
    assert(list.removeFirstIf([](int v) {
        return v == 30;
    }));
    assert(list.isEmpty());
    assert(list.head() == nullptr);

    // Test 6: Duplicate elements
    list.pushBack(50);
    list.pushBack(50);
    list.pushBack(60);

    assert(list.removeFirstIf([](int v) {
        return v == 50;
    }));
    assert(list.size() == 2);
    assert(list.head()->value == 50);

    // Test 7: Remove nonexistent element
    assert(!list.removeFirstIf([](int v) {
        return v == 100;
    }));

    // Test 8: Remove tail and insert again
    assert(list.removeFirstIf([](int v) {
        return v == 60;
    }));
    list.pushBack(70);
    assert(list.head()->next->value == 70);
    assert(list.head()->next->next == nullptr);

    // Test 9: Clear list
    list.clear();
    assert(list.isEmpty());
    assert(list.head() == nullptr);

    // Test 10: Remove from empty list
    assert(!list.removeFirstIf([](int v) {
        return v == 10;
    }));

    std::cout << "All tests passed!\n";

    return 0;
}