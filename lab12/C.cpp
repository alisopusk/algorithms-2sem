#include <iostream>
#include <vector>

std::vector<int> hashTable;

int hashFunc(int x, int tableSize) {
    return x % tableSize;
}

void insert(int x, int tableSize) {
    int ind = hashFunc(x, tableSize);
    while (hashTable[ind] != -1 && hashTable[ind] != x) {
        ind = (ind + 1) % tableSize;
    }
    if (hashTable[ind] == -1) {
        hashTable[ind] = x;
    }
}

bool contain(int x, int tableSize) {
    int ind = hashFunc(x, tableSize);
    while (hashTable[ind] != -1) {
        if (hashTable[ind] == x) {
            return true;
        }
        ind = (ind + 1) % tableSize;
    }
    return false;
}

int main() {
    int n;
    std::cin >> n;
    hashTable.resize(n * 2, -1);
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        insert(x, 2 * n);
    }
    
    bool res = true;
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        if (!contain(x, n * 2)) {
            res = false;
            break;
        }
    }
    
    if (res == true) {
        std::cout << "YES";
    }
    else {
        std::cout << "NO";
    }
    
    return 0;
}