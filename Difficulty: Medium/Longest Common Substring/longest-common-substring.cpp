class Solution {
public:
    int longCommSubstr(string& s1, string& s2) {
        int n = static_cast<int>(s1.size());
        int m = static_cast<int>(s2.size());
        if (n == 0 || m == 0) return 0;

        vector<int> prev(m + 1, 0);
        int best = 0;

        for (int i = 1; i <= n; ++i) {
            vector<int> curr(m + 1, 0);
            for (int j = 1; j <= m; ++j) {
                if (s1[i - 1] == s2[j - 1]) {
                    curr[j] = prev[j - 1] + 1;
                    if (curr[j] > best) {
                        best = curr[j];
                    }
                }
            }
            prev = move(curr);
        }

        return best;
    }
};