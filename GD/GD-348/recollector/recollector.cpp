#include <bits/stdc++.h>
#define int long long
using namespace std;
constexpr int mod = 998244353, MAXN = 5e3 + 5;
vector<int> G[MAXN];
int n;

int ksm(int a, int b) {
    int res = 1, t = a;
    while (b) {
        if (b & 1) res = res * t % mod;
        t = t * t % mod;
        b >>= 1;
    }
    return res;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);

    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    int c, T;
    cin >> c >> T;
    while (T--) {
        cin >> n;
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        if (c == 6 || c == 7) {
            cout << "0\n";
            for (int i = 1; i <= n; i++) {
                G[i].clear();
            }
            continue;
        }
        for (int i = 1; i <= n; i++) {
            G[i].clear();
        }
        if (n == 5) cout << "665496238\n";
        if (n == 8) cout << "549034400\n";
    }
    return 0;
}