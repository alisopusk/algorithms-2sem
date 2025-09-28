#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string s;
    std::cin >> s;
    int n = s.size();
    std::vector<int> p(n);
    p[0] = 0;

    for(int i = 1; i < n; ++i) {
        int j = p[i - 1];
        while(j > 0 && s[i] != s[j]) {
            j = p[j - 1];
        }
        if (s[i] == s[j]) {
            j++;
        }
        p[i] = j;
    }

    std::vector<int> count(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        int prev = p[i - 1];
        if (prev > 0) {
            count[i] = count[prev] + 1;
        }
        else {
            count[i] = 0;
        }
    }

    int maxLen = 0;
    int currMax = -1;
    for (int i = 1; i <= n; ++i) {
        if (count[i] > currMax) {
            maxLen = i;
            currMax = count[i];
        }
    }
    std::cout << s.substr(0, maxLen) << '\n';

    return 0;
}