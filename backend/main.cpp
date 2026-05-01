#include<bits/stdc++.h>
using namespace std;

class TrieNode {
    public:
        TrieNode *children[5];
        bool isEnd;
    
    TrieNode() {
        for (int i = 0; i < 5; i++)
            children[i] = nullptr;
        isEnd = false;
    }
};

class GenomeTrie
{
public:
    TrieNode *root;
    GenomeTrie() { root = new TrieNode(); }

    void insert(const string &s)
    {
        TrieNode *node = root;
        for (char c : s)
        {
            switch (c)
            {
            case 'A':
                if (!node->children[0])
                    node->children[0] = new TrieNode();
                node = node->children[0];
                break;
            case 'T':
                if (!node->children[1])
                    node->children[1] = new TrieNode();
                node = node->children[1];
                break;
            case 'G':
                if (!node->children[2])
                    node->children[2] = new TrieNode();
                node = node->children[2];
                break;
            case 'C':
                if (!node->children[3])
                    node->children[3] = new TrieNode();
                node = node->children[3];
                break;
            case 'U':
                if (!node->children[4])
                    node->children[4] = new TrieNode();
                node = node->children[4];
                break;
            
            default:
                break;
            }
        }
        node->isEnd = true;
    }

    bool search(const string &s)
    {

        TrieNode *node = root;
        for (char c : s)
        {
            switch (c)
            {
            case 'A':
                if (!node->children[0])
                    return false;
                node = node->children[0];
                break;
            case 'T':
                if (!node->children[1])
                    return false;
                node = node->children[1];
                break;
            case 'G':
                if (!node->children[2])
                    return false;
                node = node->children[2];
                break;
            case 'C':
                if (!node->children[3])
                    return false;
                node = node->children[3];
                break;
            case 'U':
                if (!node->children[4])
                    return false;
                node = node->children[4];
                break;
            default:
                return false;
            }
        }
        return true;
    }

};

int main() {
    GenomeTrie trie;
    trie.insert("ATGC");
    trie.insert("ATGU");

    cout << trie.search("ATGC") << endl; // Output: 1 (true)
    cout << trie.search("ATGU") << endl; // Output: 1 (true)
    cout << trie.search("ATG") << endl;  // Output: 1 (true)
    cout << trie.search("ATGA") << endl; // Output: 0 (false)
    return 0;
}   