// Approach: For n >= 4 place (1,1), (2,1), (1,3), ..., (1,n-1) and (n,n), whose pairwise Manhattan distances cover every value from 0 to 2n-2; handle n = 2 and n = 3 with small optimal placements.
// Time Complexity: O(n) per test case
// Space Complexity: O(1) extra space
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        if (n == 2) {
            cout << "1 1\n";
            cout << "1 2\n";
        } else if (n == 3) {
            cout << "2 1\n";
            cout << "2 3\n";
            cout << "3 1\n";
        } else {
            cout << "1 1\n";
            cout << "2 1\n";
            for (int k = 3; k <= n - 1; ++k) {
                cout << 1 << ' ' << k << '\n';
            }
            cout << n << ' ' << n << '\n';
        }
    }
    return 0;
}