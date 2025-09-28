#include <iostream>
#include <vector>

struct Node {
    int lenght;
    Node* suffixLink;
    Node* transitions[26];
    Node(int len, Node* link) : lenght(len), suffixLink(link) {
        for (int i = 0; i < 26; ++i) {
            transitions[i] = nullptr;
        }
    }
};

std::vector<int> countPalindr(std::string s) {
    Node* rootNech = new Node(-1, nullptr);
    rootNech->suffixLink = rootNech;
    Node* rootCh = new Node(0, rootNech);
    Node* curr = rootCh;
    int count = 2;
    std::vector<int> res;
    std::vector<char> currPref;

    for(char c : s) {
        currPref.push_back(c);
        int ind = currPref.size() - 1;
        Node* currNode = curr;

        while(true) {
            int currLength = currNode->lenght;
            if(currLength != -1 && (ind-currLength-1 < 0 || currPref[ind-currLength - 1] != c)) {
                currNode = currNode->suffixLink;
                continue;
            }

            int charInd = c - 'a';
            if(currNode->transitions[charInd] != nullptr) {
                curr = currNode->transitions[charInd];
                break;
            }

            Node* newNode = new Node(currLength + 2, nullptr);
            count++;
            currNode->transitions[charInd] = newNode;
            if(newNode->lenght == 1) {
                newNode->suffixLink = rootCh;
            }
            else {
                Node* temp = currNode->suffixLink;
                while (true) {
                    int tempLength = temp->lenght;
                    if(tempLength == -1) {
                        if(temp->transitions[charInd] != nullptr) {
                            newNode->suffixLink = temp->transitions[charInd];
                        }
                        else {
                            newNode->suffixLink = rootCh;
                        }
                        break;
                    }
                    else {
                        int pos = ind - tempLength- 1;
                        if (pos >= 0 && currPref[pos] == c) {
                            if(temp->transitions[charInd] != nullptr) {
                                newNode->suffixLink = temp->transitions[charInd];
                                break;
                            }
                            else {
                                temp = temp->suffixLink;
                            }
                        }
                        else {
                            temp = temp->suffixLink;
                        }    
                    }
                } 
            }
            curr = newNode;
            break;
        }
        res.push_back(count - 2);
    }
    return res;
}

int main() {
    std::string s;
    std::cin >> s;
    std::vector<int> res = countPalindr(s);
    for(int el : res) {
        std::cout << el << '\n';
    }

    return 0;
}