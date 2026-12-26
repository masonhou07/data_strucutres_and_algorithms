#include <iostream>
#include "deque.hpp"

using namespace std;

int main() {
    Deque<int> q;

    cout << "Size: " << q.size() << endl;
    cout << "Empty: " << q.empty() << endl;

    return 0;
}