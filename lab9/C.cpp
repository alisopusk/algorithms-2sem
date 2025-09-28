#include <iostream>
#include <vector>
#include <queue>

int dijkstra(const std::vector<std::vector<std::pair<int, int>>>& adjList, int n, int st, int fin) {
    std::vector<int> dist(n, INT_MAX);
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> priorityQueue;
    priorityQueue.push({st, 0});
    dist[st] = 0;

    while (!priorityQueue.empty()) {
        int u = priorityQueue.top().first;
        int currDist = priorityQueue.top().second;
        priorityQueue.pop();

        if (currDist > dist[u]) {
            continue;
        }

        for (const std::pair<int, int>& edge : adjList[u]) {
            int v = edge.first;
            int weight = edge.second;
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                priorityQueue.push({v, dist[v]});
            }
        }
    }
    
    if (dist[fin] == INT_MAX) {
        return -1;
    }
    else {
        return dist[fin];
    }
}

int main() {
    int n, m, st, fin;
    std::cin >> n >> m >> st >> fin;
    std::vector<std::vector<std::pair<int, int>>> adjList(n);
    for (int i = 0; i < m; ++i) {
        int b, e, w;
        std::cin >> b >> e >> w;
        adjList[b - 1].push_back({e - 1, w});
        adjList[e - 1].push_back({b - 1, w});
    }
    
    int res = dijkstra(adjList, n, st - 1, fin - 1);
    std :: cout << res;
    
    return 0;
}