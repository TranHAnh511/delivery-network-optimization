#ifndef ROUTE_FINDER_H
#define ROUTE_FINDER_H

#include <tuple>
#include <vector>

struct Edge {
    int to;
    long long weight;
};

using Graph = std::vector<std::vector<Edge>>;

struct PathResult {
    bool reachable = false;
    long long distance = -1;
    std::vector<int> path;
};

// Tao do thi vo huong co n dinh (danh so tu 1 den n).
Graph buildGraph(int n, const std::vector<std::tuple<int, int, long long>>& edges);

// Duyet DFS tu start; khong su dung trong so.
std::vector<int> dfsTraversal(const Graph& graph, int start);

// Kiem tra co duong di tu start den target hay khong; khong su dung trong so.
bool dfsReachable(const Graph& graph, int start, int target);

// Tim duong di it canh nhat bang BFS; khong su dung trong so.
PathResult bfsShortestPath(const Graph& graph, int start, int target);

// Tim duong di co tong trong so nho nhat bang Dijkstra (trong so khong am).
PathResult dijkstraShortestPath(const Graph& graph, int start, int target);

#endif
