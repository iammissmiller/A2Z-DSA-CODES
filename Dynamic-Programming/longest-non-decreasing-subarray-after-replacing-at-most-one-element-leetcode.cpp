
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 1), right(n, 1);

        // Longest non-decreasing subarray ending at i
        for (int i = 1; i < n; i++) {
            if (nums[i] >= nums[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Longest non-decreasing subarray starting at i
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 1;

        for (int i = 0; i < n; i++) {

            // Replace nums[i] and extend left
            int l = (i > 0) ? left[i - 1] : 0;

            // Replace nums[i] and extend right
            int r = (i < n - 1) ? right[i + 1] : 0;

            ans = max(ans, max(l + 1, r + 1));

            // Connect both sides if possible
            if (i > 0 && i < n - 1 &&
                nums[i - 1] <= nums[i + 1]) {

                ans = max(ans, l + 1 + r);
            }
        }

        return ans;
    }
};
