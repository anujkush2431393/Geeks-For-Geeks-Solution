class Solution {
public:
    vector<int> rotation(int n) {
        vector<int> bit(n + 1, 0);

        auto add = [&](int i, int delta) {
            for (; i <= n; i += i & -i) {
                bit[i] += delta;
            }
        };

        // Find the smallest 1-based index whose prefix sum >= target
        auto findKth = [&](int target) {
            int idx = 0;
            int step = 1;
            while ((step << 1) <= n) step <<= 1;

            for (; step > 0; step >>= 1) {
                int next = idx + step;
                if (next <= n && bit[next] < target) {
                    idx = next;
                    target -= bit[next];
                }
            }
            return idx + 1;
        };

        // Initially, all n slots are empty (1)
        for (int i = 1; i <= n; ++i) {
            add(i, 1);
        }

        vector<int> ans(n);
        int pos = 0;

        for (int k = 1; k <= n; ++k) {
            int rem = n - k + 1;
            pos = (pos + k) % rem;

            int idx = findKth(pos + 1); // 1-based index
            ans[idx - 1] = k;
            add(idx, -1); // Mark slot as filled
        }

        return ans;
    }
};