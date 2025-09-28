#include <iostream>
#include <vector>

struct Edge {
    int to;
    int rev;
    int capacity;
    int flow;
};

struct Match {
    int firstTeam;
    int secondTeam;
    int matchesCount;
};

void addEdge(std::vector<std::vector<Edge>>& graph, int from, int to, int cap) {
    graph[from].push_back({to, static_cast<int>(graph[to].size()), cap, 0});
    graph[to].push_back({from, static_cast<int>(graph[from].size() - 1), 0, 0});
}

int dfs(std::vector<std::vector<Edge>>& graph, std::vector<bool>& visited, int v, int sink, int flow) {
    if (v == sink) {
        return flow;
    }
    visited[v] = true;
    for (Edge& e : graph[v]) {
        if (!visited[e.to] && e.capacity > e.flow) {
            int minFlow = std::min(flow, e.capacity - e.flow);
            int res = dfs(graph, visited, e.to, sink, minFlow);
            if (res > 0) {
                e.flow += res;
                graph[e.to][e.rev].flow -= res;
                return res;
            }   
        }
    }
    return 0;
}

int maxFlow(std::vector<std::vector<Edge>>& graph, int source, int sink) {
    int flow = 0;
    while (true) {
        std::vector<bool> visited(graph.size(), false);
        int res = dfs(graph, visited, source, sink, INT_MAX);
        if (res == 0) {
            break;
        }
        flow += res;
    }
    return flow;
}

int main() {
    int n;
    std::cin >> n;
    std::vector<int> currWins(n);
    std::vector<int> remMatches(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> currWins[i];
    }
    for (int i = 0; i < n; ++i) {
        std::cin >> remMatches[i];
    }
    
    std::vector<std::vector<int>> matrix(n, std::vector<int>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cin >> matrix[i][j];
        }
    }

    int aurMax = currWins[0] + remMatches[0];
    std::vector<int> possibleMin(n - 1);
    for (int i = 1; i < n; ++i) {
        possibleMin[i - 1] = aurMax - currWins[i];
        if (possibleMin[i - 1] < 0) {
            std::cout << "NO\n";
            return 0;
        }
    }

    std::vector<Match> matches;
    int total = 0;
    for (int i = 1; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            int count = matrix[i][j];
            matches.push_back({i, j, count});
            total += count;
        }
    }
    
    int source = 0;
    int sink = matches.size() + n;
    std::vector<std::vector<Edge>> graph(sink + 1);
    for (int i = 0; i < matches.size(); ++i) {
        addEdge(graph, source, 1 + i, matches[i].matchesCount);
    }
    for (int i = 0; i < matches.size(); ++i) {
        int matchNode = 1 + i;
        int teamFir = 1 + matches.size() + (matches[i].firstTeam - 1);
        int teamSec = 1 + matches.size() + (matches[i].secondTeam - 1);
        addEdge(graph, matchNode, teamFir, matches[i].matchesCount);
        addEdge(graph, matchNode, teamSec, matches[i].matchesCount);
    }
    for (int i = 1; i < n; ++i) {
        int teamNode = 1 + matches.size() + (i - 1);
        addEdge(graph, teamNode, sink, possibleMin[i - 1]);
    }

    int res = maxFlow(graph, source, sink);
    if (res == total) {
        std::cout << "YES";
    }
    else {
        std::cout << "NO";
    }
    
    return 0;
}