#include<bits/stdc++.h>
#define int long long
using namespace std;
const int maxn = 5005, mod = 998244353;
int sid, T, n;
vector<int> a[maxn];
int dp[maxn][maxn], sz[maxn];
int f[maxn][maxn], g[maxn], p[maxn];
int hg[maxn];
int inv[maxn];
int add(int x, int y) {return x + y >= mod ? x + y - mod : x + y;}
int power(int a, int b) {
    int res = 1;
    while (b) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod; b >>= 1;
    }
    return res;
}
void dfs(int fa, int x) {
    sz[x] = 1;
    for (int i = 0; i <= n; i++) dp[x][i] = 0, f[x][i] = 0;
    if (a[x].size() - (fa != 0) == 0) {dp[x][1] = 1, p[x] = 1; return;}
    f[x][0] = 1; p[x] = 0;
    for (auto y : a[x]) {
        if (y == fa) continue;
        dfs(x, y);
        for (int i = 0; i < sz[x] + sz[y]; i++) g[i] = 0;
        for (int i = 0; i < sz[x]; i++)
            for (int j = 0; j <= sz[y]; j++)
                g[i + j] = (g[i + j] + f[x][i] * dp[y][j]) % mod;
        for (int i = 0; i < sz[x] + sz[y]; i++) f[x][i] = g[i];
        sz[x] += sz[y]; p[x] += p[y];
    }
    for (auto y : a[x]) {
        if (y == fa) continue;
        for (int i = 0; i <= sz[x] - sz[y]; i++) g[i] = 0;
        int tmp = power(dp[y][p[y]], mod - 2);
        for (int i = p[x]; i - p[y] <= sz[x] - sz[y]; i++) {
            int s = f[x][i];
            for (int j = p[y] + 1; j <= sz[y] && j + p[x] - p[y] <= i; j++) s = (s - dp[y][j] * g[i - j]) % mod;
            g[i - p[y]] = s * tmp % mod;
        }
        for (int i = p[y]; i <= sz[y]; i++)
            for (int j = p[x] - p[y]; j < sz[x] - sz[y]; j++) {
                int s = dp[y][i] * g[j] % mod * i % mod * inv[i + j] % mod;
                dp[x][i + 1] = (dp[x][i + 1] + s) % mod;
                hg[y] = (hg[y] + s) % mod;
            }
    }
    for (int i = 0; i <= sz[x]; i++)
        if (dp[x][i] != 0) {p[x] = i; break;}
}
void work() {
    cin >> n;
    for (int i = 1; i <= n; i++) a[i].clear(), hg[i] = 0;
    for (int i = 1; i < n; i++) {
        int x, y; cin >> x >> y;
        a[x].push_back(y), a[y].push_back(x);
    }
    dfs(0, 1);
    int ans = 0;
    for (int i = 2; i <= n; i++) ans = (ans + (1 - hg[i]) * sz[i]) % mod;
    cout << (ans + mod) % mod << '\n';
}
void init(int n) {
    for (int i = 1; i <= n; i++) inv[i] = power(i, mod - 2);
}
signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> sid >> T; init(5000);
    while (T--) work();
    cerr << clock() * 1. / CLOCKS_PER_SEC << '\n';
    return 0;
}