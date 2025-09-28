#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <cfloat>

double primMST(int n, std::vector<std::pair<int, int>>& cities) {
    std::vector<double> minDist(n, DBL_MAX);
    std::vector<bool> visited(n, false);
    minDist[0] = 0.0;
    double res = 0.0;

    for (int i = 0; i < n; ++i) {
        int u = -1;
        for (int j = 0; j < n; ++j) {
            if (!visited[j] && (u == -1 || minDist[j] < minDist[u])) {
                u = j;
            }
        }

        visited[u] = true;
        res += sqrt(minDist[u]);
        for (int v = 0; v < n; ++v) {
            if (!visited[v]) {
                double distX = cities[u].first - cities[v].first;
                double distY = cities[u].second - cities[v].second;
                double distSQ = distX * distX + distY * distY;
                if (distSQ < minDist[v]) {
                    minDist[v] = distSQ;
                }
            }
        }
    }
    return res;
}


int main() {
    int n;
    std::cin >> n;
    std::vector<std::pair<int, int>> cities(n);
    for (int i = 0; i < n; ++i) {
        int x, y;
        std::cin >> x >> y;
        cities[i] = {x, y};
    }
    double res = primMST(n, cities);
    std::cout << std::fixed << std::setprecision(5) << res;
    
    return 0;
}