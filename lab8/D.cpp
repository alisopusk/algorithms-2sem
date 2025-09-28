#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

void dfs(int vertex, std::vector<std::vector<int>>& adjList, std::stack<int>& stack, bool* visited) {
    visited[vertex] = true;
    for (int i : adjList[vertex]) {
        if (!visited[i]) {
            dfs(i, adjList, stack, visited);
        }
    }
    stack.push(vertex);
}

void dfsRev(int vertex, std::vector<std::vector<int>>& adjRevList, std::stack<int>& stack, bool* visited, int* components, int compId) {
    visited[vertex] = true;
    components[vertex] = compId;
    for (int i : adjRevList[vertex]) {
        if (!visited[i]) {
            dfsRev(i, adjRevList, stack, visited, components, compId);
        }
    }
}

int main() {
    int n, m;
    std::cin >> n >> m;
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
            ++compId;
        }
    }

    int* minComp = new int[compId];
    for (int i = 0; i < compId; ++i) {
        minComp[i] = n + 1;
    }
    for (int i = 1; i <= n; ++i) {
        if (i < minComp[components[i]]) {
            minComp[components[i]] = i;
        }
    }

    std::vector<std::pair<int, int>> edges;
    for (int i = 1; i <= n; ++i) {
        for (int j : adjList[i]) {
            if (components[i] != components[j]) {
                edges.emplace_back(minComp[components[i]], minComp[components[j]]);
            }   
        }
    }

    std::sort(edges.begin(), edges.end());
    std::vector<std::pair<int, int>> uniq;
    if (!edges.empty()) {
        uniq.push_back(edges[0]);
        for (int i = 1; i < edges.size(); ++i) {
            if (edges[i] != uniq.back()) {
                uniq.push_back(edges[i]);
            }
        }
    }

    std::cout << compId << " " << uniq.size() << '\n';
    for (std::pair<int, int>& edge : uniq) {
        std::cout << edge.first << " " << edge.second << '\n';
    }

    delete[] visited;
    delete[] minComp;
    delete[] components;
    
    return 0;
}
