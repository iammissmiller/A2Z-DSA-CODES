
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        if (n > m) return false;

        vector<int> pref(n, m);
        vector<int> suff(n, -1);

        // 1. Calculate earliest prefix matches
        int j = 0;

        for (int i = 0; i < n; i++) {
            while (j < m && s[i] != t[j]) {
                j++;
            }

            pref[i] = j;

            if (j < m) j++;
        }

        // Already a subsequence: no replacement needed
        if (pref[n - 1] < m) return true;

        // 2. Calculate latest suffix matches
        j = m - 1;

        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && s[i] != t[j]) {
                j--;
            }

            suff[i] = j;

            if (j >= 0) j--;
        }

        // 3. Try replacing each character of s
        for (int i = 0; i < n; i++) {
            int left = (i == 0) ? -1 : pref[i - 1];
            int right = (i == n - 1) ? m : suff[i + 1];

            if (left + 1 < right) {
                return true;
            }
        }

        return false;
    }
};
