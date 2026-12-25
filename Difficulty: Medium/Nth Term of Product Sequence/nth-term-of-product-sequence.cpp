class Solution {
private:
    static constexpr long long MOD = 1000000007LL;

    long long modPow(long long base, long long exp) {
        long long res = 1;
        base %= MOD;
        while (exp > 0) {
            if (exp & 1) res = (res * base) % MOD;
            base = (base * base) % MOD;
            exp >>= 1;
        }
        return res;
    }

public:
    int findNthTerm(int n, vector<int>& arr) {
        int k = static_cast<int>(arr.size());
        if (n < k) {
            return static_cast<int>(arr[n] % MOD);
        }

        vector<long long> f(n + 1);
        long long windowProd = 1;

        for (int i = 0; i < k; ++i) {
            f[i] = arr[i] % MOD;
            windowProd = (windowProd * f[i]) % MOD;
        }

        f[k] = windowProd;

        for (int i = k + 1; i <= n; ++i) {
            long long invOld = modPow(f[i - k - 1], MOD - 2);
            windowProd = (windowProd * f[i - 1]) % MOD;
            windowProd = (windowProd * invOld) % MOD;
            f[i] = windowProd;
        }

        return static_cast<int>(f[n]);
    }
};