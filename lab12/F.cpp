#include <iostream>
#include <vector>
#include <string>

const int tableSize = 3000001;

struct Info {
    std::string key;
    int count;
    Info() : key(""), count(0) {}
};

std::vector<Info> hashTable(tableSize);

int hash1(std::string& key) {
    int hash = 0;
    for (char c : key) {
        hash = (hash * 653 + c) % tableSize;
    }
    return hash;
}

int hash2(std::string& key) {
    int hash = 0;
    for (char c : key) {
        hash = (hash * 997 + c) % tableSize;
    }
    return hash;
}

void insert(std::string& key) {
    std::string curr = key;
    int pos1 = hash1(curr);
    if (hashTable[pos1].key == curr) {
        hashTable[pos1].count++;
        return;
    }
    if (hashTable[pos1].key.empty()) {
        hashTable[pos1].key = curr;
        hashTable[pos1].count = 1;
        return;
    }

    int cnt = hashTable[pos1].count;
    int pos2 = hash2(curr);
    if (hashTable[pos2].key == curr) {
        hashTable[pos2].count += cnt;
        return;
    }
    if (hashTable[pos2].key.empty()) {
        hashTable[pos2].key = curr;
        hashTable[pos2].count = cnt;
        return;
    }
    swap(curr, hashTable[pos2].key);
    cnt = hashTable[pos2].count;
    hashTable[pos2].count = 1;
}

int getCount(std::string& key) {
    int pos1 = hash1(key);
    if (hashTable[pos1].key == key) {
        return hashTable[pos1].count;
    }
    int pos2 = hash2(key);
    if (hashTable[pos2].key == key) {
        return hashTable[pos2].count;
    }

    return 0;
}

int main() {
    int n;
    std::cin >> n;
    std::vector<std::vector<std::string>> students(3, std::vector<std::string>(n));
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < n; ++j) {
            std::cin >> students[i][j];
            insert(students[i][j]);
        }
    }

    std::vector<int> scores(3, 0);
    for (int i = 0; i < 3; ++i) {
        for (std::string& s : students[i]) {
            int cnt = getCount(s);
            if (cnt == 1) {
                scores[i] += 3;
            }
            else if (cnt == 2) {
                scores[i] += 1;
            }
        }
    }
    std::cout << scores[0] << " " << scores[1] << " " << scores[2];

    return 0;
}