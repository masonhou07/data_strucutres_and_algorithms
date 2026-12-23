#include <iostream>
#include "vector.hpp"

using namespace std;

int main() {
    Vector<int> v;

    cout << "Size: " << v.size() << endl;
    cout << "Capacity: " << v.capacity() << endl;
    cout << "Empty: " << v.empty() << endl;

    return 0;
}