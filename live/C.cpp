#include <iostream>
#include <vector>
#include <algorithm>

std::vector<std::vector<int>> adj, adjRev;
std::vector<bool> visited;
std::vector<int> order, component;

void dfs1(int v) {
    visited[v] = true;
    for (int u : adj[v]) {
        if (!visited[u]) {
            dfs1(u);
        }
    }
    order.push_back(v);
}

void dfs2(int v, int cl) {
    component[v] = cl;
    for (int u : adjRev[v]) {
        if (component[u] == -1) {
            dfs2(u, cl);
        }
    }
}

int main() {
    int n;
    std::cin >> n;
    std::vector<std::vector<int>> preferences(n);
    for (int i = 0; i < n; ++i) {
        int k;
        std::cin >> k;
        preferences[i].resize(k);
        for (int j = 0; j < k; ++j) {
            std::cin >> preferences[i][j];
        }
    }

    std::vector<int> currentPartner(n);
    for (int i = 0; i < n; ++i) {
        int c;
        std::cin >> c;
        currentPartner[i] = (c - 1) + n;
    }

    int totalNodes = 2 * n;
    adj.resize(totalNodes);
    adjRev.resize(totalNodes);
    for (int i = 0; i < n; ++i) {
        int currentC = currentPartner[i];
        for (int cIn : preferences[i]) {
            int cInd = (cIn - 1) + n;
            if (cInd == currentC) {
                adj[cInd].push_back(i);
                adjRev[i].push_back(cInd);
            } 
            else {
                adj[i].push_back(cInd);
                adjRev[cInd].push_back(i);
            }
        }
    }

    visited.assign(totalNodes, false);
    order.clear();
    for (int i = 0; i < totalNodes; ++i) {
        if (!visited[i]) {
            dfs1(i);
        }
    }

    reverse(order.begin(), order.end());
    component.assign(totalNodes, -1);
    int cl = 0;
    for (int v : order) {
        if (component[v] == -1) {
            dfs2(v, cl);
            cl++;
        }
    }

    for (int i = 0; i < n; ++i) {
        std::vector<int> possible;
        int currentCIn = (currentPartner[i] - n) + 1;
        possible.push_back(currentCIn);
        for (int cIn : preferences[i]) {
            int cInd = (cIn - 1) + n;
            if (cIn == currentCIn) {
                continue;
            }
            if (component[i] == component[cInd]) {
                possible.push_back(cIn);
            }
        }
        std::sort(possible.begin(), possible.end());
        possible.erase(unique(possible.begin(), possible.end()), possible.end());

        std::cout << possible.size();
        for (int c : possible) {
            std::cout << " " << c;
        }
        std::cout << '\n';
    }

    return 0;
}