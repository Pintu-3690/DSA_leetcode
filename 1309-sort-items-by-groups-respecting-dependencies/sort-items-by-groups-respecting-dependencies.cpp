class Solution {
private:
    vector<int> topoSort(int numNodes, const vector<vector<int>>& adj, vector<int> indegree) {
        queue<int> q;
        for (int i = 0; i < numNodes; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;
        order.reserve(numNodes);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);

            for (int v : adj[u]) {
                if (--indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (static_cast<int>(order.size()) != numNodes) {
            return {};
        }
        return order;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupAdj(m);
        vector<int> groupIndegree(m, 0);

        for (int curr = 0; curr < n; ++curr) {
            int currGroup = group[curr];
            for (int prev : beforeItems[curr]) {
                itemAdj[prev].push_back(curr);
                ++itemIndegree[curr];

                int prevGroup = group[prev];
                if (prevGroup != currGroup) {
                    groupAdj[prevGroup].push_back(currGroup);
                    ++groupIndegree[currGroup];
                }
            }
        }

        // Deduplicate group edges so indegrees match distinct group dependencies
        for (int g = 0; g < m; ++g) {
            auto& neighbors = groupAdj[g];
            sort(neighbors.begin(), neighbors.end());
            neighbors.erase(unique(neighbors.begin(), neighbors.end()), neighbors.end());
        }
        fill(groupIndegree.begin(), groupIndegree.end(), 0);
        for (int u = 0; u < m; ++u) {
            for (int v : groupAdj[u]) {
                ++groupIndegree[v];
            }
        }

        vector<int> sortedItems = topoSort(n, itemAdj, itemIndegree);
        if (sortedItems.empty()) {
            return {};
        }

        vector<int> sortedGroups = topoSort(m, groupAdj, groupIndegree);
        if (sortedGroups.empty()) {
            return {};
        }

        vector<vector<int>> groupToItems(m);
        for (int item : sortedItems) {
            groupToItems[group[item]].push_back(item);
        }

        vector<int> ans;
        ans.reserve(n);
        for (int g : sortedGroups) {
            for (int item : groupToItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};