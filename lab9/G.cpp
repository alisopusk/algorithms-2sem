#include <iostream>
#include <vector>

void floydWarshall(int n, std::vector<std::vector<int>>& dist) {
    for (int i = 0; i < n; ++i) {
        for (int u = 0; u < n; ++u) {
            for (int v = 0; v < n; ++v) {
                if (dist[u][i] != -1 && dist[i][v] != -1 && (dist[u][v] > dist[u][i] + dist[i][v] || dist[u][v] == -1)) {
                    dist[u][v] = dist[u][i] + dist[i][v];
                }   
            }
        }
    }
}

int main() {
    int n;
    std::cin >> n;
    std::vector<std::vector<int>> dist(n, std::vector<int>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cin >> dist[i][j];
        }
    }

    int diam = 0;
    int rad = INT_MAX;
    floydWarshall(n, dist);
    for (int i = 0; i < n; ++i) {
        int currMax = 0;
        for (int j = 0; j < n; ++j) {
            if (i != j && dist[i][j] != -1) {
                currMax = std::max(currMax, dist[i][j]); 
            } 
        }
        diam = std::max(diam, currMax);
        rad = std::min(rad, currMax);   
    }
    std::cout << diam << '\n' << rad;

    return 0;
}