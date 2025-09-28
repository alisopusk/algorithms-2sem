#include <iostream>
#include <vector>
#include <queue>

struct Edge {
    int u, v;
    long long w;
};

void bellmanFord(int n, int st, std::vector<Edge>& edges, std::vector<long long>& dist, std::vector<bool>& cycle) {
    dist[st] = 0;
    for (int i = 0; i < n - 1; ++i) {
        for (Edge& e : edges) {
            if (dist[e.u] != LLONG_MAX && dist[e.v] > dist[e.u] + e.w) {
                dist[e.v] = dist[e.u] + e.w;
            }
        }
    }

    for (int i = 0; i < n - 1; ++i) {
        for (Edge& e : edges) {
            if (dist[e.u] != LLONG_MAX && dist[e.v] > dist[e.u] + e.w) {
                dist[e.v] = LLONG_MIN;
            }
        }
    }

    std::vector<std::vector<int>> adj(n);
    for (Edge& e : edges) {
        adj[e.u].push_back(e.v);
    }

    for (int u = 0; u < n; ++u) {
        if (dist[u] == LLONG_MIN) {
            std::queue<int> queue;
            queue.push(u);

            while (!queue.empty()) {
                int v = queue.front();
                queue.pop();
                for (int i : adj[v]) {
                    if (dist[i] != LLONG_MIN) {
                        dist[i] = LLONG_MIN;
                        queue.push(i);
                    }
                }
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        if (dist[i] == LLONG_MIN) {
            cycle[i] = true;
        }
    }
}

int main() {
    int n, m, st;
    std::cin >> n >> m >> st;
    st--;

    std::vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) {
        int a, b;
        long long w;
        std:: cin >> a >> b >> w;
        edges[i] = {a - 1, b - 1, w};
    }
    
    std::vector<long long> dist(n, LLONG_MAX);
    std::vector<bool> cycle(n, false);
    bellmanFord(n, st, edges, dist, cycle);

    for (int i = 0; i < n; ++i) {
        if (dist[i] == LLONG_MAX) {
            std::cout << "*" << '\n';
        }
        else if (cycle[i]) {
            std::cout << "-" << '\n';
        }
        else{
            std::cout << dist[i] << '\n';
        } 
    }
    
    return 0;
}