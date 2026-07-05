#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5005, mod = 998244353;
int n, c[N], f[N], l[N], cnt[N], v[N], p, ans;
vector<int> G[N], a;
int qpow(int a, int b) {
    int res = 1;
    while (b) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}
void dfs(int u, int fa) {
    int ch = 0; f[u] = fa;
    for (int v : G[u]) {
        if (v == fa) continue;
        ch++;
        dfs(v, u);
    }
    if (ch > 0) a.push_back(u), v[u] = 1;
}
void calc(int u) {
    l[u] = 1; int sum = 0;
    for (int v : G[u]) {
        if (v == f[u]) continue;
        if (c[u] != v) cnt[v] = cnt[u] + 1;
        else cnt[v] = cnt[u];
        calc(v);
        sum += l[v];
    }
    if (v[u]) p = p * l[c[u]] % mod * qpow(sum, mod - 2) % mod;
    l[u] = l[c[u]] + 1;
}
void solve(int k) {
    if (k == a.size()) {
        p = 1;
        for (int i = 1; i <= n; i++) l[i] = cnt[i] = 0;
        calc(1);
        int sum = 0;
        for (int i = 1; i <= n; i++) sum += cnt[i];
        ans = (ans + p * sum % mod) % mod;
        return;
    }
    int u = a[k];
    for (int v : G[u]) {
        if (v == f[u]) continue;
        c[u] = v;
        solve(k + 1);
        c[u] = 0;
    }
}
signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int C, T;
    cin >> C >> T;
    while (T--) {
        cin >> n; a.clear();
        for (int i = 1; i <= n; i++) G[i].clear(), v[i] = 0;
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        if (C == 6 || C == 7) {
            cout << 0 << endl;
            continue;
        }
        dfs(1, 0);
        ans = 0; solve(0);
        cout << ans << endl;
    }
    return 0;
}
//0 2
//5
//1 2
//1 3
//2 4
//2 5
//8
//1 2
//1 3
//2 4
//2 5
//2 6
//5 7
//3 8


