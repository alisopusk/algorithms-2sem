#include <iostream>
#include <vector>

bool dfs(int vertex, std::vector<std::vector<int>>& adjList, bool* visited, int parent) {
    visited[vertex] =  true;
    for (int i : adjList[vertex]) {
        if (!visited[i]) {
            if (dfs(i, adjList, visited, vertex)) {
                return true;
            }
        }
        else if (i != parent) {
            return true;
        }
    }
    return false;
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

    bool cycle = false;
    for (int i = 1; i <= n; ++i) {
        if (!visited[i]) {
            if (dfs(i, adjList, visited, 0)) {
                cycle = true;
                break;
            } 
        }
    }
    
    if (cycle) {
        std::cout << "YES";
    }
    else {
        std::cout << "NO";
    }

    delete[] visited;

    return 0;
}   