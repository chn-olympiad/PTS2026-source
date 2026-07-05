#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using ui = unsigned int;
using ull = unsigned long long;
using pii = pair<int, int>;
const int N = 5e3 + 5;
const int mod = 998244353;

template<typename T> void chk_min(T &x, const T &y) { x = x < y ? x : y; }
template<typename T> void chk_max(T &x, const T &y) { x = x < y ? y : x; }
template<typename T> T lowbit(T x) { return x & -x; }
template<typename T> T add(T x, T y) { return (x += y) >= mod ? x - mod : x; }
template<typename T> T sub(T x, T y) { return (x -= y) < 0 ? x + mod : x; }
template<typename T> T cadd(T &x, T y) { return (x += y) >= mod ? x -= mod : x; }
template<typename T> T csub(T &x, T y) { return (x -= y) < 0 ? x += mod : x; }

int tid, tc, n, ans;
int fa[N], sz[N], f[N], p[N][N], g[N][N], ht[N];
int pre[N][N], suf[N][N], h[N];
vector<int> T[N];

int qpow(int a, int b) {
    int res = 1;
    for (; b; b >>= 1) {
        if (b & 1) res = (ull)res * a % mod;
        a = (ull)a * a % mod;
    }
    return res;
}

void dfs1(int x) {
    sz[x] = ht[x] = 1;
    if (fa[x]) T[x].erase(find(T[x].begin(), T[x].end(), fa[x]));
    fill(p[x] + 1, p[x] + n + 1, 0);
    int deg = T[x].size();
    if (!deg) return p[x][1] = 1, void();
    for (int y : T[x]) {
        fa[y] = x;
        dfs1(y);
        sz[x] += sz[y], chk_max(ht[x], ht[y] + 1);
    }

    for (int i = 0; i <= deg; ++i) fill(pre[i], pre[i] + sz[x] + 1, 0);
    for (int i = deg + 1; i; --i) fill(suf[i], suf[i] + sz[x] + 1, 0);
    pre[0][0] = suf[deg + 1][0] = 1;
    int lim = 0;
    for (int i = 1, s = 0; i <= deg; ++i) {
        int y = T[x][i - 1];
        for (int j = s + ht[y]; ~j; --j)
            for (int k = max(j - s, 1); k <= min(j, ht[y]); ++k)
                cadd<int>(pre[i][j], (ull)pre[i - 1][j - k] * p[y][k] % mod);
        s += ht[y], lim += ht[y];
    }
    for (int i = deg, s = 0; i; --i) {
        int y = T[x][i - 1];
        for (int j = s + ht[y]; ~j; --j)
            for (int k = max(j - s, 1); k <= min(j, ht[y]); ++k)
                cadd<int>(suf[i][j], (ull)suf[i + 1][j - k] * p[y][k] % mod);
        s += ht[y];
    }

    for (int i = 1; i <= deg; ++i) {
        int y = T[x][i - 1];
        for (int j = 0; j <= lim; ++j) {
            h[j] = 0;
            for (int k = 0; k <= j; ++k)
                cadd<int>(h[j], (ull)pre[i - 1][k] * suf[i + 1][j - k] % mod);
        }
        f[y] = 0;
        for (int j = 1; j <= ht[y]; ++j) if (p[y][j])
            for (int sum = 0; sum <= lim; ++sum) {
                int val = (ull)p[y][j] * j % mod * h[sum] % mod * qpow(j + sum, mod - 2) % mod;
                cadd(f[y], val), cadd(p[x][j + 1], val);
            }
    }
}

void dfs2(int x, int d) {
    for (int i = 0; i <= d; ++i) cadd<int>(ans, (ull)g[x][i] * i % mod);
    g[x][d + 1] = 0;
    for (int y : T[x]) {
        for (int i = 0; i <= d + 1; ++i) {
            g[y][i] = (ull)g[x][i] * f[y] % mod;
            if (i) cadd<int>(g[y][i], (ull)g[x][i - 1] * sub(1, f[y]) % mod);
        }
        dfs2(y, d + 1);
    }
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> tid >> tc;
    while (tc--) {
        cin >> n;
        for (int i = 1, u, v; i < n; ++i) {
            cin >> u >> v;
            T[u].emplace_back(v), T[v].emplace_back(u);
        }
        dfs1(1);
        g[1][0] = 1, ans = 0, dfs2(1, 0);
        cout << ans << '\n';
        for (int i = 1; i <= n; ++i) T[i].clear();
    }
    return 0;
}