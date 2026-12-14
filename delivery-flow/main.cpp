
#include <iostream>
#include "delivery_flow.h"
using namespace std;

int main() {
    int n = 6, source = 1, sink = 6;

    vector<tuple<int, int, long long>> edges = {
        {1, 2, 10},
        {1, 3, 10},
        {2, 3, 2},
        {2, 4, 4},
        {2, 5, 8},
        {3, 5, 9},
        {4, 6, 10},
        {5, 6, 10}
    };

    cout << "Luong cuc dai: "
         << calculateMaxFlow(n, edges, source, sink);

    return 0;
}
