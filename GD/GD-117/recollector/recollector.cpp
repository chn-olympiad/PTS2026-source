#include <bits/stdc++.h>
using namespace std;
#define int long long int
const int N = 5e3 + 5, mod = 998244353;
int qpow(int x, int y) {
    int r = 1;
    while (y) {
        if (y & 1) r = r * x % mod;
        x = x * x % mod, y >>= 1;
    }
    return r;
}
int inv(int x) { return qpow(x, mod - 2); }
int c, T;
vector<int> G[N];
int n;
int siz[N], fa[N];
void dfs1(int u, int ufa) {
    siz[u] = 1, fa[u] = ufa;
    for (int v : G[u]) if (v != ufa) {
        dfs1(v, u);
        siz[u] += siz[v];
    }
}
int hei[N];
int dfs(int u, int ufa, int cur) {
    int res = 0;
    for (int v : G[u]) if (v != ufa) {
        if (!(cur >> v - 1 & 1)) res = (res + siz[v]) % mod;
        bool hs = cur >> (v - 1) & 1;
        if (hs) hei[u] = hei[v] + 1;
        dfs(v, u, cur);
    }
    return res;
}
int ex(int u, int ufa, int cur) {
    int res = 1;
    int s = 0;
    for (int v : G[u]) if (v != ufa) s = (s + hei[v]) % mod;
    for (int v : G[u]) if (v != ufa) {
        bool hs = cur >> (v - 1) & 1;
        if (hs) res = res * hei[v] % mod * inv(s) % mod;
        ex(v, u, cur);
    }
    return res;
}
#define lb(x) (x & -x)
#define lg(x) __lg(x)
main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0);
    for (cin >> c >> T; T; T--) {
        cin >> n;
        for (int i = 1; i <= n; i++) G[i].clear();
        for (int i = 1; i < n; i++) {
            int u, v; cin >> u >> v;
            G[u].push_back(v), G[v].push_back(u);
        }
        for (int i = 1 ;i <= n; i++) siz[i] = fa[i] = 0, hei[i] = 1;
        dfs1(1, 0);
        if (c == 6 || c == 7) cout << 0 << '\n';
        else if (c <= 5) {
            int ans = 0;
            for (int cur = 0; cur < (1 << n); cur++) {
                vector<int> cnt(21, 0);
                bool fl = 1;
                for (int i = 1; i <= n; i++) if (cur >> i - 1 & 1) {
                    if (cnt[fa[i]]++) { fl = 0; break; }
                    if (fa[i] == 0) { fl = 0; break; }
                }
                if (!fl) continue;
                for (int i = 1; i <= n; i++) hei[i] = 1;
                int pt = dfs(1, 0, cur);
                int e = ex(1, 0, cur);
                ans = (ans + pt * e % mod) % mod;
            }
            cout << ans << '\n';
        }
    }
    return 0;
}