#include <iostream>
#include "queue.hpp"

using namespace std;

int main() {
    Queue<int> q;

    cout << "Size: " << q.size() << endl;
    cout << "Empty: " << q.empty() << endl;

    return 0;
}