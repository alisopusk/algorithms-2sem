#include <iostream>
#include <vector>

struct Student {
    int isu;
    int points;
};

std::vector<std::vector<Student>> hashTable;

int hashFunc(int group, int tableSize) {
    return group % tableSize;
}

void insert(int isu, int points, int group, int tableSize) {
    int hash = hashFunc(group, tableSize);
    for (Student& st :hashTable[hash]) {
        if (st.isu == isu) {
            st.points = points;
            return;
        }
    }
    hashTable[hash].push_back({isu, points});
}

bool find(int isu, int group, int tableSize) {
    int hash = hashFunc(group, tableSize);
    for (Student &st : hashTable[hash]) {
        if (st.isu == isu) {
            return true;
        }
    }
    return false;
}

void remove(int isu, int group, int tableSize) {
    int hash = hashFunc(group, tableSize);
    for (int i = 0; i < hashTable[hash].size(); ++i) {
        if (hashTable[hash][i].isu == isu) {
            hashTable[hash][i] = hashTable[hash].back();
            hashTable[hash].pop_back();
            break;
        }
    }
}

int mid(int group, int tableSize) {
    int hash = hashFunc(group, tableSize);
    int count = 0;
    int totalPoints = 0;
    for (Student& st : hashTable[hash]) {
        count++;
        totalPoints += st.points;
    }
    return totalPoints/count;
}

int maximum(int group, int tableSize) {
    int hash = hashFunc(group, tableSize);
    int maxPoints = 0;
    for (Student& st: hashTable[hash]) {
        maxPoints = std::max(maxPoints, st.points);
    }
    return maxPoints;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);
    std::cout.tie(0);

    int m, q;
    std::cin >> m >> q;
    hashTable.resize(m);

    for (int i = 0; i < q; ++i) {
        char c;
        int group;
        std::cin >> c >> group;

        if (c == '+') {
            int isu, points;
            std::cin >> isu >> points;
            insert(isu, points, group, m);
        }
        else if (c == '-') {
            int isu;
            std::cin >> isu;
            remove(isu, group, m);
        }
        else if (c == 'a') {
            std::cout << mid(group, m) << '\n';
        }
        else if (c == 'm') {
            std::cout << maximum(group, m) << '\n';
        }
    }

    return 0;
}