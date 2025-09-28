#include <iostream>
#include <vector>

void dfs(int vertex, std::vector<std::vector<int>>& adjList, bool* visited) {
    visited[vertex] = true;
    for (int i : adjList[vertex]) {
        if (!visited[i]) {
            dfs(i, adjList, visited);
        }
    }
}

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> adjList(n + 1);
    bool* visited = new bool[n + 1];
    for (int i = 0; i < n + 1; ++i) {
        visited[i] = false;
    }

    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        adjList[u].push_back(v);
        adjList[v].push_back(u);
    }
    
    int compCount = 0;
    for (int i = 1; i <= n; ++i) {
        if (!visited[i]) {
            dfs(i, adjList, visited);
            compCount++;
        }
    }
    std::cout << compCount;

    delete[] visited;
    
    return 0;
}