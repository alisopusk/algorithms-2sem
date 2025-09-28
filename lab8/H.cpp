#include <iostream>
#include <vector>
#include <stack>

int getNum(const std::string& str, int& ind) {
    int res = 0;
    while (ind < str.size() && (str[ind] < '0' || str[ind] > '9')) {
        ind++;
    }
    while (ind < str.size() && str[ind] >= '0' && str[ind] <= '9') {
        res = res * 10 + (str[ind] - '0');
        ind++;
    }
    return res;
}

void dfs(int vertex, std::vector<std::vector<int>>& adjList, std::stack<int>& stack, bool* visited) {
    visited[vertex] = true;
    for (int i : adjList[vertex]) {
        if (!visited[i]) {
            dfs(i, adjList, stack, visited);
        }  
    }
    stack.push(vertex);
}

void dfsRev(int vertex, std::vector<std::vector<int>>& adjRevList, std::stack<int>& stack, bool* visited, int* components, int compId) {
    visited[vertex] = true;
    components[vertex] = compId;
    for (int i : adjRevList[vertex]) {
        if (!visited[i]) {
            dfsRev(i, adjRevList, stack, visited, components, compId);
        }
    }
    stack.push(vertex);
}

int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<std::vector<int>> adjList(2 * n + 1);
    std::vector<std::vector<int>> adjRevList(2 * n + 1);

    for (int i = 0; i < k; ++i) {
        std::string str;
        std::cin >> str;
        int pos = 0;

        if (str[0] == '!') {
            pos++; 
            int a = getNum(str, pos); 
            adjList[a].push_back(a + n);
            adjRevList[a + n].push_back(a);
        }
        else {
            int a = getNum(str, pos);
            std::string sign;
            int b;
            std::cin >> sign >> b;

            if (sign == "||") {
                adjList[a + n].push_back(b);
                adjList[b + n].push_back(a);
                adjRevList[a].push_back(b + n);
                adjRevList[b].push_back(a + n);
            }
            else if (sign == "^") {
                adjList[a].push_back(b + n);
                adjList[b].push_back(a + n);
                adjList[a + n].push_back(b);
                adjList[b + n].push_back(a);
                adjRevList[a].push_back(b + n);
                adjRevList[b].push_back(a + n);
                adjRevList[a + n].push_back(b);
                adjRevList[b + n].push_back(a);                
            }
            else if (sign == "&") {
                adjList[b].push_back(a);
                adjList[a].push_back(b);
                adjList[a + n].push_back(b);
                adjList[b + n].push_back(a);
                adjList[a + n].push_back(b + n);
                adjList[b + n].push_back(a + n);
                adjRevList[b].push_back(a);
                adjRevList[a].push_back(b);
                adjRevList[a].push_back(b + n);
                adjRevList[b].push_back(a + n);
                adjRevList[a + n].push_back(b + n);
                adjRevList[b + n].push_back(a + n);
            }
            else if (sign == "->") {
                adjList[a].push_back(b);
                adjList[b + n].push_back(a + n);
                adjRevList[b].push_back(a);
                adjRevList[a + n].push_back(b + n);
            }
        }
    }
    
    bool* visited = new bool[2 * n + 1];
    for (int i = 0; i < 2 * n + 1; ++i) {
        visited[i] = false;
    }
    
    std::stack<int> stack;
    for (int i = 1; i <= 2 * n; ++i) {
        if (!visited[i]) {
            dfs(i, adjList, stack, visited);
        }
    }
    
    for (int i = 0; i < 2 * n + 1; ++i) {
        visited[i] = false;
    }

    int* components = new int[2 * n + 1]; 
    int compId = 0; 
    while (!stack.empty()) {
        int vertex = stack.top();
        stack.pop();
        if (!visited[vertex]) {
            dfsRev(vertex, adjRevList, stack, visited, components, compId);
            compId++;
        }   
    }

    for (int i = 1; i <= n; ++i) {
        if (components[i] == components[i + n]) {
            std::cout << "NO";
            return 0;
        }
    }
    std::cout << "YES";

    delete[] visited;
    delete[] components;

    return 0;
}