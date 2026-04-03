/*
 * PROBLEM   : Word Search II
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/word-search-ii/
 * DIFFICULTY: Hard
 * PATTERN   : Trie + Backtracking DFS
 * TARGET    : 42 minutes
 */

#include <bits/stdc++.h>
using namespace std;

struct TrieNode {
    TrieNode* child[26];
    string word;

    TrieNode() : word("") {
        for (int i = 0; i < 26; i++) child[i] = nullptr;
    }
};

class Solution {
private:
    TrieNode* root;
    vector<string> ans;
    int rows, cols;

    void insertWord(const string& w) {
        TrieNode* cur = root;
        for (char c : w) {
            int idx = c - 'a';
            if (!cur->child[idx]) cur->child[idx] = new TrieNode();
            cur = cur->child[idx];
        }
        cur->word = w;
    }

    void dfs(vector<vector<char>>& board, int r, int c, TrieNode* node) {
        char ch = board[r][c];
        if (ch == '#') return;

        TrieNode* next = node->child[ch - 'a'];
        if (!next) return;

        if (!next->word.empty()) {
            ans.push_back(next->word);
            next->word.clear();
        }

        board[r][c] = '#';

        if (r > 0) dfs(board, r - 1, c, next);
        if (c > 0) dfs(board, r, c - 1, next);
        if (r + 1 < rows) dfs(board, r + 1, c, next);
        if (c + 1 < cols) dfs(board, r, c + 1, next);

        board[r][c] = ch;
    }

public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        root = new TrieNode();
        ans.clear();

        for (const string& w : words) insertWord(w);

        rows = (int)board.size();
        cols = (int)board[0].size();

        for (int r = 0; r < rows; r++) {
            for (int c = 0; c < cols; c++) {
                dfs(board, r, c, root);
            }
        }

        return ans;
    }
};

int main() {
    Solution sol;

    vector<vector<char>> board1 = {
        {'o', 'a', 'a', 'n'},
        {'e', 't', 'a', 'e'},
        {'i', 'h', 'k', 'r'},
        {'i', 'f', 'l', 'v'}
    };
    vector<string> words1 = {"oath", "pea", "eat", "rain"};
    auto r1 = sol.findWords(board1, words1);
    sort(r1.begin(), r1.end());
    cout << "Test 1: ";
    for (auto& s : r1) cout << s << " ";
    cout << "(expected eat oath)\n";

    vector<vector<char>> board2 = {
        {'a', 'b'},
        {'c', 'd'}
    };
    vector<string> words2 = {"abcb", "abcd", "acdb"};
    auto r2 = sol.findWords(board2, words2);
    sort(r2.begin(), r2.end());
    cout << "Test 2: ";
    for (auto& s : r2) cout << s << " ";
    cout << "(expected acdb)\n";

    return 0;
}

/*
 * WALKTHROUGH
 * Build trie with all words.
 * Start DFS from each board cell.
 * Prune path immediately if current char not in trie child.
 * When trie node has non-empty word, record and clear to avoid duplicates.
 *
 * FAILURE ANALYSIS
 * 1. Not marking visited cells -> illegal reuse in one path
 * 2. No trie pruning -> exponential blow-up
 * 3. Returning duplicates if found word isn't cleared
 */
