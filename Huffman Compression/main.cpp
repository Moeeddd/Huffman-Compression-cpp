#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <fstream>
using namespace std;

struct Node {
    int freq;
    char ch;
    Node* left;
    Node* right;

    Node(int f, char _ch, Node* _r = nullptr, Node* _l = nullptr) {
        freq = f;
        ch = _ch;
        right = _r;
        left = _l;
    }

    bool operator()(Node* n1, Node* n2) {
        return n1->freq > n2->freq;
    }
};

struct comp {
    bool operator()(Node* n1, Node* n2) {
        return n1->freq > n2->freq;
    }
};

void readFromFile(string fileName, vector<int>& freq) {
    ifstream rdr(fileName);
    if (!rdr.is_open()) return;
    string line;
    while (getline(rdr, line)) {
        for (char ch : line) {
            if (isalpha(ch)) {
                ch = tolower(ch);
                int idx = ch - 'a';
                freq[idx]++;
            }
        }
    }
}

vector<string> result(26);
void preOrder(Node* root, string temp) {
    if (!root) return;
    if (!root->left && !root->right && root->ch != '$') {
        int idx = root->ch - 'a';
        result[idx] = temp;
        return;
    }
    preOrder(root->left, temp + "0");
    preOrder(root->right, temp + "1");
}

int main() {
    vector<int> freq(26, 0);
    readFromFile("myFile.txt", freq);

    priority_queue<Node*, vector<Node*>, comp> pq;
    for (int i = 0; i < freq.size(); i++) {
        if (freq[i] > 0) {
            char ch = i + 'a';
            auto y = new Node(freq[i], ch);
            pq.push(y);
        }
    }

    while (pq.size() > 1) {
        auto first = pq.top(); pq.pop();
        auto second = pq.top(); pq.pop();
        int newFreq = first->freq + second->freq;
        Node* p = new Node(newFreq, '$', first, second);
        pq.push(p);
    }

    Node* root = pq.top();
    preOrder(root, "");

    ifstream rdr("myFile.txt");
    string bits = "";
    string line;
    while (getline(rdr, line)) {
        for (char ch : line) {
            if (isalpha(ch)) {
                ch = tolower(ch);
                int idx = ch - 'a';
                bits += result[idx];
                bits += " ";
            }
        }
    }
    rdr.close();

    ofstream fout("FinalFile.bin");
    for (char bit : bits) {
        fout << bit;
    }
    fout.close();

    return 0;
}
