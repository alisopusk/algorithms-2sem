#include <iostream>
#include <vector>

const long long p1 = 911382629;     
const long long p2 = 3571428571;     
const long long mod1 = 1000000007;   
const long long mod2 = 1000000009;  

struct DoubleHash {
    long long h1, h2;
};

std::vector<std::pair<long long, long long>> calcPowers(int maxC) {
    std::vector<std::pair<long long, long long>> powP(maxC + 1, {1, 1});
    for (int c = 1; c <= maxC; ++c) {
        powP[c].first = (powP[c - 1].first * p1) % mod1;
        powP[c].second = (powP[c - 1].second * p2) % mod2;
    }
    return powP;
}

std::vector<DoubleHash> getHashes(std::vector<int>& word, int k, std::vector<std::pair<long long, long long>>& powP) {
    std::vector<DoubleHash> hashes;
    if (k == 0 || k > word.size()) {
        return hashes;
    }

    DoubleHash currHash = {0, 0};
    for (int i = 0; i < k; ++i) {
        currHash.h1 = (currHash.h1 + powP[word[i]].first) % mod1;
        currHash.h2 = (currHash.h2 + powP[word[i]].second) % mod2;
    }
    hashes.push_back(currHash);

    for (int i = k; i < word.size(); ++i) {
        currHash.h1 = (currHash.h1 - powP[word[i - k]].first + mod1) % mod1;
        currHash.h1 = (currHash.h1 + powP[word[i]].first) % mod1;
        currHash.h2 = (currHash.h2 - powP[word[i - k]].second + mod2) % mod2;
        currHash.h2 = (currHash.h2 + powP[word[i]].second) % mod2;
        hashes.push_back(currHash);
    }
    return hashes;
}

void quickSort(std::vector<DoubleHash>& arr, int left, int right) {
    if (left >= right) {
        return;
    }

    long long pivot = arr[(left + right) / 2].h1; 
    int i = left, j = right;
    while (i <= j) {
        while (arr[i].h1 < pivot) {
            i++;
        }
        while (arr[j].h1 > pivot) {
            j--;
        }
        if (i <= j) {
            std::swap(arr[i], arr[j]);
            i++;
            j--;
        }
    }
    quickSort(arr, left, j);
    quickSort(arr, i, right);
}

bool binarySearch(std::vector<DoubleHash>& arr, const DoubleHash& target) {
    int left = 0;
    int right = arr.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid].h1 == target.h1 && arr[mid].h2 == target.h2) {
            return true;
        } 
        else if (arr[mid].h1 < target.h1 || (arr[mid].h1 == target.h1 && arr[mid].h2 < target.h2)) {
            left = mid + 1;
        } 
        else {
            right = mid - 1;
        }
    }
    return false;
}

int main() {
    int n;
    std::cin >> n;
    std::vector<int> first(n);
    for (int& num : first) {
        std::cin >> num;
    }

    int m;
    std::cin >> m;
    std::vector<int> second(m);
    for (int& num : second) {
        std::cin >> num;
    }
    
    int maxC = 0;
    for (int c : first) {
        maxC = std::max(maxC, c);
    }
    for (int c : second) {
        maxC = std::max(maxC, c);
    }
    std::vector<std::pair<long long, long long>> powP = calcPowers(maxC);
    
    for (int k = std::min(n, m); k >= 1; --k) {   
        std::vector<DoubleHash> firstHashes = getHashes(first, k, powP);
        if (firstHashes.size() > 1) {
            quickSort(firstHashes, 0, firstHashes.size() - 1);
        }
        std::vector<DoubleHash> secondHashes = getHashes(second, k, powP);
        for (DoubleHash& h : secondHashes) {
            if (binarySearch(firstHashes, h)) {
                std::cout << k << '\n';

                return 0;
            }
        }
    }
    std::cout << 0 << '\n';

    return 0;
}