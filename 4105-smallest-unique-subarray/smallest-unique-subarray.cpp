#include <vector>
#include <unordered_map>
#include <cstdint>

using namespace std;

class Solution {
public:
    int smallestUniqueSubarray(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        const uint64_t MOD1 = 1000000007ULL;
        const uint64_t MOD2 = 1000000009ULL;
        const uint64_t BASE1 = 1315423911ULL;
        const uint64_t BASE2 = 1000003ULL;

        vector<uint64_t> p1(n + 1, 1), p2(n + 1, 1);
        vector<uint64_t> h1(n + 1, 0), h2(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            uint64_t val = static_cast<uint64_t>(nums[i]);
            p1[i + 1] = (p1[i] * BASE1) % MOD1;
            p2[i + 1] = (p2[i] * BASE2) % MOD2;
            h1[i + 1] = (h1[i] * BASE1 + val) % MOD1;
            h2[i + 1] = (h2[i] * BASE2 + val) % MOD2;
        }

        auto getKey = [&](int l, int r) -> uint64_t {
            int len = r - l + 1;
            uint64_t sub1 = (h1[r + 1] + MOD1 - (h1[l] * p1[len]) % MOD1) % MOD1;
            uint64_t sub2 = (h2[r + 1] + MOD2 - (h2[l] * p2[len]) % MOD2) % MOD2;
            return (sub1 << 32) | sub2;
        };

        auto canFind = [&](int len) -> bool {
            unordered_map<uint64_t, int> freq;
            freq.reserve((n - len + 1) * 2);
            for (int i = 0; i + len - 1 < n; ++i) {
                uint64_t key = getKey(i, i + len - 1);
                ++freq[key];
            }
            for (const auto& [_, count] : freq) {
                if (count == 1) return true;
            }
            return false;
        };

        int lo = 1, hi = n, ans = n;
        while (lo <= hi) {
            int mid = lo + (hi - lo) / 2;
            if (canFind(mid)) {
                ans = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        return ans;
    }
};