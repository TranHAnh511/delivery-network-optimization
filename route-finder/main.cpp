#include "route_finder.h"

#include <iostream>
#include <limits>
#include <tuple>
#include <vector>

#ifdef _WIN32
#include <io.h>
#else
#include <unistd.h>
#endif

using namespace std;

static void printPath(const vector<int>& path) {
    // Dung chung ham in danh sach dinh cho duong di va thu tu DFS.
    if (path.empty()) {
        cout << "Khong co duong di.\n";
        return;
    }
    for (size_t i = 0; i < path.size(); ++i) {
        if (i) cout << " -> ";
        cout << path[i];
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);

    int n, m;
    // Doc kich thuoc do thi truoc khi doc cac canh.
    if (!(cin >> n >> m) || n < 1 || m < 0) {
        cerr << "Du lieu n, m khong hop le.\n";
        return 1;
    }

    vector<tuple<int, int, long long>> edges;
    edges.reserve(m);
    // Kiem tra tung canh ngay khi nhap de khong dua du lieu sai vao thuat toan.
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        if (!(cin >> u >> v >> w)) {
            cerr << "Du lieu canh khong hop le.\n";
            return 1;
        }
        if (u < 1 || u > n || v < 1 || v > n || w < 0) {
            cerr << "Canh khong hop le: dinh phai thuoc [1,n], trong so >= 0.\n";
            return 1;
        }
        edges.emplace_back(u, v, w);
    }

    Graph graph;
    try {
        // Chuyen danh sach canh thanh danh sach ke vo huong dung chung cho cac thuat toan.
        graph = buildGraph(n, edges);
    } catch (const exception& e) {
        cerr << "Loi tao do thi: " << e.what() << '\n';
        return 1;
    }

    cout << "Thuat toan (1=BFS, 2=DFS, 3=Dijkstra): ";
    int choice;
    if (!(cin >> choice) || choice < 1 || choice > 3) {
        cerr << "Lua chon khong hop le.\n";
        return 1;
    }

    int start, target;
    cout << "Dinh bat dau: ";
    if (!(cin >> start) || start < 1 || start > n) {
        cerr << "Dinh bat dau khong hop le.\n";
        return 1;
    }

    if (choice == 2) {
        // DFS in thu tu tham tu start, sau do kiem tra rieng kha nang toi target.
        vector<int> order = dfsTraversal(graph, start);
        cout << "Thu tu DFS: ";
        printPath(order);
        cout << "Dinh can kiem tra: ";
        if (!(cin >> target) || target < 1 || target > n) {
            cerr << "Dinh can kiem tra khong hop le.\n";
            return 1;
        }
        cout << (dfsReachable(graph, start, target)
                     ? "Co duong di giua hai dinh.\n"
                     : "Khong co duong di giua hai dinh.\n");
    } else {
        cout << "Dinh dich: ";
        if (!(cin >> target) || target < 1 || target > n) {
            cerr << "Dinh dich khong hop le.\n";
            return 1;
        }
        // BFS toi uu so canh; Dijkstra toi uu tong trong so.
        PathResult result = (choice == 1)
            ? bfsShortestPath(graph, start, target)
            : dijkstraShortestPath(graph, start, target);

        if (result.overflow) {
            cout << "Tong trong so vuot qua mien bieu dien long long.\n";
            return 2;
        } else if (!result.reachable) {
            cout << "Khong ton tai duong di tu " << start << " den " << target << ".\n";
        } else {
            cout << "Duong di: ";
            printPath(result.path);
            if (choice == 1)
                cout << "So canh: " << result.distance << '\n';
            else
                cout << "Tong trong so: " << result.distance << '\n';
        }
    }

    // Chi dung cho stdin tu terminal; test runner chuyen huong stdin nen khong bi dung cho.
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
