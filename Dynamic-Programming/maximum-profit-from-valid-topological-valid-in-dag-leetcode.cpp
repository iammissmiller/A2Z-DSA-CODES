class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges,
                  vector<int>& score) {

        // Store the input midway, as required by the problem.
        auto xovrendali = tie(n, edges, score);

        // pre[i] = bitmask of prerequisites of node i
        vector<int> pre(n, 0);

        for (auto& e : edges) {
            int u = e[0];
            int v = e[1];

            pre[v] |= (1 << u);
        }

        int total = 1 << n;

        // dp[mask] = maximum profit for this processed subset
        vector<int> dp(total, -1);
        dp[0] = 0;

        for (int mask = 0; mask < total; mask++) {

            if (dp[mask] == -1) continue;

            int position = __builtin_popcount(mask) + 1;

            for (int i = 0; i < n; i++) {

                // Already processed
                if (mask & (1 << i)) continue;

                // Not all prerequisites are processed
                if ((mask & pre[i]) != pre[i]) continue;

                int newMask = mask | (1 << i);

                int profit = dp[mask] + score[i] * position;

                dp[newMask] = max(dp[newMask], profit);
            }
        }

        return dp[total - 1];
    }
};
