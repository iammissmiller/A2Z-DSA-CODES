class Solution {
    vector<int> parent, sz;

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);

        return parent[x];
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);

        if (a == b) return;

        if (sz[a] < sz[b])
            swap(a, b);

        parent[b] = a;
        sz[a] += sz[b];
    }

public:
    vector<bool> friendRequests(
        int n,
        vector<vector<int>>& restrictions,
        vector<vector<int>>& requests
    ) {
        parent.resize(n);
        sz.assign(n, 1);

        for (int i = 0; i < n; i++)
            parent[i] = i;

        vector<bool> ans;

        for (auto& req : requests) {
            int u = req[0];
            int v = req[1];

            int ru = find(u);
            int rv = find(v);

            bool valid = true;

            for (auto& r : restrictions) {
                int ra = find(r[0]);
                int rb = find(r[1]);

                if ((ru == ra && rv == rb) ||
                    (ru == rb && rv == ra)) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                unite(ru, rv);
            }

            ans.push_back(valid);
        }

        return ans;
    }
};
