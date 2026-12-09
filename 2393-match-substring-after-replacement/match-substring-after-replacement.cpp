class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool canReplace[128][128] = {false};
        for (const auto& m : mappings) {
            canReplace[static_cast<unsigned char>(m[0])][static_cast<unsigned char>(m[1])] = true;
        }

        int n = static_cast<int>(s.size());
        int m = static_cast<int>(sub.size());

        for (int i = 0; i <= n - m; ++i) {
            bool matched = true;
            for (int j = 0; j < m; ++j) {
                unsigned char from = static_cast<unsigned char>(sub[j]);
                unsigned char to = static_cast<unsigned char>(s[i + j]);
                if (from != to && !canReplace[from][to]) {
                    matched = false;
                    break;
                }
            }
            if (matched) {
                return true;
            }
        }

        return false;
    }
};