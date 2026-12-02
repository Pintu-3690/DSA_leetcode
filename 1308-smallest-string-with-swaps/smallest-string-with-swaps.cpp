class Solution {
    vector<int> parent;

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); 
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX != rootY) {
            parent[rootY] = rootX;
        }
    }

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);

        for (const auto& p : pairs) {
            unite(p[0], p[1]);
        }

        unordered_map<int, vector<int>> compIndices;
        unordered_map<int, vector<char>> compChars;
        for (int i = 0; i < n; ++i) {
            int root = find(i);
            compIndices[root].push_back(i);
            compChars[root].push_back(s[i]);
        }

        for (auto& [root, indices] : compIndices) {
            auto& chars = compChars[root];
            sort(chars.begin(), chars.end());
            for (int i = 0; i < indices.size(); ++i) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};