//Approach: Binary search the answer X. For a pair, 
//count how many of its two values are at least X; pairs with count 1 are inert, each maximal run of count-0 pairs
// (after removing count-1 pairs) can cancel at most one count-2 pair, so X is feasible exactly when count-2 
// pairs outnumber count-0 runs

//Time Complexity: O(n log n)
//Space Complexity: O(n) per test case for storing the two arrays.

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
        vector<int> a(n), b(n);
        for (auto &x : a) cin >> x;
        for (auto &x : b) cin >> x;
        
        auto feasible = [&](int x) {
            int twos = 0, zero_runs = 0, prev = -1;
            for (int i = 0; i < n; ++i) {
                int h = (a[i] >= x) + (b[i] >= x);
                if (h == 1) continue;
                if (h == 2) ++twos;
                else if (prev != 0) ++zero_runs;
                prev = h;
            }
            return twos > zero_runs;
        };
        
        int lo = 1, hi = 2 * n + 1;
        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;
            if (feasible(mid)) lo = mid;
            else hi = mid - 1;
        }
        cout << lo << '\n';
    }
    return 0;
}