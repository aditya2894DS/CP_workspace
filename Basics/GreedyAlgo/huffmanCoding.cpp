/* Problem: Huffman coding

Given a string, give each character a binary code so that the encoded string is
as short as possible and no code is a prefix of another.

Input (input.txt): one word
aaaabbc

Output (output.txt): each character with its code, then the total number of bits
a 1
b 01
c 00
Total bits: 10

Why: 4*1 + 2*2 + 1*2 = 10 bits, compared with 14 for a fixed 2-bit code. */

#include <bits/stdc++.h>
using namespace std;

struct Node
{
    char ch; // only meaningful for leaves
    int freq;
    Node *left, *right;
};

struct HigherFreq
{
    // priority_queue is a max-heap, so "greater" puts the smallest frequency on top
    bool operator()(const Node *a, const Node *b) const { return a->freq > b->freq; }
};

// Left edge = 0, right edge = 1. The path from the root to a leaf is its code.
void buildCodes(Node *node, string code, map<char, string> &codes)
{
    if (!node->left && !node->right)
    {
        codes[node->ch] = code.empty() ? "0" : code; // only one distinct character
        return;
    }
    buildCodes(node->left, code + "0", codes);
    buildCodes(node->right, code + "1", codes);
}

void freeTree(Node *node)
{
    if (!node)
        return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}

int main()
{
    string s;
    cin >> s;
    if (s.empty())
        return 0;

    map<char, int> freq;
    for (char c : s)
        freq[c]++;

    priority_queue<Node *, vector<Node *>, HigherFreq> pq;
    for (auto &p : freq)
        pq.push(new Node{p.first, p.second, nullptr, nullptr});

    // Greedy rule: merge the two least frequent nodes, so rare characters end up deepest
    while (pq.size() > 1)
    {
        Node *a = pq.top();
        pq.pop();
        Node *b = pq.top();
        pq.pop();
        pq.push(new Node{'\0', a->freq + b->freq, a, b});
    }

    Node *root = pq.top();
    map<char, string> codes;
    buildCodes(root, "", codes);

    int bits = 0;
    for (auto &p : codes)
    {
        cout << p.first << " " << p.second << endl;
        bits += freq[p.first] * p.second.size();
    }
    cout << "Total bits: " << bits << endl;

    freeTree(root);
    return 0;
}
