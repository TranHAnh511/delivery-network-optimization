#include "delivery_flow.h"
#include <iostream>
#include <limits>
#include <vector>

#ifdef _WIN32
#include <io.h>
#else
#include <unistd.h>
#endif

using namespace std;

int main() {
    ios::sync_with_stdio(false);

    int n, m;
    if (!(cin >> n >> m) || n < 1 || m < 0) {
        cerr << "Du lieu n, m khong hop le.\n";
        return 1;
    }

    vector<FlowEdgeInput> edges;
    edges.reserve(m);

    for (int i = 0; i < m; ++i) {
        int u, v;
        long long cap;
        if (!(cin >> u >> v >> cap)) {
            cerr << "Du lieu canh khong hop le.\n";
            return 1;
        }
        if (u < 1 || u > n || v < 1 || v > n || cap < 0) {
            cerr << "Canh khong hop le: dinh phai thuoc [1,n], suc chua >= 0.\n";
            return 1;
        }
        edges.push_back({u, v, cap});
    }

    int source, sink;
    cout << "Dinh nguon (source): ";
    if (!(cin >> source) || source < 1 || source > n) {
        cerr << "Dinh nguon khong hop le.\n";
        return 1;
    }

    cout << "Dinh dich (sink): ";
    if (!(cin >> sink) || sink < 1 || sink > n) {
        cerr << "Dinh dich khong hop le.\n";
        return 1;
    }

    long long result = maxFlow(n, edges, source, sink);
    cout << "Luong cuc dai tu " << source << " den " << sink << ": " << result << '\n';

    #ifdef _WIN32
    const bool interactiveInput = _isatty(_fileno(stdin)) != 0;
    #else
    const bool interactiveInput = isatty(fileno(stdin)) != 0;
    #endif
    if (interactiveInput) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
    }

    return 0;
}
