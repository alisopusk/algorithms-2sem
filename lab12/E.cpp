#include <iostream>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> s(n);
    for (int i = 0; i < n; ++i) {
        std::cin >> s[i];
    }
    
    int count = 0;
    std::vector<int> res(n * 2, 0);
    for (int i = 0; i < n; ++i) {
        int delt = s[i] - i + n;
        count += res[delt];
        res[delt]++;
    }
    std::cout << count;

    return 0;
}