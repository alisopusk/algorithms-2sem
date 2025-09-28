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

void dfsRev(int vertex, std::vector<std::vector<int>>& adjRevList, std::stack<int>& stack, bool* visited, int* components, int compId) {
    visited[vertex] = true;
    components[vertex] = compId;
    for (int  i : adjRevList[vertex]) {
        if (!visited[i]) {
            dfsRev(i, adjRevList, stack, visited, components, compId);
        }
    }
    stack.push(vertex);
}

int main() {
    int n, m, q;
    std::cin >> n >> m >> q;
    std::vector<std::vector<int>> adjList(n + 1);
    std::vector<std::vector<int>> adjRevList(n + 1);
    for (int i = 0; i < m; ++i) {
        int start, end;
        std::cin >> start >> end;
        adjList[start].push_back(end);
        adjRevList[end].push_back(start);
    }
    
    bool* visited = new bool[n + 1];
    for (int i = 0; i < n + 1; ++i) {
        visited[i] = false;
    }
    
    std::stack<int> stack;
    for (int i = 1; i <= n; ++i) {
        if (!visited[i]) {
            dfs(i, adjList, stack, visited);
        }
    }
    for (int i = 0; i < n + 1; ++i) {
        visited[i] = false;
    }

    int* components = new int[n + 1]; 
    int compId = 0;
    while (!stack.empty()) {
        int vertex = stack.top();
        stack.pop();
        if (!visited[vertex]) {
            dfsRev(vertex, adjRevList, stack, visited, components, compId);
            compId++;
        }   
    }
    
    for (int i = 0; i < q; ++i) {
        int a, b;
        std::cin >> a >> b;
        if (components[a] == components[b]) {
            std::cout << "YES" << '\n';
        }
        else {
        std::cout << "NO" << '\n';
        }
    }

    delete[] visited;
    delete[] components;

    return 0;
}