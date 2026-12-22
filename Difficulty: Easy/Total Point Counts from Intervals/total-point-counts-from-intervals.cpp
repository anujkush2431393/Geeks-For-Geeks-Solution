class Solution {
public:
    vector<int> pointCounts(int n, vector<vector<int>>& intervals) {
        vector<int> diff(n + 1, 0);
        for (const auto& iv : intervals) {
            int l = iv[0], r = iv[1], cnt = iv[2];
            diff[l] += cnt;
            if (r + 1 < n) {
                diff[r + 1] -= cnt;
            }
        }

        vector<int> ans(n, 0);
        int cur = 0;
        for (int i = 0; i < n; ++i) {
            cur += diff[i];
            ans[i] = cur;
        }
        return ans;
    }
};