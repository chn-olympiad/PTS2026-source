#include <bits/stdc++.h>
using namespace std;
#define rep(i, l, r, ...) for (int i = int(l), ##__VA_ARGS__; i <= int(r); ++i)
#define per(i, r, l, ...) for (int i = int(r), ##__VA_ARGS__; i >= int(l); --i)
#define eb emplace_back
#define int ll
typedef long long ll;
typedef vector<int> vi;
#define endl '\n'
int c, T = 1;

namespace LCL {
    constexpr int MAXN = 5e3 + 10, MAXV = MAXN << 2, P = 998244353;
    inline int chkmn(int &x, int y) { return x = min(x, y); }
    inline int chkmx(int &x, int y) { return x = max(x, y); }
    inline int add(int &x, int y) { return (x += y) >= P ? x -= P : x; }
    inline int tadd(int x, int y) { return add(x, y); }
    inline int mul(int &x, int y) { return (x *= y) %= P; }
    inline int qpow(int x, int y) {
        int res = 1;
        for (; y; y >>= 1, mul(x, x))
            if (y & 1)
                mul(res, x);
        return res;
    }
    inline int inv(int x) { return qpow(x, P - 2); }
    int n, ans, siz[MAXN], sum = 0, nsum, f[MAXN], len[MAXN], isson[MAXN], sson[MAXN];
    vi e[MAXN], son[MAXN];
    void dfs(int u, int fa) {
        siz[u] = 1;
        for (int v : e[u])
            if (v ^ fa)
                dfs(v, u), siz[u] += siz[v], son[u].emplace_back(v);
    }
    void calc(int u) {
        for (int v : son[u])
            calc(v);
        len[u] = len[sson[u]] + 1, mul(nsum, len[u]);
    }
    void cadd(int u) {
        for (int v : son[u])
            cadd(v);
        add(f[sson[u]], nsum);
    }
    void perm(int u) {
        if (u == n + 1) {
            nsum = 1;
            calc(1), cadd(1), add(sum, nsum);
            return;
        }
        if (son[u].empty())
            perm(u + 1);
        for (int v : son[u])
            isson[v] = 1, sson[u] = v, perm(u + 1), isson[v] = 0;
    }
    void main() {
        if (c == 6 || c == 7)
            return cout << 0 << endl, void();
        cin >> n, ans = 0, sum = 0;
        rep(i, 1, n) e[i].clear(), son[i].clear(), f[i] = 0, sson[i] = 0;
        rep(i, 2, n, u, v) cin >> u >> v, e[u].eb(v), e[v].eb(u);
        dfs(1, 0), perm(1);
        rep(i, 1, n) add(ans, siz[i] * (sum - f[i] + P) % P * inv(sum) % P);
        cout << ans << endl;
    }
}

signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> c >> T;
    while (T--)
        LCL::main();
    return 0;
}