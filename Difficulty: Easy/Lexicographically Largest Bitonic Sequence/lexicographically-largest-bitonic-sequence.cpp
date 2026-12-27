class Solution {
public:
    vector<int> bitonicArray(int n, int l, int r) {
        long long span = (long long)r - l + 1;
        long long maxLen = 2 * span - 1;
        if (n > maxLen || span < 2) {
            return {-1};
        }

        // Place peak r as far LEFT as possible to maximize ans[0],
        // while keeping at least 2 elements in the increasing part (peakIdx >= 1)
        // and ensuring the decreasing suffix stays >= l.
        int peakIdx = (int)max<long long>(1, n - 1 - (r - l));

        vector<int> ans(n);
        ans[peakIdx] = r;

        // Strictly increasing part ending at peakIdx
        for (int i = peakIdx - 1; i >= 0; --i) {
            ans[i] = r - (peakIdx - i);
        }

        // Strictly decreasing part starting from peakIdx
        for (int i = peakIdx + 1; i < n; ++i) {
            ans[i] = r - (i - peakIdx);
        }

        return ans;
    }
};