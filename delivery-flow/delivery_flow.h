#ifndef DELIVERY_FLOW_H
#define DELIVERY_FLOW_H

#include <vector>

struct FlowEdgeInput {
    int from;
    int to;
    long long capacity;
};

// Tinh luong cuc dai tren do thi co huong.
// Cac dinh duoc danh so tu 1 den n.
// Tra ve 0 neu source == sink hoac khong co duong di co luu luong.
long long maxFlow(int n, const std::vector<FlowEdgeInput>& edges,
                  int source, int sink);

#endif
