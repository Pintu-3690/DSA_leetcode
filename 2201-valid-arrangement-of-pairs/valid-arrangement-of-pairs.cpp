#include <algorithm>
#include <vector>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        int e = pairs.size();

        vector<int> nodes;
        nodes.reserve(e * 2);
        for (const auto& p : pairs) {
            nodes.push_back(p[0]);
            nodes.push_back(p[1]);
        }
        sort(nodes.begin(), nodes.end());
        nodes.erase(unique(nodes.begin(), nodes.end()), nodes.end());

        int v = nodes.size();
        auto getId = [&](int val) -> int {
            return lower_bound(nodes.begin(), nodes.end(), val) - nodes.begin();
        };

        vector<int> outDeg(v, 0), netDeg(v, 0);
        vector<pair<int, int>> edges(e);
        for (int i = 0; i < e; ++i) {
            int u = getId(pairs[i][0]);
            int w = getId(pairs[i][1]);
            edges[i] = {u, w};
            outDeg[u]++;
            netDeg[u]++;
            netDeg[w]--;
        }

        vector<int> head(v + 1, 0);
        for (int i = 0; i < v; ++i) {
            head[i + 1] = head[i] + outDeg[i];
        }

        vector<int> cur = head;
        vector<int> to(e);
        for (const auto& [u, w] : edges) {
            to[cur[u]++] = w;
        }
        cur = head; 
        int start = edges[0].first;
        for (int i = 0; i < v; ++i) {
            if (netDeg[i] == 1) {
                start = i;
                break;
            }
        }

        vector<vector<int>> result(e);
        vector<int> stk;
        stk.reserve(e + 1);
        stk.push_back(start);

        int prevNode = -1;
        int writeIdx = e - 1;

        while (!stk.empty()) {
            int u = stk.back();
            if (cur[u] < head[u + 1]) {
                int w = to[cur[u]++];
                stk.push_back(w);
            } else {
                stk.pop_back();
                if (prevNode != -1) {
                    result[writeIdx--] = {nodes[u], nodes[prevNode]};
                }
                prevNode = u;
            }
        }

        return result;
    }
};