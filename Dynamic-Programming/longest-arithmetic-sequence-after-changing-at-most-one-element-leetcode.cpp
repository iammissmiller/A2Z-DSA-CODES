
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> L(n, 2), R(n, 2);
        vector<int> ld(n, 0), rd(n, 0);

        L[0] = 1;
        R[n - 1] = 1;

        // Left DP
        for (int i = 1; i < n; i++) {
            ld[i] = nums[i] - nums[i - 1];

            if (i >= 2 && ld[i] == ld[i - 1])
                L[i] = L[i - 1] + 1;
        }

        // Right DP
        for (int i = n - 2; i >= 0; i--) {
            rd[i] = nums[i + 1] - nums[i];

            if (i + 2 < n && rd[i] == rd[i + 1])
                R[i] = R[i + 1] + 1;
        }

        int ans = 2;

        for (int x : L)
            ans = max(ans, x);

        // At most one replacement can extend an existing run.
        ans = min(n, ans + 1);

        // Try replacing each internal element.
        for (int i = 1; i < n - 1; i++) {
            int diff = nums[i + 1] - nums[i - 1];

            if (diff % 2 != 0)
                continue;

            diff /= 2;

            // Extend from left
            if (ld[i - 1] == diff)
                ans = max(ans, L[i - 1] + 2);

            // Extend from right
            if (rd[i + 1] == diff)
                ans = max(ans, R[i + 1] + 2);

            // Connect both sides
            if (ld[i - 1] == diff && rd[i + 1] == diff)
                ans = max(ans, L[i - 1] + R[i + 1] + 1);
        }

        return ans;
    }
};
