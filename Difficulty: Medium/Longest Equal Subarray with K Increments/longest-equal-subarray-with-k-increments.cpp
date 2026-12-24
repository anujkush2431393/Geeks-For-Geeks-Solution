class Solution {
public:
    int longestEqualK(vector<int>& arr, int k) {
        int n = static_cast<int>(arr.size());
        deque<int> dq; // stores indices in decreasing order of arr values
        long long windowSum = 0;
        long long K = k;
        int l = 0, best = 1;

        for (int r = 0; r < n; ++r) {
            windowSum += arr[r];

            // Maintain monotonic decreasing deque for window maximum
            while (!dq.empty() && arr[dq.back()] <= arr[r]) {
                dq.pop_back();
            }
            dq.push_back(r);

            // Shrink window from left while cost exceeds k
            while (l <= r) {
                long long len = r - l + 1;
                long long cost = static_cast<long long>(arr[dq.front()]) * len - windowSum;
                if (cost <= K) {
                    break;
                }
                windowSum -= arr[l];
                if (dq.front() == l) {
                    dq.pop_front();
                }
                ++l;
            }

            best = max(best, r - l + 1);
        }

        return best;
    }
};