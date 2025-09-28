#include <iostream>
#include <vector>
#include <queue>

struct Edge {
    int to;
    int rev;
    int capacity;
};

void addEdge(std::vector<std::vector<Edge>>& graph, int from, int to, int cap) {
    graph[from].push_back({to, static_cast<int>(graph[to].size()), cap});
    graph[to].push_back({from, static_cast<int>(graph[from].size() - 1), 0});
}

int maxFlow(int source, int sink, std::vector<std::vector<Edge>>& graph) {
    int flow = 0;
    while (true) {
        std::vector<int> parent(graph.size(), -1);
        std::queue<int> q;
        q.push(source);
        parent[source] = -2;
        while (!q.empty() && parent[sink] == -1) {
            int u = q.front();
            q.pop();
            for (const Edge &e : graph[u]) {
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
            for (const Edge &e : graph[u]) {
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
    int n, m, w, b, g;
    std::cin >> n >> m >> w >> b >> g;
    std::vector<std::string> grid(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> grid[i];
    }

    int numPix = n * m;
    int source = numPix;
    int sink = numPix + 1;
    std::vector<std::vector<Edge>> graph(numPix + 2);

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int ind = i * m + j;
            if (grid[i][j] == 'B') {
                addEdge(graph, source, ind, w);
                addEdge(graph, ind, sink, 0);
            } 
            else {
                addEdge(graph, source, ind, 0);
                addEdge(graph, ind, sink, b);
            }
            if (j + 1 < m) {
                int right = i * m + (j + 1);
                addEdge(graph, ind, right, g);
                addEdge(graph, right, ind, g);
            }
            if (i + 1 < n) {
                int down = (i + 1) * m + j;
                addEdge(graph, ind, down, g);
                addEdge(graph, down, ind, g);
            }
        }
    }
    int res = maxFlow(source, sink, graph);
    std::cout << res;

    return 0;
}