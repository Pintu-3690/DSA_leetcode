class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());
        if (n > m) {
            return false;
        }

        int j = 0;
        for (int i = 0; i < n && j < m; ++i) {
            while (j < m && t[j] != s[i]) {
                ++j;
            }
            if (j < m) {
                ++j;
            } else {
                break;
            }
        }
        bool alreadySubseq = true;
        j = 0;
        for (char c : s) {
            while (j < m && t[j] != c) {
                ++j;
            }
            if (j == m) {
                alreadySubseq = false;
                break;
            }
            ++j;
        }
        if (alreadySubseq) {
            return true;
        }

        vector<int> pref(n, m + 1);
        pref[0] = 0;
        int p = 0;
        for (int i = 1; i < n; ++i) {
            while (p < m && t[p] != s[i - 1]) {
                ++p;
            }
            if (p == m) {
                break;
            }
            pref[i] = p + 1;
            ++p;
        }

        vector<int> suff(n, -1);
        suff[n - 1] = m - 1;
        int q = m - 1;
        for (int i = n - 2; i >= 0; --i) {
            while (q >= 0 && t[q] != s[i + 1]) {
                --q;
            }
            if (q < 0) {
                break;
            }
            suff[i] = q - 1;
            --q;
        }

        for (int i = 0; i < n; ++i) {
            if (pref[i] <= suff[i]) {
                return true;
            }
        }

        return false;
    }
};