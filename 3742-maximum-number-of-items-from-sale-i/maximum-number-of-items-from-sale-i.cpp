#include <algorithm>
#include <vector>
using namespace std;

class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = static_cast<int>(items.size());
        vector<int> gain(n, 1);
        int minPrice = items[0][1];

        for (int i = 0; i < n; ++i) {
            minPrice = min(minPrice, items[i][1]);
            int f_i = items[i][0];
            for (int j = 0; j < n; ++j) {
                if (i != j && items[j][0] % f_i == 0) {
                    ++gain[i];
                }
            }
        }

        const int NEG_INF = -1e9;
        vector<int> dp(budget + 1, NEG_INF);
        dp[0] = 0;

        for (int i = 0; i < n; ++i) {
            int cost = items[i][1];
            int val = gain[i];
            for (int s = budget; s >= cost; --s) {
                if (dp[s - cost] != NEG_INF) {
                    dp[s] = max(dp[s], dp[s - cost] + val);
                }
            }
        }

        int ans = 0;
        for (int s = 0; s <= budget; ++s) {
            if (dp[s] != NEG_INF) {
                int extra = (budget - s) / minPrice;
                ans = max(ans, dp[s] + extra);
            }
        }
        return ans;
    }
};