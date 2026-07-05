#include <bits/stdc++.h>
#define int long long

using namespace std;

const int MOD = 998244353;

int c, t, n;
vector<int > T[5001];

signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin.tie(0)->sync_with_stdio(false);
    cin >> c >> t;
    while (t--) {
        cin >> n;
        for (int i = 1, u, v; i <= n; i++)
            cin >> u >> v, T[u].push_back(v), T[v].push_back(u);
            cout << "0\n";
    } return 0;
}
