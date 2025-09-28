#include <iostream>
#include <vector>
#include <queue>

struct Node {
    int vertex;
    int left;
    int right;
    Node(int v, int l, int r) : vertex(v), left(l), right(r) {}
};

void bfs(int vertex, std::vector<std::vector<int>>& adjList, int* u, int* v, int* l, int* r, int n, int& res) {
    std::vector<std::vector<std::pair<int, int>>> temp(n + 1);
    std::queue<Node> queue;
    queue.push(Node(vertex, 1, 1000000));
    while (!queue.empty()) {
        Node current = queue.front();
        queue.pop();
        if (current.vertex == n) {
            res = std::max(res, current.right - current.left + 1);
            continue;
        }

        bool alreadyRange = false;
        for (std::pair<int, int>& already : temp[current.vertex]) {
            int alreadyLeft = already.first;
            int alreadyRight = already.second;
            if (alreadyLeft <= current.left && alreadyRight >= current.right) {
                alreadyRange = true;
                break;
            }
        }

        if (alreadyRange) {
            continue;
        }

        temp[current.vertex].push_back({current.left, current.right});
        for (int hall : adjList[current.vertex]) {
            int nextRoom;
            if (u[hall] == current.vertex) {
                nextRoom = v[hall];
            }
            else {
                nextRoom = u[hall];
            }
            int newLeft = std::max(current.left, l[hall]);
            int newRight = std::min(current.right, r[hall]);
            queue.push(Node(nextRoom, newLeft, newRight));
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);
    std::cout.tie(0);

    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> adjList(n + 1);
    int* u = new int[m + 1];
    int* v = new int[m + 1];
    int* l = new int[m + 1];
    int* r = new int[m + 1];

    for (int i = 1; i <= m; ++i) {
        std::cin >> u[i] >> v[i];
        adjList[v[i]].push_back(i);
        adjList[u[i]].push_back(i);
    }
    for (int i = 1; i <= m; ++i) {
        std::cin >> l[i] >> r[i];
    }

    int res = 0;
    bfs(1, adjList, u, v, l, r, n, res);
    if (res == 0) {
        std::cout << -1;
    } 
    else {
        std::cout << res;
    }

    delete[] u;
    delete[] v;
    delete[] l;
    delete[] r;

    return 0;
}