#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <cmath>

struct Edge {
    double weight;
    int u, v;
    Edge(double w, int u, int v) : weight(w), u(u), v(v) {}
};

int find(int v, std::vector<int>& parent) {
    if (v != parent[v]) {
        parent[v] = find(parent[v], parent);
    }
    return parent[v];
}

void unite(int u, int v, std::vector<int>& parent, std::vector<int>& rank) {
    int leaderU = find(u, parent);
    int leaderV = find(v, parent);
    if (rank[leaderU] > rank[leaderV]) {
         parent[leaderV] = leaderU;
    }   
    else {
        parent[leaderU] = leaderV;
        if (rank[leaderU] == rank[leaderV]) {
            rank[leaderV]++;
        }
    }
}

std::vector<Edge> kraskalMST(int n, std::vector<Edge>& edges) {
    sort(edges.begin(), edges.end(), [](const Edge& a, const Edge& b) {
            return a.weight < b.weight;
    });

    std::vector<int> parent(n + 1);
    std::vector<int> rank(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        parent[i] = i;
    }
    
    std::vector<Edge> res;
    for (Edge& e : edges) {
        if (find(e.u, parent) != find(e.v, parent)) {
            res.push_back(e);
            unite(e.u, e.v, parent, rank);
        }
    }
    return res;
}

int main() {
    int n;
    std::cin >> n;
    std::vector<std::pair<int, int>> cities;
    for (int i = 0; i < n; ++i) {
        int x, y;
        std :: cin >> x >> y;
        cities.push_back({x, y});
    }

    std::vector<Edge> edges;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            double coordX = cities[i].first - cities[j].first;
            double coordY = cities[i].second - cities[j].second;
            double dist = sqrt(coordX * coordX + coordY * coordY);
            edges.push_back({dist, i + 1, j + 1});
        }
    }
    
    std::vector<Edge> mst = kraskalMST(n, edges);
    double res = 0.0;
    for (Edge &e : mst) {
        res += e.weight;
    }
    
    std::cout << std::fixed << std::setprecision(6) << res << '\n';
    std::cout << mst.size() << '\n';
    for (Edge &e : mst) {
        std::cout << e.u << " " << e.v << '\n';
    }
    
    return 0;
}