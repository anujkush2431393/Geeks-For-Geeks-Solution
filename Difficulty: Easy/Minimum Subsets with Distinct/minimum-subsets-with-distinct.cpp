class Solution {
public:
    int minSubsets(vector<int>& arr) {
        unordered_map<int, int> freq;
        int maxFreq = 0;

        for (int x : arr) {
            maxFreq = max(maxFreq, ++freq[x]);
        }

        return maxFreq;
    }
};