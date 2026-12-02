#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>

class Solution {
    vector<int> parent;

    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]); // Path compression
    }

    void unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            parent[root_i] = root_j;
        }
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();
        parent.resize(n);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }

        // Step 1: Union connected indices
        for (const auto& pair : pairs) {
            unite(pair[0], pair[1]);
        }

        // Step 2: Group characters by their component root
        unordered_map<int, vector<char>> component_chars;
        for (int i = 0; i < n; ++i) {
            int root = find(i);
            component_chars[root].push_back(s[i]);
        }

        // Step 3: Sort characters within each component in descending order
        // (so we can easily pop from the back)
        for (auto& [root, chars] : component_chars) {
            sort(chars.rbegin(), chars.rend());
        }
        string result = s;
        for (int i = 0; i < n; ++i) {
            int root = find(i);
            result[i] = component_chars[root].back();
            component_chars[root].pop_back();
        }

        return result;
    }
};
