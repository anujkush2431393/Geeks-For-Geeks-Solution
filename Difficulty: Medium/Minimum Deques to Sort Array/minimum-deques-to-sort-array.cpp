#include <vector>
#include <algorithm>
#include <utility>

using namespace std;

class Solution {
public:
    int minDeques(vector<int>& arr) {
        int n = arr.size();
        // Pair each value with its original index and sort by value.
        vector<pair<int, int>> vals(n);
        for (int i = 0; i < n; i++) {
            vals[i] = {arr[i], i};
        }
        sort(vals.begin(), vals.end());

        // Partition the sorted sequence of indices into the minimum number
        // of "decreasing then increasing" (V-shaped) segments.
        // state = 0: starting a new segment (haven't seen a step yet)
        // state = 1: moving strictly downward (decreasing index)
        // state = 2: moving strictly upward (increasing index)
        int deques = 1;
        int state = 0;
        int prev_idx = vals[0].second;

        for (int i = 1; i < n; i++) {
            int cur_idx = vals[i].second;
            if (cur_idx < prev_idx) {
                if (state == 2) {
                    // Was going up, now going down -> must start a new deque
                    deques++;
                    state = 0;
                } else {
                    state = 1;
                }
            } else { // cur_idx > prev_idx
                state = 2;
            }
            prev_idx = cur_idx;
        }

        return deques;
    }
};