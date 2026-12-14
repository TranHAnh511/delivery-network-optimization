#include <iostream>
#include <vector>
#include "delivery_flow.h"
using namespace std;

int main() {
    int n, m;
    if (!(cin >> n >> m)) { cout << "Du lieu dau vao khong hop le.\n"; return 1; }
    vector<FlowEdge> edges(m);
    for (auto& e : edges) cin >> e.u >> e.v >> e.capacity;
    int s, t;
    cin >> s >> t;
    if (!cin) { cout << "Du lieu dau vao khong hop le.\n"; return 1; }

    FlowResult r = solveMaxFlow(n, edges, s, t);
    if (!r.ok) { cout << "Loi: " << r.error << "\n"; return 1; }
    if (r.maxFlow == 0) cout << "Khong the van chuyen hang den dich (luong cuc dai = 0).\n";
    else cout << "Luong cuc dai tu " << s << " den " << t << ": " << r.maxFlow << "\n";
    return 0;
}
