#include <iostream>
#include <vector>
#include <stack>

void dfs(int vertex, std::vector<std::vector<int>>& adjList, std::stack<int>& stack, bool* visited) {
    visited[vertex] = true;
    for (int  i : adjList[vertex]) {
        if (!visited[i]) {
            dfs(i, adjList, stack, visited);
        }
    }
    stack.push(vertex);
}

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> adjList(n + 1); 
    for (int i = 0; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        adjList[u].push_back(v);
    }

    bool* visited = new bool[n + 1];
    for (int i = 0; i < n + 1; ++i){
        visited[i] = false;
    }

    std::stack<int> stack;
    for (int i = 1; i <= n; ++i) {
        if (!visited[i]) {
            dfs(i, adjList, stack, visited);
        }
    }

    int* index = new int[n+1];
    int currInd = 1;
    while (!stack.empty()) {
        int vertex = stack.top();
        index[vertex] = currInd;
        currInd++;
        stack.pop();
    }

    for (int i = 1; i <= n; ++i) {
        std::cout << index[i] << " ";
    }
    
    delete[] index;
    delete[] visited;
    
    return 0;
}