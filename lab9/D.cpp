#include <iostream>
#include <vector>

struct Edge {
    int u;
    int v;
    int w;
};

void dfs(long long u, const std::vector<std::vector<long long>>& graph, std::vector<bool>& visited) {
    visited[u] = true;
    for (long long v : graph[u]) {
        if (!visited[v]) {
            dfs(v, graph, visited);
        }
    }
}

bool bellmanFord(long long n, std::vector<Edge>& edges, long long st, std::vector<long long>& dist, std::vector<bool>& canFromSt, std::vector<bool>& canToEnd) {
    dist[st] = 0;
    for (int i = 0; i < n - 1; ++i) {
        for (Edge& e : edges) {
            if (dist[e.u] != INT_MIN && dist[e.v] < dist[e.u] + e.w) {
                dist[e.v] = dist[e.u] + e.w;
            }
        }
    }

    for (Edge& e : edges) {
        if (dist[e.u] != INT_MIN && dist[e.v] < dist[e.u] + e.w) {
            if (canFromSt[e.u] && canToEnd[e.v]) {
                return true;
            }
        }
    }
    
    return false;
}

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<Edge> edges(m);
    std::vector<std::vector<long long>> adj(n);
    std::vector<std::vector<long long>> adjRev(n);
    for (int i = 0; i < m; ++i) {
        int a, b, w;
        std::cin >> a >> b >> w;
        edges[i] = {a - 1, b - 1, w};
        adj[a - 1].push_back(b - 1);
        adjRev[b - 1].push_back(a - 1);
    }
    
    std::vector<bool> canFromSt(n, false);
    std::vector<bool> canToEnd(n, false);
    dfs(0, adj, canFromSt);
    dfs(n - 1, adjRev, canToEnd);
    std::vector<long long> dist(n, INT_MIN);

    bool cycle = bellmanFord(n, edges, 0, dist, canFromSt, canToEnd);
    if (cycle) {
        std::cout << ":)";
    }
    else if (dist[n - 1] == INT_MIN) {
        std::cout << ":(";
    }
    else {
        std::cout << dist[n - 1];
    }

    return 0;
}