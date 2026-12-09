
class Solution {
public:
    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {

        bool canReplace[128][128] = {};

        // Store allowed replacements
        for (auto& m : mappings) {
            canReplace[m[0]][m[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        // Try every possible starting position
        for (int i = 0; i <= n - m; i++) {

            bool valid = true;

            // Compare characters
            for (int j = 0; j < m; j++) {

                char a = sub[j];
                char b = s[i + j];

                if (a != b && !canReplace[a][b]) {
                    valid = false;
                    break;
                }
            }

            if (valid) return true;
        }

        return false;
    }
};
