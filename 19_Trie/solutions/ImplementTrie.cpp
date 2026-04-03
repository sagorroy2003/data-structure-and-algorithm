/*
 * PROBLEM   : Implement Trie (Prefix Tree)
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/implement-trie-prefix-tree/
 * DIFFICULTY: Easy
 * PATTERN   : Basic Trie Operations
 * TARGET    : 14 minutes
 */

#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    TrieNode* child[26];
    bool isEnd;

    TrieNode() : isEnd(false) {
        for (int i = 0; i < 26; i++) child[i] = nullptr;
    }
};

class Trie {
private:
    TrieNode* root;

public:
    Trie() {
        root = new TrieNode();
    }

    void insert(string word) {
        TrieNode* cur = root;
        for (char c : word) {
            int idx = c - 'a';
            if (!cur->child[idx]) {
                cur->child[idx] = new TrieNode();
            }
            cur = cur->child[idx];
        }
        cur->isEnd = true;
    }

    bool search(string word) {
        TrieNode* cur = root;
        for (char c : word) {
            int idx = c - 'a';
            if (!cur->child[idx]) return false;
            cur = cur->child[idx];
        }
        return cur->isEnd;
    }

    bool startsWith(string prefix) {
        TrieNode* cur = root;
        for (char c : prefix) {
            int idx = c - 'a';
            if (!cur->child[idx]) return false;
            cur = cur->child[idx];
        }
        return true;
    }
};

int main() {
    Trie trie;

    trie.insert("apple");
    cout << "search(apple): " << trie.search("apple") << " (expected 1)\n";
    cout << "search(app): " << trie.search("app") << " (expected 0)\n";
    cout << "startsWith(app): " << trie.startsWith("app") << " (expected 1)\n";

    trie.insert("app");
    cout << "search(app): " << trie.search("app") << " (expected 1)\n";

    trie.insert("apt");
    cout << "startsWith(ap): " << trie.startsWith("ap") << " (expected 1)\n";
    cout << "search(ap): " << trie.search("ap") << " (expected 0)\n";

    return 0;
}

/*
 * WALKTHROUGH
 * Insert apple:
 * root -> a -> p -> p -> l -> e (isEnd=true at e)
 * search(app) ends at second p but isEnd=false until app inserted.
 *
 * FAILURE ANALYSIS
 * 1. Returning true for search when only prefix exists
 * 2. Missing node allocation during insert
 * 3. Wrong index mapping for characters
 */
