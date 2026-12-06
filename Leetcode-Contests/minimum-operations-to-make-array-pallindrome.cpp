
class Solution {
    unordered_map<int, int> parent;

    int find(int x) {
        if (!parent.count(x))
            parent[x] = x;

        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

public:
    int minOperations(vector<int>& nums) {
        vector<int> norivaltum = nums;

        int n = norivaltum.size();
        int ans = 0;

        for (int i = 0; i < n / 2; i++) {
            int x = norivaltum[i];
            int y = norivaltum[n - 1 - i];

            int px = find(x);
            int py = find(y);

            if (px != py) {
                parent[px] = py;
                ans++;
            }
        }

        return ans;
    }
};
