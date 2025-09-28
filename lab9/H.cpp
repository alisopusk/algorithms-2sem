#include <iostream>
#include <vector>

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> edges;
    for (int i = 2; i <= n; ++i) {
        edges.push_back({1, i, i - 2});
    }

    int addEdges = m - (n - 1);
    for (int i = 2; i <= n && addEdges > 0; ++i) {
        for (int j = i + 1; j <= n && addEdges > 0; ++j) {
            edges.push_back({i, j, j - i - 1});
            addEdges--;
        }
    }

    for (std::vector<int>& e : edges) {
        std::cout << e[0] << " " << e[1] << " " << e[2] << '\n';
    }

    return 0;
}