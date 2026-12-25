#include <iostream>
#include "list.hpp"

using namespace std;

int main() {
    DoublyLinkedList<int> list;

    cout << "Size: " << list.size() << endl;
    cout << "Empty: " << list.empty() << endl;

    return 0;
}