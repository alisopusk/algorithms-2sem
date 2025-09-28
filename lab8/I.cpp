#include <iostream>
#include <vector>

void dfs(int vertex, std::vector<std::vector<int>>& adjList, bool* visited, int& compId) {
    visited[vertex] = true;
    compId++;
    for (int i : adjList[vertex]) {
        if (!visited[i]) {
            dfs(i, adjList, visited, compId);
        }   
    }
}

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> adjList(n + 1);

    for (int i = 1; i <= m; ++i) {
        int u, v;
        std::cin >> u >> v;
        adjList[u].push_back(v);
        adjList[v].push_back(u);
    }

    bool* visited = new bool[n + 1];
    for (int i = 0; i < n + 1; ++i) {
        visited[i] = false;
    }
    
    int compId = 0;
    dfs(1, adjList, visited, compId);
    
    if (n == m && compId == n) {
        std::cout << "ARCHIMEDES";
        return 0;
    }
    std::cout << "EUCLID";
    
    delete[] visited;
    
    return 0;
}