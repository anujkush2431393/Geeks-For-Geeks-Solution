class Solution {
  public:
    int subarrayRanges(vector<int>& arr) {
        int n = static_cast<int>(arr.size());
        long long sumMax = 0, sumMin = 0;

        vector<int> st;

        // Contribution as subarray maximum:
        // Strictly greater on left, greater-or-equal on right (avoids double-counting duplicates)
        vector<int> leftMax(n), rightMax(n);
        for (int i = 0; i < n; ++i) {
            while (!st.empty() && arr[st.back()] <= arr[i]) {
                st.pop_back();
            }
            leftMax[i] = st.empty() ? (i + 1) : (i - st.back());
            st.push_back(i);
        }
        st.clear();
        for (int i = n - 1; i >= 0; --i) {
            while (!st.empty() && arr[st.back()] < arr[i]) {
                st.pop_back();
            }
            rightMax[i] = st.empty() ? (n - i) : (st.back() - i);
            st.push_back(i);
        }

        // Contribution as subarray minimum:
        // Strictly smaller on left, smaller-or-equal on right
        st.clear();
        vector<int> leftMin(n), rightMin(n);
        for (int i = 0; i < n; ++i) {
            while (!st.empty() && arr[st.back()] >= arr[i]) {
                st.pop_back();
            }
            leftMin[i] = st.empty() ? (i + 1) : (i - st.back());
            st.push_back(i);
        }
        st.clear();
        for (int i = n - 1; i >= 0; --i) {
            while (!st.empty() && arr[st.back()] > arr[i]) {
                st.pop_back();
            }
            rightMin[i] = st.empty() ? (n - i) : (st.back() - i);
            st.push_back(i);
        }

        for (int i = 0; i < n; ++i) {
            sumMax += static_cast<long long>(arr[i]) * leftMax[i] * rightMax[i];
            sumMin += static_cast<long long>(arr[i]) * leftMin[i] * rightMin[i];
        }

        return static_cast<int>(sumMax - sumMin);
    }
};