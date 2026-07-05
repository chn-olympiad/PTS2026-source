#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5005;
const int P = 998244353;
inline int qpow(int a, int b = P - 2) {
    int res = 1;
    while (b) {
        if (b & 1) res = res * a % P;
        a = a * a % P, b >>= 1;
    } return res; 
}
inline int mod(int x) { return x >= P ? x - P : x; }
inline void add(int &x, int y) { x = mod(x + y); }
int n, f[N], fl[N][N], fr[N][N], g[N][N], h[N], siz[N], inv[N], tmp[N], ans;
void init() {
    inv[0] = 1; 
    for (int i = 1; i < N; i++) inv[i] = qpow(i);
}
vector <int> p[N]; 
inline bool cmp(int x, int y) { return siz[x] < siz[y]; }
void dfs(int k, int fa) {
    if (fa && p[k].size() == 1 || !p[k].size())
        return g[k][1] = 1, siz[k] = 1, void();
    for (auto i : p[k]) 
        if (i ^ fa) dfs(i, k);
    f[0] = 1, siz[k] = 1; sort(p[k].begin(), p[k].end(), cmp);
    for (auto i : p[k]) {
        if (i == fa) continue; 
        for (int j = 0; j <= siz[k]; j++) 
            fl[i][j] = tmp[j] = f[j], f[j] = 0;
        for (int j = 0; j <= siz[k]; j++)
            for (int p = 0; p <= siz[i]; p++)
                add(f[j + p], tmp[j] * g[i][p] % P);
        siz[k] += siz[i];
    }
    for (int j = 0; j <= siz[k]; j++) f[j] = 0;
    f[0] = 1, siz[k] = 1; reverse(p[k].begin(), p[k].end());
    for (auto i : p[k]) {
        if (i == fa) continue; 
        for (int j = 0; j <= siz[k]; j++) 
            fr[i][j] = tmp[j] = f[j], f[j] = 0;
        for (int j = 0; j <= siz[k]; j++)
            for (int p = 0; p <= siz[i]; p++)
                add(f[j + p], tmp[j] * g[i][p] % P);
        siz[k] += siz[i];
    }
    for (auto i : p[k]) {
        if (i == fa) continue; memset(h, 0, sizeof(h));
        if (i ^ p[k][0]) {
            for (int x = 0; x <= siz[k] - siz[i]; x++)
                if (fl[i][x])
                    for (int y = 0; y + x <= siz[k] - siz[i]; y++)
                        add(h[x + y], fl[i][x] * fr[i][y] % P);
            for (int j = 1; j <= siz[i]; j++) {
                if (!g[i][j]) continue;
                for (int x = 0; x <= siz[k] - siz[i]; x++) {
                    add(g[k][j + 1], h[x] * j % P * inv[j + x] % P * g[i][j] % P);
                    add(ans, h[x] * x % P * inv[j + x] % P * g[i][j] % P * siz[i] % P);
                }
            }
        } else {
            for (int j = 1; j <= siz[i]; j++) {
                if (!g[i][j]) continue;
                for (int x = 0; x <= siz[k] - siz[i]; x++) {
                    add(g[k][j + 1], fl[i][x] * j % P * inv[j + x ] % P * g[i][j] % P);
                    add(ans, fl[i][x] * x % P * inv[j + x] % P * g[i][j] % P * siz[i] % P);
                }
            }
        }
    }   
    for (int i = 0; i <= siz[k]; i++) f[i] = 0;
}
inline void solve() {
    memset(f, 0, sizeof(f)), memset(g, 0, sizeof(g));
    memset(fl, 0, sizeof(fl)), memset(fr, 0, sizeof(fr));
    int n; cin >> n; 
    for (int i = 1; i <= n; i++) p[i].clear();
    for (int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        p[u].push_back(v), p[v].push_back(u);
    }
    ans = 0; dfs(1, 0); cout << ans << '\n';
}
signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    init(); int c, T; cin >> c >> T;
    while (T--) solve();
    return 0; 
}