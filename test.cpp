#include <bits/stdc++.h>
#include <iostream>
#include <algorithm>

using namespace std;

void solve() {
    long long n, k;
    cin >> n >> k;

    long long total_popcount = 0;
    long long power_of_two = 1;

    // Greedily take the cheapest bits first
    while (n >= power_of_two) {
        // We can take up to 'k' bits of this cost, bounded by the remaining sum 'n'
        long long take = min(k, n / power_of_two);

        total_popcount += take;
        n -= take * power_of_two;

        power_of_two *= 2;
    }

    cout << total_popcount << "\n";
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    if (cin >> t) {
        while (t--) {
            solve();
        }
    }
    return 0;
}
