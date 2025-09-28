#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

const int INF = INT_MAX;

struct Edge {
    int u, v, w, id;
    Edge(int u_, int v_, int w_, int id_) : u(u_), v(v_), w(w_), id(id_) {}
};

std::vector<std::vector<std::tuple<int, int, int>>> graph;
std::vector<Edge> edges;
std::vector<int> dist;

int dijkstra(int start, int end, int excludedEdge, int maxPossible) {
    std::fill(dist.begin(), dist.end(), INF);
    dist[start] = 0;
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;
    pq.push(std::make_pair(0, start));

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (u == end) {
            return d;
        }
        if (d > dist[u]) {
            continue;
        }
        if (d > maxPossible) {
            break;
        }
        for (const auto& edge : graph[u]) {
            int v = std::get<0>(edge);
            int w = std::get<1>(edge);
            int id = std::get<2>(edge);
            if (id == excludedEdge) {
                continue;
            }
            int newDist = d + w;
            if (newDist > maxPossible) { 
                continue;
            }
            if (newDist < dist[v]) {
                dist[v] = newDist;
                pq.push(std::make_pair(newDist, v));
            }
        }
    }
    return INF;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    int n, m;
    std::cin >> n >> m;
    graph.resize(n + 1);
    dist.resize(n + 1, INF);
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        std::cin >> u >> v >> w;
        edges.emplace_back(u, v, w, i);
        graph[u].emplace_back(v, w, i);
        graph[v].emplace_back(u, w, i);
    }

    std::sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
        return a.w < b.w;
    });

    int res = INF;
    for (const auto& e : edges) {
        if (e.w >= res) {
            break;
        }
        int currentMax = res - e.w - 1;
        int shortest = dijkstra(e.u, e.v, e.id, currentMax);
        if (shortest != INF) {
            res = std::min(res, e.w + shortest);
        }
    }
    std::cout << res;

    return 0;
}