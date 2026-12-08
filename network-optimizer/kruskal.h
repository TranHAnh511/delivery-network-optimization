#ifndef NETWORK_OPTIMIZER_KRUSKAL_H
#define NETWORK_OPTIMIZER_KRUSKAL_H

#include "dsu.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

struct Edge {
    std::size_t u;
    std::size_t v;
    std::uint64_t cost;
};

struct MSTResult {
    std::vector<Edge> edges;
    std::uint64_t totalCost = 0;
    bool connected = false;
    bool overflow = false;
};

// Các đỉnh truyền vào hàm dùng chỉ số 0-based; giao diện nhập/xuất có thể dùng 1-based.
inline MSTResult kruskal(std::size_t vertexCount, const std::vector<Edge>& inputEdges) {
    MSTResult result;
    if (vertexCount == 0) return result;
    if (vertexCount == 1) {
        result.connected = true;
        return result;
    }

    // Sắp xếp bản sao, không làm thay đổi danh sách cạnh gốc.
    std::vector<Edge> sortedEdges = inputEdges;
    std::stable_sort(sortedEdges.begin(), sortedEdges.end(),
                     [](const Edge& a, const Edge& b) { return a.cost < b.cost; });

    DSU dsu(vertexCount);
    for (const Edge& edge : sortedEdges) {
        if (edge.u >= vertexCount || edge.v >= vertexCount) continue;
        if (!dsu.unite(edge.u, edge.v)) continue;
        result.edges.push_back(edge);
        if (!result.overflow) {
            if (edge.cost > std::numeric_limits<std::uint64_t>::max() - result.totalCost) {
                result.overflow = true;
            } else {
                result.totalCost += edge.cost;
            }
        }
        if (result.edges.size() == vertexCount - 1) {
            result.connected = true;
            break;
        }
    }
    return result;
}

#endif
