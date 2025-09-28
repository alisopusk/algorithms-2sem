#include <iostream>
#include <vector>

struct Edge {
    int a, b;
    double courseFromA, comissionFromA, courseFromB, comissionFromB;
};

bool bellmanFord(int n, int st, double value, std::vector<Edge>& edges) {
    std::vector<double> dist(n, 0.0); 
    dist[st] = value;

    for (int i = 0; i < n - 1; ++i) {
        for (Edge& e : edges) {
            if (dist[e.a] > 0 &&  (dist[e.a] - e.comissionFromA) * e.courseFromA > dist[e.b]) {
                dist[e.b] =  (dist[e.a] - e.comissionFromA) * e.courseFromA;
            }
            if (dist[e.b] > 0 && (dist[e.b] - e.comissionFromB) * e.courseFromB > dist[e.a]) {
                dist[e.a] = (dist[e.b] - e.comissionFromB) * e.courseFromB;
            }
        }
    }

    for (Edge& e : edges) {
        if (dist[e.a] > 0 &&  (dist[e.a] - e.comissionFromA) * e.courseFromA> dist[e.b]) {
            return true; 
        }
        if (dist[e.b] > 0 && (dist[e.b] - e.comissionFromB) * e.courseFromB > dist[e.a]) {
            return true;
        }
    }
    
    return false;
}

int main() {
    int n, m, st;
    double v;
    std::cin >> n >> m >> st >> v;

    std::vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) {
        int a, b;
        double courseFromA, comissionFromA, courseFromB, comissionFromB;
        std::cin >> a >> b >> courseFromA >> comissionFromA >> courseFromB >> comissionFromB;
        edges[i] = {a - 1, b - 1, courseFromA, comissionFromA, courseFromB, comissionFromB};
    }

    if (bellmanFord(n, st - 1, v, edges)) {
        std::cout << "YES";
    } 
    else {
        std::cout << "NO";
    }

    return 0;
}