#include "route_finder.h"

#include <algorithm>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>

namespace {
bool validVertex(const Graph& graph, int vertex) {
    return vertex >= 1 && vertex < static_cast<int>(graph.size());
}

std::vector<int> restorePath(const std::vector<int>& parent, int start, int target) {
    std::vector<int> path;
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
        graph[u].push_back({v, weight});
        graph[v].push_back({u, weight});
    }
    return graph;
}

std::vector<int> dfsTraversal(const Graph& graph, int start) {
    if (!validVertex(graph, start)) return {};
    std::vector<bool> visited(graph.size(), false);
    std::vector<int> order;
    std::function<void(int)> dfs = [&](int u) {
        visited[u] = true;
        order.push_back(u);
        for (const Edge& edge : graph[u]) {
            if (!visited[edge.to]) dfs(edge.to);
        }
    };
    dfs(start);
    return order;
}

bool dfsReachable(const Graph& graph, int start, int target) {
    if (!validVertex(graph, start) || !validVertex(graph, target)) return false;
    std::vector<bool> visited(graph.size(), false);
    std::vector<int> stack{start};
    visited[start] = true;
    while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        if (u == target) return true;
        for (const Edge& edge : graph[u]) {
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

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (u == target) break;
        for (const Edge& edge : graph[u]) {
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
        result.distance = distance[target]; // So canh cua duong di.
        result.path = restorePath(parent, start, target);
    }
    return result;
}

PathResult dijkstraShortestPath(const Graph& graph, int start, int target) {
    PathResult result;
    if (!validVertex(graph, start) || !validVertex(graph, target)) return result;

    const long long INF = std::numeric_limits<long long>::max() / 4;
    std::vector<long long> distance(graph.size(), INF);
    std::vector<int> parent(graph.size(), -1);
    using State = std::pair<long long, int>;
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;

    distance[start] = 0;
    pq.push({0, start});
    while (!pq.empty()) {
        auto [dist, u] = pq.top();
        pq.pop();
        if (dist != distance[u]) continue;
        if (u == target) break;

        for (const Edge& edge : graph[u]) {
            if (edge.weight < 0) return result;
            if (dist <= INF - edge.weight && dist + edge.weight < distance[edge.to]) {
                distance[edge.to] = dist + edge.weight;
                parent[edge.to] = u;
                pq.push({distance[edge.to], edge.to});
            }
        }
    }

    if (distance[target] != INF) {
        result.reachable = true;
        result.distance = distance[target];
        result.path = restorePath(parent, start, target);
    }
    return result;
}
