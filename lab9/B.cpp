#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

int dijkstra(const std::vector<std::vector<int>>& adjMatrix, int n, int st, int fin, std::vector<int>& parents) {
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

        for (int v = 0; v < n; ++v) {
            if (dist[v] > dist[u] + adjMatrix[u][v] && adjMatrix[u][v] != -1) {
                dist[v] = dist[u] + adjMatrix[u][v];
                parents[v] = u;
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

std::vector<int> restoringPath(int st, int fin, const std::vector<int>& prev) {
    std::vector<int> path;
    int currInd = fin;
    while (currInd != -1) {
        path.push_back(currInd  + 1);
        currInd = prev[currInd];
    }
    reverse(path.begin(), path.end());
    return path;
}

int main() {
    int n, m, st, fin;
    std::cin >> n >> m >> st >> fin;
    std::vector<std::vector<int>> adjMatrix(n, std::vector<int>(n, -1)); 
    std::vector<int> prev(n, -1);

    for (int i = 0; i < m; ++i) {
        int b, e, w;
        std::cin >> b >> e >> w;
        adjMatrix[b - 1][e - 1] = w;
        adjMatrix[e - 1][b - 1] = w;
    }
    
    int res = dijkstra(adjMatrix, n, st - 1, fin - 1, prev);
    if (res == -1) {
        std::cout << -1;
    }
    else {
        std::vector<int> path = restoringPath(st - 1, fin - 1, prev);
        std::cout << res << '\n';
        for (int i = 0; i < path.size(); ++i) {
            std::cout << path[i] << " ";
        }
    }
    
    return 0;
}