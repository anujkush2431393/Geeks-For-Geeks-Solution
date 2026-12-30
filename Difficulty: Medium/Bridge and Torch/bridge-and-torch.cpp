class Solution {
public:
    int minTime(vector<int>& times) {
        int n = static_cast<int>(times.size());
        sort(times.begin(), times.end());

        int total = 0;
        int rem = n;

        while (rem > 3) {
            int strategyA = 2 * times[1] + times[0] + times[rem - 1];
            int strategyB = times[rem - 1] + times[rem - 2] + 2 * times[0];
            total += min(strategyA, strategyB);
            rem -= 2;
        }

        if (rem == 3) {
            // [t0, t1, t2]: t0+t1 -> t0 back -> t0+t2
            total += times[0] + times[1] + times[2];
        } else if (rem == 2) {
            total += times[1];
        } else if (rem == 1) {
            total += times[0];
        }

        return total;
    }
};