
#include "delivery_flow.h"
#include <queue>
#include <algorithm>
#include <climits>

class Dinic {
private:
    struct Edge {
        int to, rev;
        long long cap;
    };

    int n;
    vector<vector<Edge>> adj;
    vector<int> level, work;

    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);

        queue<int> q;
        q.push(s);
        level[s] = 0;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (const Edge& e : adj[u]) {
                if (e.cap > 0 && level[e.to] == -1) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }

        return level[t] != -1;
    }

    long long dfs(int u, int t, long long flow) {
        if (u == t) return flow;

        for (int &i = work[u]; i < (int)adj[u].size(); i++) {
            Edge &e = adj[u][i];

            if (e.cap > 0 && level[e.to] == level[u] + 1) {
                long long pushed = dfs(
                    e.to, t, min(flow, e.cap)
                );

                if (pushed > 0) {
                    e.cap -= pushed;
                    adj[e.to][e.rev].cap += pushed;
                    return pushed;
                }
            }
        }

        return 0;
    }

public:
    Dinic(int n) {
        this->n = n;
        adj.resize(n + 1);
        level.resize(n + 1);
        work.resize(n + 1);
    }

    void addEdge(int u, int v, long long cap) {
        int revU = adj[u].size();
        int revV = adj[v].size();

        adj[u].push_back({v, revV, cap});
        adj[v].push_back({u, revU, 0});
    }

    long long maxFlow(int s, int t) {
        if (s == t) return 0;

        long long result = 0;

        while (bfs(s, t)) {
            fill(work.begin(), work.end(), 0);

            while (true) {
                long long pushed = dfs(s, t, LLONG_MAX);

                if (pushed == 0) break;

                result += pushed;
            }
        }

        return result;
    }
};

long long calculateMaxFlow(
    int n,
    const vector<tuple<int, int, long long>>& edges,
    int source,
    int sink
) {
    if (n <= 0 || source < 1 || source > n ||
        sink < 1 || sink > n || source == sink) {
        return 0;
    }

    Dinic dinic(n);

    for (const auto& edge : edges) {
        int u, v;
        long long capacity;

        tie(u, v, capacity) = edge;

        if (u >= 1 && u <= n &&
            v >= 1 && v <= n && capacity >= 0) {
            dinic.addEdge(u, v, capacity);
        }
    }

    return dinic.maxFlow(source, sink);
}
