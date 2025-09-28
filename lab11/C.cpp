#include <iostream>
#include <vector>
#include <queue>

int INF = 1e9;

bool bfs( std::vector<std::vector<int>>& adj, std::vector<int>& pairU, std::vector<int>& pairV, std::vector<int>& dist, int n1) {
    std::queue<int> q;
    for (int u = 1; u <= n1; ++u) {
        if (pairU[u] == 0) {
            dist[u] = 0;
            q.push(u);
        } 
        else {
            dist[u] = INF;
        }
    }

    dist[0] = INF;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (dist[u] < dist[0]) {
            for (int v : adj[u]) {
                if (dist[pairV[v]] == INF) {
                    dist[pairV[v]] = dist[u] + 1;
                    q.push(pairV[v]);
                }
            }
        }
    }
    return dist[0] != INF;
}

bool dfs(int u,  std::vector<std::vector<int>>& adj, std::vector<int>& pairU, std::vector<int>& pairV, std::vector<int>& dist) {
    if (u != 0) {
        for (int v : adj[u]) {
            if (dist[pairV[v]] == dist[u] + 1) {
                if (dfs(pairV[v], adj, pairU, pairV, dist)) {
                    pairU[u] = v;
                    pairV[v] = u;
                    return true;
                }
            }
        }
        dist[u] = INF;
        return false;
    }
    return true;
}

int hopcroftKarp( std::vector<std::vector<int>>& adj, int n1, int n2) {
    std::vector<int> pairU(n1 + 1, 0);
    std::vector<int> pairV(n2 + 1, 0);
    std::vector<int> dist(n1 + 1);
    int result = 0;
    while (bfs(adj, pairU, pairV, dist, n1)) {
        for (int u = 1; u <= n1; ++u) {
            if (pairU[u] == 0) {
                if (dfs(u, adj, pairU, pairV, dist)) {
                    result++;
                }
            }
        }
    }
    return result;
}

void processFirstDole( std::vector<std::vector<int>>& adj, int orig, std::vector<char>& res, int n1, int n2) {
    for (int u = 1; u <= n1; ++u) {
        std::vector<std::vector<int>> adjCopy = adj;
        adjCopy[u].clear();
        int currMatch = hopcroftKarp(adjCopy, n1, n2);
        if (currMatch < orig) {
            res[u] = 'N';
        }
        else {
            res[u] = 'P';
        }   
    }
}

void processSecondDole( std::vector<std::vector<int>>& adj,  std::vector<std::vector<int>>& transposed, int orig, std::vector<char>& res, int n1, int n2) {
    for (int v = 1; v <= n2; ++v) {
        std::vector<std::vector<int>> adjCopy = adj;
        for (int u : transposed[v]) {
            std::vector<int>& edges = adjCopy[u];
            std::vector<int> newEdges;
            for (int value : edges) {
                if (value != v) {
                    newEdges.push_back(value);
                }
            }
            edges = newEdges;        
        }

        int currMatch = hopcroftKarp(adjCopy, n1, n2);
        if (currMatch < orig) {
            res[v] = 'N';
        }
        else {
            res[v] = 'P';
        }
    }
}

int main() {
    int n1, n2, m;
    std::cin >> n1 >> n2 >> m;
    std::vector<std::vector<int>> adj(n1 + 1);
    std::vector<std::vector<int>> transposed(n2 + 1);

    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        adj[u].push_back(v);
        transposed[v].push_back(u);
    }
    
    int orig = hopcroftKarp(adj, n1, n2);
    std::vector<char> res1(n1 + 1, 'P');
    std::vector<char> res2(n2 + 1, 'P');
    processFirstDole(adj, orig, res1, n1, n2);
    processSecondDole(adj, transposed, orig, res2, n1, n2);
    for (int i = 1; i <= n1; ++i) {
        std::cout << res1[i];
    }
    std::cout << '\n';
    for (int i = 1; i <= n2; ++i) {
        std::cout << res2[i];
    }
    
    return 0;
}