class Solution {
  private:
    long long countAtMost(const vector<int>& arr, long long bound) {
        long long total = 0;
        long long streak = 0;
        for (int x : arr) {
            if (x <= bound) {
                streak++;
                total += streak;
            } else {
                streak = 0;
            }
        }
        return total;
    }

  public:
    int countSubarrays(vector<int>& arr, int l, int r) {
        return static_cast<int>(countAtMost(arr, r) - countAtMost(arr, l - 1));
    }
};