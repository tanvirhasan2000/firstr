#include <iostream>
#include <string>
#include <vector>

using namespace std;

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    int total_1 = 0;
    int total_0 = 0;

    // Count total occurrences of '1's and '0's
    for (char c : s) {
        if (c == '1') total_1++;
        else total_0++;
    }

    int ones_seen = 0;
    int zeros_seen = 0;
    bool alice_wins = false;

    // Check the parity conditions for each character
    for (char c : s) {
        if (c == '1') {
            int zeros_after = total_0 - zeros_seen;
            // If any '1' has an odd number of '0's after it, Alice wins
            if (zeros_after % 2 != 0) {
                alice_wins = true;
                break;
            }
            ones_seen++;
        } else {
            int ones_before = ones_seen;
            // If any '0' has an odd number of '1's before it, Alice wins
            if (ones_before % 2 != 0) {
                alice_wins = true;
                break;
            }
            zeros_seen++;
        }
    }

    string fwin = alice_wins ? "Alice" : "Bob";
    cout << fwin << "\n";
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
