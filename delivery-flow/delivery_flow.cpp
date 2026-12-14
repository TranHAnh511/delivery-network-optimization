#include "delivery_flow.h"

#include <algorithm>
#include <limits>
#include <queue>

namespace {

struct Arc {
    int to;
    long long cap;  // sức chứa còn lại
};

class Dinic {
public:
    explicit Dinic(int n) : n(n), adj(n + 1), level(n + 1), it(n + 1) {}

    // Thêm cạnh u -> v (sức chứa cap) và cạnh ngược v -> u (sức chứa 0)
    void addEdge(int u, int v, long long cap) {
        adj[u].push_back((int)arcs.size());
        arcs.push_back({v, cap});
        adj[v].push_back((int)arcs.size());
        arcs.push_back({u, 0});
    }

    long long maxFlow(int s, int t) {
        long long flow = 0;
        const long long INF = std::numeric_limits<long long>::max();
        while (bfs(s, t)) {
            std::fill(it.begin(), it.end(), 0);
            while (long long pushed = dfs(s, t, INF)) flow += pushed;
        }
        return flow;
    }

private:
    int n;
    std::vector<Arc> arcs;
    std::vector<std::vector<int>> adj;
    std::vector<int> level, it;

    // Xây đồ thị phân tầng bằng BFS trên các cạnh còn sức chứa
    bool bfs(int s, int t) {
        std::fill(level.begin(), level.end(), -1);
        std::queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int id : adj[u]) {
                if (arcs[id].cap > 0 && level[arcs[id].to] < 0) {
                    level[arcs[id].to] = level[u] + 1;
                    q.push(arcs[id].to);
                }
            }
        }
        return level[t] >= 0;
    }

    // Đẩy luồng chặn (blocking flow) bằng DFS, chỉ đi theo tầng tăng dần
    long long dfs(int u, int t, long long pushed) {
        if (u == t) return pushed;
        for (int& i = it[u]; i < (int)adj[u].size(); ++i) {
            int id = adj[u][i];
            int v = arcs[id].to;
            if (arcs[id].cap > 0 && level[v] == level[u] + 1) {
                long long d = dfs(v, t, std::min(pushed, arcs[id].cap));
                if (d > 0) {
                    arcs[id].cap -= d;
                    arcs[id ^ 1].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }
};

}  // namespace

FlowResult solveMaxFlow(int n, const std::vector<FlowEdge>& edges, int source, int sink) {
    FlowResult res{true, "", 0};

    if (n < 1) {
        res.ok = false;
        res.error = "So dia diem n phai >= 1.";
        return res;
    }
    if (source < 1 || source > n || sink < 1 || sink > n) {
        res.ok = false;
        res.error = "Source/sink phai nam trong khoang 1..n.";
        return res;
    }
    if (source == sink) {
        res.ok = false;
        res.error = "Source va sink phai khac nhau.";
        return res;
    }

    Dinic dinic(n);
    for (const FlowEdge& e : edges) {
        if (e.u < 1 || e.u > n || e.v < 1 || e.v > n) {
            res.ok = false;
            res.error = "Co tuyen duong chua dia diem ngoai khoang 1..n.";
            return res;
        }
        if (e.capacity < 0) {
            res.ok = false;
            res.error = "Suc chua phai la so khong am.";
            return res;
        }
        dinic.addEdge(e.u, e.v, e.capacity);
    }

    res.maxFlow = dinic.maxFlow(source, sink);
    return res;
}
