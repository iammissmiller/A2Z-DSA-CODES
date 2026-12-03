
class Solution {
    // Kahn's Topological Sort
    vector<int> topoSort(
        vector<int>& nodes,
        vector<vector<int>>& graph,
        vector<int> indegree
    ) {
        queue<int> q;

        for (int node : nodes) {
            if (indegree[node] == 0) {
                q.push(node);
            }
        }

        vector<int> order;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            order.push_back(u);

            for (int v : graph[u]) {
                indegree[v]--;

                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        return order;
    }

public:
    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {
        // Step 1: Give every ungrouped item its own group
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Store items belonging to each group
        vector<vector<int>> groupItems(m);

        for (int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);
        }

        // Step 2: Create two graphs
        vector<vector<int>> groupGraph(m);
        vector<vector<int>> itemGraph(n);

        vector<int> groupIndegree(m, 0);
        vector<int> itemIndegree(n, 0);

        for (int i = 0; i < n; i++) {
            for (int j : beforeItems[i]) {

                if (group[i] == group[j]) {
                    // Same group: item dependency
                    itemGraph[j].push_back(i);
                    itemIndegree[i]++;
                } 
                else {
                    // Different groups: group dependency
                    groupGraph[group[j]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Step 3: Topologically sort groups
        vector<int> groupNodes(m);

        for (int i = 0; i < m; i++) {
            groupNodes[i] = i;
        }

        vector<int> groupOrder =
            topoSort(groupNodes, groupGraph, groupIndegree);

        if (groupOrder.size() != m) {
            return {};
        }

        // Step 4: Sort items inside each group
        vector<int> ans;

        for (int g : groupOrder) {
            vector<int> itemOrder =
                topoSort(groupItems[g], itemGraph, itemIndegree);

            if (itemOrder.size() != groupItems[g].size()) {
                return {};
            }

            for (int item : itemOrder) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
