#include <iostream>
#include <vector>
#include <queue>

struct Plant {
    int x, y, z, h;
};

bool isPlant(int x, int y, int z, Plant* plants, int k) {
    for (int i = 0; i < k; ++i) {
        if (x >= plants[i].x && y >= plants[i].y && z >= plants[i].z) {
            return true;
        }
    }
    return false;
}

void bfs(int stX, int stY, int stZ, std::vector<int>* coordinates, int inf, int* dist, int finX, int finY, int finZ, int e, int& res) {
    int st = stX * 102 * 201 + stY * 201 + stZ;
    int fin = finX * 102 * 201 + finY * 201 + finZ;
    dist[st] = 0;
    std::queue<int> queue;
    queue.push(st);

    while (!queue.empty()) {
        int vertex = queue.front();
        queue.pop();
        if (vertex == fin) {
            res = dist[vertex];
            return;
        }

        for (int i = 0; i < coordinates[vertex].size(); ++i) {
            int neigh = coordinates[vertex][i];
            if (dist[neigh] == inf) {
                dist[neigh] = dist[vertex] + 1;
                queue.push(neigh);
            }
        }
    }

    res = -1;
}

int main() {
    int k, e;
    std::cin >> k >> e;
    int xs, ys, zs, xf, yf, zf;
    std::cin >> xs >> ys >> zs >> xf >> yf >> zf;
    int st = xs * 102 * 201 + ys * 201 + zs;
    int fin = xf * 102 * 201 + yf * 201 + zf;

    if (st == fin) {
        std::cout << 0;
        return 0;
    }
    
    bool* isBlocked = new bool[102 * 102 * 201]{false};
    Plant* plants = new Plant[k];
    for (int i = 0; i < k; ++i) {
        std::cin >> plants[i].x >> plants[i].y >> plants[i].z >> plants[i].h;
        for (int j = 0; j < plants[i].h; ++j) {
            int ind = (plants[i].x * 102 * 201) + (plants[i].y * 201) + (plants[i].z + j);
            isBlocked[ind] = true; 
        }
    }

    if (isBlocked[fin]) {
        std::cout << -1;
        delete[] isBlocked;
        delete[] plants;

        return 0;
    }

    std::vector<int>* coordinates = new std::vector<int>[102 * 102 * 201];

    int distX[] = {1, -1, 0, 0, 0, 0};
    int distY[] = {0, 0, 1, -1, 0, 0};
    int distZ[] = {0, 0, 0, 0, 1, -1};

    for (int x = 1; x < 101; ++x) {
        for (int y = 1; y < 101; ++y) {
            for (int z = 1; z < 200; ++z) {
                int curr = x * 102 * 201 + y * 201 + z;
                if (!isBlocked[curr]) { 
                    for (int i = 0; i < 6; ++i) { 
                        int newX = x + distX[i];
                        int newY = y + distY[i];
                        int newZ = z + distZ[i];
                        if (newX <= 100 && newY <= 100 && newZ <= 200) {
                            int neigh = newX * 102 * 201 + newY * 201 + newZ;
                            if (!isBlocked[neigh]) {
                                coordinates[curr].push_back(neigh);
                            }
                        }
                    }
                }
            }
        }
    }

    int* dist = new int[102 * 102 * 201];
    for (int i = 0; i < 102 * 102 * 201; ++i) {
        dist[i] = 102 * 102 * 201; 
    }

    int res = -1;
    bfs(xs, ys, zs, coordinates, 102 * 102 * 201, dist, xf, yf, zf, e, res);
    if (res == -1 || res > e) {
        std::cout << -1;
    }
    else {
        std::cout << res;
    }
    
    delete[] isBlocked;
    delete[] plants;
    delete[] coordinates;
    delete[] dist;

    return 0;
}