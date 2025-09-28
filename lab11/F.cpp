#include <iostream>
#include <vector>
#include <queue>

struct Edge {
    int to;
    int rev;
    int capacity;
};

struct Discount {
    int a;
    int b;
    int d; 
};

void addEdge(std::vector<std::vector<Edge>>& graph, int from, int to, int cap) {
    graph[from].push_back({to, static_cast<int>(graph[to].size()), cap});
    graph[to].push_back({from, static_cast<int>(graph[from].size() - 1), 0});
}

int edmondsKarp(std::vector<std::vector<Edge>>& graph, int source, int sink) {
    int flow = 0;
    while (true) {
        std::vector<int> parent(graph.size(), -1);
        std::queue<int> q;
        q.push(source);
        parent[source] = -2;
        while (!q.empty() && parent[sink] == -1) {
            int u = q.front();
            q.pop();
            for ( Edge &e : graph[u]) {
                if (parent[e.to] == -1 && e.capacity > 0) {
                    parent[e.to] = u;
                    q.push(e.to);
                }
            }
        }

        if (parent[sink] == -1) {
            break;
        }

        int minRem = INT_MAX;
        for (int v = sink; v != source; ) {
            int u = parent[v];
            for ( Edge &e : graph[u]) {
                if (e.to == v && e.capacity > 0) {
                    minRem = std::min(minRem, e.capacity);
                    break;
                }
            }
            v = u;
        }

        int v = sink;
        while (v != source) {
            int u = parent[v];
            for (Edge &e : graph[u]) {
                if (e.to == v && e.capacity > 0) {
                    e.capacity -= minRem;
                    graph[v][e.rev].capacity += minRem;
                    break;
                }
            }
            v = u;
        }
        flow += minRem;
    }
    return flow;
}

int main() {
    int n, m, p;
    std::cin >> n >> m >> p;
    std::vector<int> v(n);
    std::vector<int> k(n);

    std::vector<std::vector<int>> deliveries(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> v[i] >> k[i];
        deliveries[i].resize(k[i]);
        for (int j = 0; j < k[i]; ++j) {
            std::cin >> deliveries[i][j];
        }
    }

    std::vector<int> c(m);
    for (int i = 0; i < m; ++i) {
        std::cin >> c[i];
    }

    std::vector<Discount> disc(p);
    for (int i = 0; i < p; ++i) {
        std::cin >> disc[i].a >> disc[i].b >> disc[i].d;
    }

    int source = 0;
    int sink = 1;
    int delivStart = 2;
    int modulStart = delivStart + n;
    int discStart = modulStart + m;
    int total = discStart + p;
    std::vector<std::vector<Edge>> graph(total + 2);

    int sumPos = 0;
    for (int i = 0; i < n; ++i) {
        int delivNode = delivStart + i;
        addEdge(graph, source, delivNode, v[i]);
        sumPos += v[i];
    }

    for (int i = 0; i < p; ++i) {
        int a = disc[i].a;
        int b = disc[i].b;
        int d = disc[i].d;
        int save = c[a - 1] + c[b - 1] - d;
        if (save > 0) {
            sumPos += save;
            int discNode = discStart + i;
            addEdge(graph, source, discNode, save);
            int aNode = modulStart + (a - 1);
            int bNode = modulStart + (b - 1);
            int INF = 1e9;
            addEdge(graph, discNode, aNode, INF);
            addEdge(graph, discNode, bNode, INF);
        }
    }

    for (int i = 0; i < m; ++i) {
        int modulNode = modulStart + i;
        addEdge(graph, modulNode, sink, c[i]);
    }

    int INF = 1e9;
    for (int i = 0; i < n; ++i) {
        int delivNode = delivStart + i;
        for (int module : deliveries[i]) {
            int modulNode = modulStart + (module - 1);
            addEdge(graph, delivNode, modulNode, INF);
        }
    }
    int maxFlow = edmondsKarp(graph, source, sink);
    int res = sumPos - maxFlow;
    std::cout << res;

    return 0;
}