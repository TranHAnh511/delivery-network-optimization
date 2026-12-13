#include "route_finder.h"

#include <algorithm>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>

namespace {
// Do thi duoc cap phat n + 1 phan tu de su dung truc tiep nhan dinh 1..n.
bool validVertex(const Graph& graph, int vertex) {
    return vertex >= 1 && vertex < static_cast<int>(graph.size());
}

std::vector<int> restorePath(const std::vector<int>& parent, int start, int target) {
    std::vector<int> path;
    // Lan nguoc theo mang parent tu dich ve nguon, sau do dao lai thu tu.
    for (int current = target; current != -1; current = parent[current]) {
        path.push_back(current);
        if (current == start) break;
    }
    if (path.empty() || path.back() != start) return {};
    std::reverse(path.begin(), path.end());
    return path;
}
}

Graph buildGraph(int n, const std::vector<std::tuple<int, int, long long>>& edges) {
    if (n < 1) throw std::invalid_argument("So dinh phai >= 1.");
    Graph graph(n + 1);
    for (const auto& [u, v, weight] : edges) {
        if (u < 1 || u > n || v < 1 || v > n)
            throw std::invalid_argument("Canh co dinh nam ngoai [1, n].");
        if (weight < 0)
            throw std::invalid_argument("Trong so phai khong am de dung Dijkstra.");
        // Them ca hai huong vi Route Finder mo hinh hoa mang duong vo huong.
        graph[u].push_back({v, weight});
        graph[v].push_back({u, weight});
    }
    return graph;
}

std::vector<int> dfsTraversal(const Graph& graph, int start) {
    if (!validVertex(graph, start)) return {};
    std::vector<bool> visited(graph.size(), false);
    std::vector<int> order;
    struct Frame {
        int vertex;
        std::size_t nextEdge;
    };

    // Mo phong quay lui cua DFS de quy bang stack, tranh tran stack he thong.
    std::vector<Frame> stack{{start, 0}};
    visited[start] = true;
    order.push_back(start);
    while (!stack.empty()) {
        Frame& frame = stack.back();
        if (frame.nextEdge == graph[frame.vertex].size()) {
            stack.pop_back();
            continue;
        }

        const int next = graph[frame.vertex][frame.nextEdge++].to;
        if (!visited[next]) {
            visited[next] = true;
            order.push_back(next);
            stack.push_back({next, 0});
        }
    }
    return order;
}

bool dfsReachable(const Graph& graph, int start, int target) {
    if (!validVertex(graph, start) || !validVertex(graph, target)) return false;
    std::vector<bool> visited(graph.size(), false);
    std::vector<int> stack{start};
    visited[start] = true;
    // DFS lap bang stack; dung som khi gap dich.
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        if (u == target) return true;
        for (const RouteEdge& edge : graph[u]) {
            if (!visited[edge.to]) {
                visited[edge.to] = true;
                stack.push_back(edge.to);
            }
        }
    }
    return false;
}

PathResult bfsShortestPath(const Graph& graph, int start, int target) {
    PathResult result;
    if (!validVertex(graph, start) || !validVertex(graph, target)) return result;

    std::vector<int> parent(graph.size(), -1);
    std::vector<int> distance(graph.size(), -1);
    std::queue<int> q;
    q.push(start);
    distance[start] = 0;

    // Hang doi duyet theo tung lop, nen lan dau tham den moi co it canh nhat.
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (u == target) break;
        for (const RouteEdge& edge : graph[u]) {
            int v = edge.to;
            if (distance[v] == -1) {
                distance[v] = distance[u] + 1;
                parent[v] = u;
                q.push(v);
            }
        }
    }

    if (distance[target] != -1) {
        result.reachable = true;
        result.distance = distance[target]; // BFS toi uu so canh, khong dung trong so.
        result.path = restorePath(parent, start, target);
    }
    return result;
}

PathResult dijkstraShortestPath(const Graph& graph, int start, int target) {
    PathResult result;
    if (!validVertex(graph, start) || !validVertex(graph, target)) return result;

    const long long MAX_DISTANCE = std::numeric_limits<long long>::max();
    std::vector<long long> distance(graph.size(), 0);
    std::vector<bool> reached(graph.size(), false);
    std::vector<int> parent(graph.size(), -1);
    using State = std::pair<long long, int>;
    // Min-heap lay dinh co khoang cach tam thoi nho nhat ra xu ly truoc.
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;

    distance[start] = 0;
    reached[start] = true;
    pq.push({0, start});
    while (!pq.empty()) {
        auto [dist, u] = pq.top();
        pq.pop();
        // Bo qua ban ghi cu neu dinh da duoc cap nhat voi duong tot hon.
        if (dist != distance[u]) continue;
        if (u == target) break;

        for (const RouteEdge& edge : graph[u]) {
            if (edge.weight < 0) return result;
            // Bo qua tong vuot long long; van chap nhan gia tri toi da bieu dien duoc.
            if (dist > MAX_DISTANCE - edge.weight) continue;
            const long long candidate = dist + edge.weight;
            if (!reached[edge.to] || candidate < distance[edge.to]) {
                distance[edge.to] = candidate;
                reached[edge.to] = true;
                parent[edge.to] = u;
                pq.push({candidate, edge.to});
            }
        }
    }

    if (!reached[target]) {
        // Neu graph van ket noi toi dich thi moi duong toi dich deu vuot mien long long.
        result.overflow = dfsReachable(graph, start, target);
        return result;
    }

    result.reachable = true;
    result.distance = distance[target];
    result.path = restorePath(parent, start, target);
    return result;
}
