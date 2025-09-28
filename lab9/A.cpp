#include <iostream>
#include <vector>
#include <queue>

int dijkstra(const std::vector<std::vector<int>>& adjMatrix, int n, int st, int fin) {
    std::vector<int> dist(n, INT_MAX);
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> priorityQueue;
    priorityQueue.push({st, 0});
    dist[st] = 0;
    while (!priorityQueue.empty()) {
        int u = priorityQueue.top().first;
        int currDist = priorityQueue.top().second;
        priorityQueue.pop();
        for (int v = 0; v < n; ++v) {
            if (dist[v] > dist[u] + adjMatrix[u][v] && adjMatrix[u][v] != -1) {
                dist[v] = dist[u] + adjMatrix[u][v];
                priorityQueue.push({v, dist[v]});
            }
        }
    }
    
    if (dist[fin] == INT_MAX){
        return -1;
    }
    else {
        return dist[fin];
    } 
}

int main() {
    int n, st, fin;
    std::cin >> n >> st >> fin;
    std::vector<std::vector<int>> adjMatrix(n, std::vector<int>(n)); 
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cin >> adjMatrix[i][j];
        }
    }
    int res = dijkstra(adjMatrix, n, st - 1, fin - 1);
    std::cout << res;

    return 0;
}