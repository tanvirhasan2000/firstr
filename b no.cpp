#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

// Array to store precomputed digit masks for numbers 0000 to 9999
int mask4[10000];
vector<long long> good_y;

void precompute() {
    // 1. Precalculate bitmasks for 4-digit chunks to avoid slow /10 divisions later
    for (int i = 0; i < 10000; ++i) {
        int m = 0;
        int temp = i;
        m |= (1 << (temp % 10)); temp /= 10;
        m |= (1 << (temp % 10)); temp /= 10;
        m |= (1 << (temp % 10)); temp /= 10;
        m |= (1 << temp);
        mask4[i] = m;
    }

    // 2. Generate all good y up to 10^9
    for (int d1 = 0; d1 <= 9; ++d1) {
        for (int d2 = d1; d2 <= 9; ++d2) {
            for (int len = 1; len <= 10; ++len) { // '10' ensures we capture exactly 1,000,000,000
                for (int mask = 0; mask < (1 << len); ++mask) {
                    long long val = 0;
                    bool ok = true;

                    for (int i = len - 1; i >= 0; --i) {
                        int d = (mask & (1 << i)) ? d2 : d1;
                        if (i == len - 1 && d == 0) {
                            ok = false;
                            break;
                        }
                        val = val * 10 + d;
                    }

                    if (ok && val >= 2 && val <= 1000000000LL) {
                        good_y.push_back(val);
                    }
                }
            }
        }
    }

    // Clean up duplicates and sort smallest to largest
    sort(good_y.begin(), good_y.end());
    good_y.erase(unique(good_y.begin(), good_y.end()), good_y.end());
}

void solve() {
    long long x;
    cin >> x;

    for (long long y : good_y) {
        long long n = x * y;
        int mask = 0;

        // Process in chunks of 4 digits (massive speedup)
        while (n >= 10000) {
            mask |= mask4[n % 10000];
            // Early exit: if we already hit 3 distinct digits, skip to the next 'y'
            if (__builtin_popcount(mask) > 2) goto next_y;
            n /= 10000;
        }

        // Process the remaining 1 to 4 most significant digits
        while (n > 0) {
            mask |= (1 << (n % 10));
            n /= 10;
        }

        if (__builtin_popcount(mask) <= 2) {
            cout << y << "\n";
            return;
        }

    next_y:; // Label for early exit
    }
}

int main() {
    // Standard I/O operations optimization
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    precompute();

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }

    return 0;
}
