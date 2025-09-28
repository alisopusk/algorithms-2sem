#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>

int main() {
    long long h, a, b, c;
    std::cin >> h >> a >> b >> c;
    long long minJump = std::min({a, b, c});
    std::vector<long long> dist(minJump, LLONG_MAX);  
    dist[1 % minJump] = 1; 

    std::queue<std::pair<long long, long long>> queue;
    queue.push({1, 1 % minJump});
    while (!queue.empty()) {
        std::pair<long long, long long> curr = queue.front();
        queue.pop();
        long long height = curr.first;
        long long rem = curr.second;
        
        std::vector<long long> jumps = {a, b, c};
        for (long long jump : jumps) {
            long long newHeight = height + jump;
            if (newHeight <= h) {
                long long newRem = newHeight % minJump;
                if (newHeight < dist[newRem]) { 
                    dist[newRem] = newHeight;
                    queue.push({newHeight, newRem});
                }
            }
        }
    }

    long long res = 0;
    for (long long i = 0; i < minJump; ++i) {
        if (dist[i] != LLONG_MAX) {
            res += (h - dist[i]) / minJump + 1;
        }
    }
    std::cout << res;

    return 0;
}