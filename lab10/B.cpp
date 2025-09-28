#include <iostream>
#include <queue>
#include <vector>

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<std::pair<int, int>>> adjList(n + 1);
    for (int i = 0; i < m; ++i) {
        int b, e, w;
        std::cin >> b >> e >> w;
        adjList[b].push_back({e, w});
        adjList[e].push_back({b, w});
    }

    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> priorityQueue;
    std::vector<bool> visited(n + 1, false);
    int res = 0;
    priorityQueue.push({0, 1});

    while (!priorityQueue.empty()) {
        std::pair<int, int> top = priorityQueue.top();
        int currValue = top.first;
        int currVertex = top.second;
        priorityQueue.pop();

        if (visited[currVertex]) {
            continue;
        }
        
        visited[currVertex] = true;
        res += currValue;
        for (int i = 0; i < adjList[currVertex].size(); ++i) {
            int vertex = adjList[currVertex][i].first;
            int weight = adjList[currVertex][i].second;
            if (!visited[vertex]) {
                priorityQueue.push({weight, vertex});
            }   
        }
    }
    std::cout << res;
    
    return 0;
}