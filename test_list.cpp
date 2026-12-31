#include <iostream>
#include "src/DynamicList.hpp"

int main() {
    DynamicList<int> list;

    list.pushBack(10);
    list.pushBack(20);
    list.pushBack(30);

    std::cout << list.size() << "\n";

    auto* current = list.head();

    while (current != nullptr) {
        std::cout << current->value << " ";
        current = current->next;
    }

    std::cout << "\n";

    list.clear();

    std::cout << list.isEmpty() << "\n";

    return 0;
}