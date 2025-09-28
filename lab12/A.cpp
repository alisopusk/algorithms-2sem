#include <vector>
#include <iostream>

void insert(std::vector<std::pair<int, int>>& hashTable, int key) {
    int size = hashTable.size();
    int ind = key % size;
    while (hashTable[ind].first != -1 && hashTable[ind].first != key) {
        ind = (ind + 1) % size;
    }
    if (hashTable[ind].first == -1) {
        hashTable[ind] = {key, 1};
    }
    else {
        hashTable[ind].second++;
    }
}

std::pair<int, int> findMax(std::vector<std::pair<int, int>>& hashTable) {
    int maxCount = 0;
    int maxKey = -1;
    for (std::pair<int, int>& element : hashTable) {
        if (element.first != -1 && element.second > maxCount) {
            maxKey = element.first;
            maxCount = element.second;
        }
    }
    return {maxKey, maxCount};
}

void remove(std::vector<std::pair<int, int>>& hashTable, int key) {
    for (std::pair<int, int>& element : hashTable) {
        if (element.first == key) {
            element = {-1, 0};
        }
    }
}

int main() {
    int n;
    std::cin >> n;
    std::vector<std::pair<int, int>> hashX(2 * n, {-1, 0});
    std::vector<std::pair<int, int>> hashY(2 * n, {-1, 0});
    for (int i = 0; i < n; ++i) {
        int x, y;
        std::cin >> x >> y;
        insert(hashX, x);
        insert(hashY,  y);
    }

    int res = 0;
    for (int i = 0; i < 3; ++i) {
        std::pair<int, int> maxX = findMax(hashX);
        std::pair<int, int> maxY = findMax(hashY);
        if (maxX.second > maxY.second) {
            res += maxX.second;
            remove(hashY,   maxX.first);
            remove(hashX, maxX.first);
        }
        else {
            res += maxY.second;
            remove(hashX, maxY.first);
            remove(hashY, maxY.first);
        }
    }
    
    if (res >= n ) {
        std::cout << "YES";
    }
    else {
        std::cout << "NO";
    }
}