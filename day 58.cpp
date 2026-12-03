#include <vector>
#include <queue>
#include <unordered_set>

using namespace std;

class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int nextGroupId = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = nextGroupId++;
            }
        }

        int totalGroups = nextGroupId;

        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);

        vector<unordered_set<int>> groupGraph(totalGroups);
        vector<int> groupIndegree(totalGroups, 0);

        for (int v = 0; v < n; ++v) {
            for (int u : beforeItems[v]) {
                // Item dependency: u must come before v
                itemGraph[u].push_back(v);
                itemIndegree[v]++;

                // Group dependency: if in different groups, group[u] must come before group[v]
                int gu = group[u];
                int gv = group[v];
                if (gu != gv && groupGraph[gu].insert(gv).second) {
                    groupIndegree[gv]++;
                }
            }
        }

        auto topoSort = [](int numNodes, const auto& adj, vector<int> indegree) -> vector<int> {
            queue<int> q;
            for (int i = 0; i < numNodes; ++i) {
                if (indegree[i] == 0) {
                    q.push(i);
                }
            }

            vector<int> order;
            order.reserve(numNodes);
            while (!q.empty()) {
                int curr = q.front();
                q.pop();
                order.push_back(curr);

                for (int nxt : adj[curr]) {
                    if (--indegree[nxt] == 0) {
                        q.push(nxt);
                    }
                }
            }

            if ((int)order.size() != numNodes) {
                return {};
            }
            return order;
        };

        vector<int> itemOrder = topoSort(n, itemGraph, itemIndegree);
        if (itemOrder.empty()) return {};

        vector<int> groupOrder = topoSort(totalGroups, groupGraph, groupIndegree);
        if (groupOrder.empty()) return {};

        vector<vector<int>> groupedItems(totalGroups);
        for (int item : itemOrder) {
            groupedItems[group[item]].push_back(item);
        }

        vector<int> ans;
        ans.reserve(n);
        for (int g : groupOrder) {
            for (int item : groupedItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
