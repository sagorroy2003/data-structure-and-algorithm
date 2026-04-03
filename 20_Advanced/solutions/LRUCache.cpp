/*
 * PROBLEM   : LRU Cache
 * PLATFORM  : LeetCode
 * LINK      : https://leetcode.com/problems/lru-cache/
 * DIFFICULTY: Medium
 * PATTERN   : Hash Map + Doubly Linked List
 * TARGET    : 25 minutes
 */

#include <bits/stdc++.h>
using namespace std;

/*
 * APPROACH 1: Brute force concept
 * Keep list/vector of usage order and linearly search on get/put.
 * Time: O(n) per operation
 * Space: O(capacity)
 *
 * Too slow. We need O(1) average for get and put.
 */

class LRUCache {
private:
    int cap;
    list<pair<int, int>> dq;  // front = most recently used
    unordered_map<int, list<pair<int, int>>::iterator> pos;

    void touch(list<pair<int, int>>::iterator it) {
        int k = it->first;
        int v = it->second;
        dq.erase(it);
        dq.push_front({k, v});
        pos[k] = dq.begin();
    }

public:
    LRUCache(int capacity) : cap(capacity) {}

    int get(int key) {
        auto it = pos.find(key);
        if (it == pos.end()) return -1;
        touch(it->second);
        return dq.front().second;
    }

    void put(int key, int value) {
        auto it = pos.find(key);
        if (it != pos.end()) {
            it->second->second = value;
            touch(it->second);
            return;
        }

        if ((int)dq.size() == cap) {
            auto [oldKey, oldVal] = dq.back();
            (void)oldVal;
            pos.erase(oldKey);
            dq.pop_back();
        }

        dq.push_front({key, value});
        pos[key] = dq.begin();
    }
};

int main() {
    LRUCache cache(2);

    cache.put(1, 1);
    cache.put(2, 2);
    cout << "get(1): " << cache.get(1) << " (expected 1)\n";

    cache.put(3, 3);  // evicts key 2
    cout << "get(2): " << cache.get(2) << " (expected -1)\n";

    cache.put(4, 4);  // evicts key 1
    cout << "get(1): " << cache.get(1) << " (expected -1)\n";
    cout << "get(3): " << cache.get(3) << " (expected 3)\n";
    cout << "get(4): " << cache.get(4) << " (expected 4)\n";

    return 0;
}

/*
 * WALKTHROUGH
 * cap=2
 * put(1,1) => [1]
 * put(2,2) => [2,1]
 * get(1)   => [1,2], return 1
 * put(3,3) => evict 2, [3,1]
 * put(4,4) => evict 1, [4,3]
 *
 * FAILURE ANALYSIS
 * 1. Forgetting to move accessed key to front on get
 * 2. Not removing map entry when evicting from list
 * 3. Using vector/list without iterator map causes O(n)
 */
