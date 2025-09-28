#include <iostream>
#include <vector>

struct City {
    int x, y;
};

int main() {
    int n;
    std::cin >> n;
    std::vector<City> cities(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> cities[i].x >> cities[i].y;
    }
    
    std::vector<long long> c(n);
    std::vector<long long> k(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> c[i];
    }
    for (int i = 0; i < n; ++i) {
        std::cin >> k[i];
    }
    
    std::vector<long long> minCosts(c.begin(), c.end());
    std::vector<bool> used(n, false);
    std::vector<int> stations;
    std::vector<int> parent(n, -1);
    std::vector<std::pair<int, int>> connections;
    long long res = 0;

    for (int i = 0; i < n; ++i) {
        int v = -1;
        long long currMin = LLONG_MAX;
        for (int j = 0; j < n; ++j) {
            if (!used[j] && minCosts[j] < currMin) {
                currMin = minCosts[j];
                v = j;
            }
        }
        
        if (v == -1) {
            break;
        }

        used[v] = true;
        res += currMin;
        if (currMin == c[v]) {
            stations.push_back(v + 1);
        }
        else {
            connections.push_back({parent[v] + 1, v + 1});
        }
        
        for (int u = 0; u < n; ++u) {
            if (!used[u]) {
                long long distX = abs(cities[v].x - cities[u].x);
                long long distY = abs(cities[v].y - cities[u].y);
                long long cost = abs(distX + distY) * (k[v] + k[u]);    
                if (cost < minCosts[u]) {
                    minCosts[u] = cost;
                    parent[u] = v;
                }
            }
        }
    }
    
    std::cout << res << '\n';
    std::cout << stations.size() << '\n';
    for (int i: stations) {
        std::cout << i << " ";
    }
    std::cout << '\n';
    std::cout << connections.size() << '\n';
    for (std::pair<int, int> i : connections) {
        std::cout << i.first << " " << i.second << '\n';
    }
    
    return 0;
}