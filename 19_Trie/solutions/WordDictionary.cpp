/*
 * PROBLEM   : Design Add and Search Words Data Structure
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/design-add-and-search-words-data-structure/
 * DIFFICULTY: Medium
 * PATTERN   : Trie + DFS Wildcard
 * TARGET    : 24 minutes
 */

#include <bits/stdc++.h>
using namespace std;

struct Node {
    Node* child[26];
    bool isEnd;

    Node() : isEnd(false) {
        for (int i = 0; i < 26; i++) child[i] = nullptr;
    }
};

class WordDictionary {
private:
    Node* root;

    bool dfs(const string& word, int pos, Node* node) {
        if (!node) return false;
        if (pos == (int)word.size()) return node->isEnd;

        char c = word[pos];
        if (c == '.') {
            for (int i = 0; i < 26; i++) {
                if (node->child[i] && dfs(word, pos + 1, node->child[i])) {
                    return true;
                }
            }
            return false;
        }

        return dfs(word, pos + 1, node->child[c - 'a']);
    }

public:
    WordDictionary() {
        root = new Node();
    }

    void addWord(string word) {
        Node* cur = root;
        for (char c : word) {
            int idx = c - 'a';
            if (!cur->child[idx]) cur->child[idx] = new Node();
            cur = cur->child[idx];
        }
        cur->isEnd = true;
    }

    bool search(string word) {
        return dfs(word, 0, root);
    }
};

int main() {
    WordDictionary dict;

    dict.addWord("bad");
    dict.addWord("dad");
    dict.addWord("mad");

    cout << "search(pad): " << dict.search("pad") << " (expected 0)\n";
    cout << "search(bad): " << dict.search("bad") << " (expected 1)\n";
    cout << "search(.ad): " << dict.search(".ad") << " (expected 1)\n";
    cout << "search(b..): " << dict.search("b..") << " (expected 1)\n";

    dict.addWord("bat");
    cout << "search(ba.): " << dict.search("ba.") << " (expected 1)\n";
    cout << "search(..t): " << dict.search("..t") << " (expected 1)\n";

    return 0;
}

/*
 * WALKTHROUGH
 * search(".ad"):
 * '.' branches to b/d/m children, then follows 'a','d' path.
 * Any branch reaching isEnd at pos==len returns true.
 *
 * FAILURE ANALYSIS
 * 1. Not branching all children for '.'
 * 2. Returning true at prefix instead of full length
 * 3. Missing null checks in DFS recursion
 */
