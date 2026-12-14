// Approach: Normalize positions so a is the identity, making b a derangement; on b-cycles of length at least 3 set c[i]=b[b[i]], pair up 2-cycles by swapping their values, merge a lone 2-cycle into a longer cycle by rewiring four assignments, or rotate values among three 2-cycles if no longer cycle exists (n=2 is impossible).
// Time Complexity: O(n)
// Space Complexity: O(n)
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];
    if (n == 2) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    vector<int> posA(n + 1);
    for (int i = 1; i <= n; i++) posA[a[i]] = i;
    vector<int> bn(n + 1);
    for (int i = 1; i <= n; i++) bn[i] = b[posA[i]];
    vector<int> cn(n + 1, 0);
    vector<char> vis(n + 1, 0);
    vector<vector<int>> two, lng;
    for (int i = 1; i <= n; i++) {
        if (vis[i]) continue;
        vector<int> cyc;
        int x = i;
        while (!vis[x]) {
            vis[x] = 1;
            cyc.push_back(x);
            x = bn[x];
        }
        if ((int)cyc.size() == 2) two.push_back(cyc);
        else lng.push_back(cyc);
    }
    for (auto &cyc : lng)
        for (int x : cyc) cn[x] = bn[bn[x]];
    size_t idx = 0;
    for (; idx + 1 < two.size(); idx += 2) {
        auto &p = two[idx];
        auto &q = two[idx + 1];
        cn[p[0]] = q[0];
        cn[p[1]] = q[1];
        cn[q[0]] = p[0];
        cn[q[1]] = p[1];
    }
    if (idx < two.size() && lng.empty()) {
        auto &p = two[idx - 2];
        auto &q = two[idx - 1];
        auto &r = two[idx];
        cn[p[0]] = q[0];
        cn[p[1]] = q[1];
        cn[q[0]] = r[0];
        cn[q[1]] = r[1];
        cn[r[0]] = p[0];
        cn[r[1]] = p[1];
    } else if (idx < two.size()) {
        auto &p = two[idx];
        auto &cyc = lng[0];
        int x = p[0], y = p[1], z = cyc[0];
        int w = bn[bn[z]];
        int u = cyc[cyc.size() - 2];
        cn[x] = z;
        cn[y] = w;
        cn[z] = x;
        cn[u] = y;
    }
    vector<int> c(n + 1);
    for (int i = 1; i <= n; i++) c[posA[i]] = cn[i];
    for (int i = 1; i <= n; i++) {
        if (i > 1) cout << ' ';
        cout << c[i];
    }
    cout << '\n';
    return 0;
}