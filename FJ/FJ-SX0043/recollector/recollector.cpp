/*

wo sheng cheng wo shi dui de!!!!!!

duileduilewohho

bieguafenqiunileqiunile

*/
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll mod = 998244353;
ll C, T, n, e[10002], ne[10002], h[5002], idx, sz[5002], prsz[5002], susz[5002], g[5002], son[5002], dep[5002], sum, inv[5002], ans[5002];
int jc[5002], cj[5002], f[5002][5002], cnt[5002][5002], cnt2[5002][5002];
inline void add(int x, int y) {
    e[++ idx] = y, ne[idx] = h[x], h[x] = idx;
}
ll qmi(ll x, int y) {
    ll res = 1;
    while (y) res = res * (y & 1 ? x : 1) % mod, x = x * x % mod, y >>= 1;
    return res;
}
void dfs_f(int x, int fa) {
    sz[x] = dep[x] = 1;
    if (fa && ! ne[h[x]]) return f[x][1] = 1, void();
    for (int i = h[x]; i; i = ne[i]) {
        int y = e[i];
        if (y == fa) continue;
        dfs_f(y, x);
        sz[x] += sz[y];
        dep[x] = max(dep[x], dep[y] + 1);
    }
    int c = 0;
    for (int i = h[x]; i; i = ne[i]) if (e[i] != fa) son[++ c] = e[i];
    for (int i = 1; i <= sz[x]; i ++ ) cnt[0][i] = cnt2[c + 1][i] = 0;
    cnt[0][0] = 1;
    prsz[0] = 0;
    for (int i = 1; i <= c; i ++ ) {
        prsz[i] = prsz[i - 1] + dep[son[i]];
        for (int j = 0; j <= prsz[i]; j ++ ) cnt[i][j] = 0;
        for (int j = 0; j <= dep[son[i]]; j ++ ) for (int k = j; k <= prsz[i - 1] + j; k ++ ) cnt[i][k] = (cnt[i][k] + (ll)cnt[i - 1][k - j] * f[son[i]][j] % mod) % mod;
    }
    cnt2[c + 1][0] = 1;
    susz[c + 1] = 0;
    for (int i = c; i >= 1; i -- ) {
        susz[i] = susz[i + 1] + dep[son[i]];
        for (int j = 0; j <= susz[i]; j ++ ) cnt2[i][j] = 0;
        for (int j = 0; j <= dep[son[i]]; j ++ ) for (int k = j; k <= susz[i + 1] + j; k ++ ) cnt2[i][k] = (cnt2[i][k] + cnt2[i + 1][k - j] * (ll)f[son[i]][j] % mod) % mod;
    }
    ll res = 0, res2 = 0;
    for (int t = 1; t <= c; t ++ ) {
        int y = son[t];
        for (int i = 0; i <= prsz[t - 1] + susz[t + 1]; i ++ ) ans[i] = 0;
        for (int i = 0; i <= prsz[t - 1]; i ++ ) for (int j = 0; j <= susz[t + 1]; j ++ ) ans[i + j] = (ans[i + j] + cnt[t - 1][i] * (ll)cnt2[t + 1][j] % mod) % mod;
        for (int l = 1; l <= dep[y]; l ++ ) {
            res = f[y][l] * (ll)l % mod;
            for (int sc = 0; sc <= prsz[t - 1] + susz[t + 1]; sc ++ ) res2 = res * inv[sc + l] % mod * ans[sc] % mod, f[x][l + 1] = (f[x][l + 1] + res2) % mod, g[y] = (g[y] + res2) % mod;
        }
    }
}
int main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out","w",stdout);
    jc[0] = 1;
    for (int i = 1; i <= 5000; i ++ ) jc[i] = jc[i - 1] * (ll)i % mod;
    cj[5000] = qmi(jc[5000], mod - 2);
    for (int i = 5000; i >= 1; i -- ) cj[i - 1] = cj[i] * (ll)i % mod, inv[i] = jc[i - 1] * (ll)cj[i] % mod;
    cin >> C >> T;
    while (T -- ) {
        cin >> n;
        idx = 0;
        for (int i = 1; i <= n; i ++ ) h[i] = sz[i] = g[i] = 0;
        for (int i = 1; i <= n; i ++ ) for (ll j = 1; j <= n; j ++ ) f[i][j] = 0;
        sum = 0;
        for (int x, y, i = 1; i < n; i ++ ) cin >> x >> y, add(x, y), add(y, x);
        dfs_f(1, 0);
        for (int i = 2; i <= n; i ++ ) (sum += (mod + 1 - g[i]) * sz[i]) %= mod;
        cout << sum << "\n";
    }
}