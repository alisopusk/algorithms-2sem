#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>

void bfs(std::vector<std::vector<int>>& adjList, int start, int* distance) {
    std::queue<int> q;
    distance[start] = 0;
    q.push(start);
    while (!q.empty()) {
        int vertex = q.front();
        q.pop();
        for (int u : adjList[vertex]) {
            if (distance[u] == -1) {
                distance[u] = distance[vertex] + 1;
                q.push(u);
            }
        }
    }
}

int main() {
    int n, m , k;
    std::cin >> n >> m >> k;
    std::vector<std::vector<int>> adjList(n + 1);

    if (n == 0) {
        std::cout << "NO\n";
        return 0;
    }
    
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        adjList[u].push_back(v);
        adjList[v].push_back(u);
    }
    
    int* distance = new int[n + 1];
    for (int i = 0; i < n + 1; ++i) {
        distance[i] = -1;
    }
    
    bfs(adjList, 1, distance);
    std::vector<int> res;
    for (int i = 1; i <= n; ++i) {
        if (k == distance[i]) {
            res.push_back(i);
        }
    }

    std::sort(res.begin(), res.end());
    if(res.empty()){
        std::cout << "NO\n";
        return 0;
    }
    else {
        for (int i = 0; i < res.size(); ++i) {
            std::cout << res[i] << '\n';
        }
    }

    delete[] distance;
    
    return 0;
}
