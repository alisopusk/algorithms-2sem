#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <numeric>
#include <tuple>

struct Point {
    long long x, y; 
    int id; 
    
    Point() {}
    Point(long long x, long long y, int id = -1) : x(x), y(y), id(id) { }

    Point operator-(const Point& p) const {
        return Point(x - p.x, y - p.y);    // вычитание векторов
    }
    
    long long cross(const Point& p) const {
        return x * p.y - y * p.x;   // векторное произведение двух векторов 
    }

    long long cross(const Point& a, const Point& b) const {
        return (a - *this).cross(b - *this);    // векторное произведение для трех точек (определяет взаимное расположение)
    } 

    long long dot(const Point& p) const {
        return x * p.x + y * p.y;    // скалярное произведение двух векторов
    }

    long long dot(const Point& a, const Point& b) const {
        return (a - *this).dot(b - *this);    // скалярное произведение для трех точек (определяет угол между векторами)
    }

    long long sqrLength() const {
        return this->dot(*this);    // квадрат длины вектора 
    }

    bool operator==(const Point& p) const {
        return x == p.x && y == p.y && id == p.id;
    }

    bool operator<(const Point& p) const {
        return x < p.x || (x == p.x && y < p.y);
    }
};

const Point infPt = Point(1e18, 1e18);

struct QuadEdge {
    Point orig;         // начальная точка ребра
    QuadEdge* rot = nullptr;    // указатель на повернутое ребро
    QuadEdge* next = nullptr;   // следующее ребро в кольце
    bool used = false;
    
    QuadEdge* rev() const {
        return rot->rot;    // следующее ребро
    }

    QuadEdge* lnext() const {
        return rot->rev()->next->rot;    // следующее ребро слева (против часовой стрелки)
    }

    QuadEdge* oprev() const {
        return rot->next->rot;    // предыдущее ребро из начала
    }

    Point dest() const {
        return rev()->orig;    // конечная точка ребра
    }
};


QuadEdge* makeEdge(Point from, Point to) {
    QuadEdge* e1 = new QuadEdge;    // from - to
    QuadEdge* e2 = new QuadEdge;    // to - from
    QuadEdge* e3 = new QuadEdge;    // повернутое ребро 1
    QuadEdge* e4 = new QuadEdge;    // повернутое ребро 2
    
    e1->orig = from;
    e2->orig = to;
    e3->orig = e4->orig = infPt;
    
    e1->rot = e3;
    e2->rot = e4;
    e3->rot = e2;
    e4->rot = e1;

    e1->next = e1;
    e2->next = e2;
    e3->next = e4;
    e4->next = e3;
    
    return e1;
}


void splice(QuadEdge* a, QuadEdge* b) {
    std::swap(a->next, b->next);
    std::swap(a->next->rot->next, b->next->rot->next);
}

void deleteEdge(QuadEdge* e) {
    splice(e, e->oprev());
    splice(e->rev(), e->rev()->oprev());

    delete e->rev()->rot;
    delete e->rev();
    delete e->rot;
    delete e;
}

QuadEdge* connect(QuadEdge* a, QuadEdge* b) {
    QuadEdge* e = makeEdge(a->dest(), b->orig);
    splice(e, a->lnext());
    splice(e->rev(), b);
    return e;
}

int compare(long long x) {
    return (x > 0) - (x < 0); 
}

bool leftOfEdge(Point p, QuadEdge* e) {
    return compare(p.cross(e->orig, e->dest())) > 0;
}

bool rightOfEdge(Point p, QuadEdge* e) {
    return compare(p.cross(e->orig, e->dest())) < 0;
}

bool inСircle(Point a, Point b, Point c, Point d) {
    double ax = a.x - d.x, ay = a.y - d.y;
    double bx = b.x - d.x, by = b.y - d.y;
    double cx = c.x - d.x, cy = c.y - d.y;

    double det = ax * (by * (cx * cx + cy * cy) - cy * (bx * bx + by * by)) -
                 ay * (bx * (cx * cx + cy * cy) - cx * (bx * bx + by * by)) + 
                 (ax * ax + ay * ay) * (bx * cy - by * cx);

    return det > 0;
}

std::pair<QuadEdge*, QuadEdge*> build(int l, int r, std::vector<Point>& p) {
    // базовый случай: 2 точки
    if (r - l + 1 == 2) {
        QuadEdge* res = makeEdge(p[l], p[r]);
        return std::make_pair(res, res->rev());
    }

    // базовый случай: 3 точки
    if (r - l + 1 == 3) {
        QuadEdge* a = makeEdge(p[l], p[l + 1]);
        QuadEdge* b = makeEdge(p[l + 1], p[r]);
        splice(a->rev(), b);
        
        long long cross = p[l].cross(p[l + 1], p[r]);
        if (cross == 0) {
            // точки на одной прямой
            return std::make_pair(a, b->rev());
        }
        
        QuadEdge* c = connect(b, a);
        if (cross > 0) {
            // против часовой стрелки
            return std::make_pair(a, b->rev());
        } 
        else {
            // по часовой стрелке
            return std::make_pair(c->rev(), c);
        }
    }

    int mid = (l + r) / 2;
    
    // построение триангуляции для левой и правой половин
    auto leftPair = build(l, mid, p);
    auto rightPair = build(mid + 1, r, p);
    
    QuadEdge *leftL = leftPair.first;
    QuadEdge *leftR = leftPair.second;
    QuadEdge *rightL = rightPair.first;
    QuadEdge *rightR = rightPair.second;
    
    // поиск нижней общей касательной
    while (true) {
        if (leftOfEdge(rightR->orig, leftR)) {
            leftR = leftR->lnext();
            continue;
        }
        if (rightOfEdge(leftR->orig, rightR)) {
            rightR = rightR->rev()->next;
            continue;
        }
        break;
    }

    QuadEdge* newEdge = connect(rightR->rev(), leftR);
    auto valid = [&newEdge](QuadEdge* e) { 
        return rightOfEdge(e->dest(), newEdge); 
    };

    if (leftR->orig == leftL->orig) {
        leftL = newEdge->rev();
    }
    if (rightR->orig == rightL->orig) {
        rightL = newEdge;
    }

    while (true) {
        QuadEdge* leftCand = newEdge->rev()->next;
        QuadEdge* rightCand = newEdge->oprev();
        
        // проверка и удаление невалидных ребер слева
        if (valid(leftCand)) {
            while (inСircle(newEdge->dest(), newEdge->orig, 
                            leftCand->dest(), leftCand->next->dest())) {
                QuadEdge* temp = leftCand->next;
                deleteEdge(leftCand);
                leftCand = temp;
            }
        }

        // проверка и удаление невалидных ребер справа
        if (valid(rightCand)) {
            while (inСircle(newEdge->dest(), newEdge->orig, 
                            rightCand->dest(), rightCand->oprev()->dest())) {
                QuadEdge* temp = rightCand->oprev();
                deleteEdge(rightCand);
                rightCand = temp;
            }
        }

        if (!valid(leftCand) && !valid(rightCand)) {
            break;
        }
        
        // выбор следующего ребра для соединения
        if (!valid(leftCand) || (valid(rightCand) && 
            inСircle(leftCand->dest(), leftCand->orig, rightCand->orig, rightCand->dest()))) {
            newEdge = connect(rightCand, newEdge->rev());
        } else {
            newEdge = connect(newEdge->rev(), leftCand->rev());
        }
    }
    
    return std::make_pair(leftL, rightL);
}

std::vector<std::pair<int, int>> delaunayEdges(std::vector<Point> p) {
    std::sort(p.begin(), p.end());
    auto buildRes = build(0, (int)p.size()-1, p);
    QuadEdge* le = buildRes.first;
    QuadEdge* re = buildRes.second;
    std::vector<QuadEdge*> edges;
    
    auto addEdge = [&](QuadEdge* e) {
        QuadEdge* curr = e;
        do {
            curr->used = true;
            edges.push_back(curr->rev());
            curr = curr->lnext();
        } while (curr != e);
    };

    addEdge(le);
    for (size_t i = 0; i < edges.size(); ++i) {
        if (!(le = edges[i])->used) {
             addEdge(le);
        }
    }

    std::vector<std::pair<int, int>> res;
    for (QuadEdge* e : edges) {
        if (e->orig.id < e->dest().id) { 
            res.emplace_back(e->orig.id, e->dest().id);
        }
    }
    
    return res;
}

struct DSU {
    std::vector<int> parent, rank;
    
    DSU(int n) : parent(n), rank(n, 1) {
        std::iota(parent.begin(), parent.end(), 0);
    }
    
    int find(int u) {
        while (parent[u] != u) {
            parent[u] = parent[parent[u]]; 
            u = parent[u];
        }
        return u;
    }
    
    bool unite(int u, int v) {
        u = find(u); v = find(v);
        if (u == v) {
            return false;
        } 
        if (rank[u] < rank[v]) {
            std::swap(u, v);
        }
        parent[v] = u;
        rank[u] += rank[v];
        return true;
    }
};

struct Edge {
    double length;
    int u;
    int v;
    
    bool operator<(const Edge& other) const {
        return length < other.length;
    }
    
    bool operator==(const Edge& other) const {
        return length == other.length && ((u == other.u && v == other.v) || (u == other.v && v == other.u));
    }
};

int main() {   
    int n;
    std::cin >> n;
    std::vector<Point> points;
    
    for (int i = 0; i < n; ++i) {
        long long x, y;
        std::cin >> x >> y;
        points.emplace_back(x, y, i + 1);
    }
    auto edges = delaunayEdges(points);
    
    std::vector<Edge> kruskalEdges;
    for (std::pair<int, int>& edge : edges) {
        int u = edge.first - 1;
        int v = edge.second - 1;
        double dx = points[u].x - points[v].x;
        double dy = points[u].y - points[v].y;
        double len = sqrt(dx * dx + dy * dy);
        kruskalEdges.push_back({len, u, v});
    }
    
    sort(kruskalEdges.begin(), kruskalEdges.end());
    
    DSU dsu(n);
    double res = 0.0;
    std::vector<std::pair<int, int>> mstEdges;
    
    for (Edge& e : kruskalEdges) {
        if (dsu.unite(e.u, e.v)) {
            res += e.length;
            mstEdges.emplace_back(e.u + 1, e.v + 1);
        }
    }
    
    std::cout.precision(15);
    std::cout << std::fixed << res << '\n';
    for (std::pair<int, int>& e : mstEdges) {
        std::cout << e.first << " " << e.second << '\n';
    }
    
    return 0;
}