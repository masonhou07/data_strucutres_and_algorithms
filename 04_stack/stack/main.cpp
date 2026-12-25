#include <iostream>
#include "stack.hpp"

using namespace std;

int main() {
    Stack<int> s;

    cout << "Size: " << s.size() << endl;
    cout << "Empty: " << s.empty() << endl;

    return 0;
}