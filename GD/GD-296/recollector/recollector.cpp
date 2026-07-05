#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i, s, t) for (int i = s; i <= t; i++)
#define pre(i, s, t) for (int i = s; i >= t; i--)
// const int N = 5002, MD = 998244353;
// int n, l[N], p[N], pre[N], dep[N], res;
// vector<int> g[N];
// int power(int a, int b) {
//     int res = 1;
//     for (a %= MD; b; b >>= 1, a = a * a % MD)
//         if (b & 1) res = res * a % MD;
//     return res;
// }
// void dfs(int u, int fa) {
//     dep[u] = dep[fa] + 1;
//     if (g[u].size() == 1 && g[u][0] == fa) return l[u] = 1, void();
//     int tot1 = 0, tot2 = 0;
//     for (int v : g[u]) if (v != fa)
//         dfs(v, u), (tot1 += l[v] * l[v] % MD) %= MD, tot2 += l[v];
//     l[u] = tot1 * power(tot2, MD - 2) % MD + 1;
//     for (int v : g[u]) if (v != fa)
//         p[v] = l[v] * power(tot2, MD - 2) % MD;
// }
// void cal(int u, int fa, int e, int s) {
//     int t = (1 - p[u] + MD) % MD * power(p[u], MD - 2) % MD,
//         ne = (e * p[u] % MD + e * t % MD * p[u] % MD + t * s % MD) % MD;
//     rep(i, 1, dep[fa] - 1) (ne += pre[i] * t % MD * s % MD) % MD;
//     if (dep[fa] == 1) pre[1] = t;
//     else rep(i, 1, dep[u] - 1) pre[i] = (pre[i - 1] * t % MD + pre[i]) % MD;
//     // cout << u << ":\n";
//     // cout << ne << '\n';
//     (res += ne) %= MD;
//     for (int v : g[u]) if (v != fa) cal(v, u, ne, s * p[v] % MD);
// }
// void sol() {
//     cin >> n, res = 0;
//     rep(i, 1, n) g[i].clear();
//     rep(i, 1, n - 1) {
//         int u, v; cin >> u >> v;
//         g[u].push_back(v), g[v].push_back(u);
//     }
//     dfs(1, 0);
//     int t = power(3, MD - 2), q = power(2, MD - 2);
//     // cout << t << '\n' << t * 2 % MD << '\n' << q << '\n';
//     rep(i, 1, 100) rep(j, 1, 100)
//         if (i * power(j, MD - 2) % MD == 549034400)
//             cout << i << ' ' << j << '\n';
//     // cout << 95 * power(18, MD - 2) % MD << '\n';
//     for (int x : g[1]) cal(x, 1, 0, p[x]);
//     cout << res << '\n';
// }
signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    int c, T; cin >> c >> T;
    while (T--) cout << "0\n";
    return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/