#include <bits/stdc++.h>
using namespace std;

#define file(name) freopen(#name".in", "r", stdin), freopen(#name".out", "w", stdout)
#define _f(i, a, b) for(int i = a; i <= b; ++i)
#define _d(i, a, b) for(int i = a; i >= b; --i)
using ll = long long;
using pii = pair<int, int>;
#define fi first
#define se second
#define all(container) container.begin(), container.end()

constexpr int N = 5e3 + 5, mod = 998244353;

int ksm(int x, int y = mod - 2) {
    int ret = 1;
    while(y) {
        if(y & 1) ret = 1ll * ret * x % mod;
        x = 1ll * x * x % mod, y >>= 1;
    }
    return ret;
}

int n, c, tt, siz[N], inv[N], ht[N], mn[N];
vector<int> G[N];
int f[N][N], p[N][N], pref[N][N], suff[N][N], prep[N][N], sufp[N][N], mf[N][N], mp[N][N], preh[N], sufh[N], premn[N];

inline void add(int &x, int y) { x += y; if(x >= mod) x -= mod; }

void dfs(int x, int fa) {
    vector<int> son;
    siz[x] = ht[x] = 1, mn[x] = n;
    for(int v : G[x]) if(v != fa) son.emplace_back(v);
    if(!son.size()) {
        p[x][1] = 1, mn[x] = 1;
        return ;
    }
    for(int v : son) dfs(v, x), siz[x] += siz[v], ht[x] = max(ht[x], ht[v] + 1), mn[x] = min(mn[x], mn[v] + 1);
    int ct = son.size();
    if(ct == 1) {
        _f(i, 0, ht[son[0]]) p[x][i + 1] = p[son[0]][i], f[x][i + 1] = f[son[0]][i];
        return ;
    }
    auto szt = (n + 1) * sizeof(int);
    memcpy(prep[0], p[son[0]], szt);
    memcpy(pref[0], f[son[0]], szt);
    memcpy(sufp[ct - 1], p[son.back()], szt);
    memcpy(suff[ct - 1], f[son.back()], szt);
    preh[0] = ht[son[0]], sufh[ct - 1] = ht[son.back()], premn[0] = mn[son[0]];
    _f(i, 1, ct - 1) preh[i] = preh[i - 1] + ht[son[i]], premn[i] = premn[i - 1] + mn[son[i]];
    _d(i, ct - 2, 0) sufh[i] = sufh[i + 1] + ht[son[i]];
    _f(i, 1, ct - 1) {
        int u = son[i];
        fill(prep[i], prep[i] + preh[i] + 1, 0);
        fill(pref[i], pref[i] + preh[i] + 1, 0);
        _f(j, 0, preh[i - 1]) _f(k, 0, ht[u]) {
            int ret = 1ll * prep[i - 1][j] * p[u][k] % mod;
            add(prep[i][j + k], ret);
            add(pref[i][j + k], 1ll * ret * (pref[i - 1][j] + f[u][k]) % mod);
        }
        _f(j, 0, preh[i]) pref[i][j] = 1ll * pref[i][j] * ksm(prep[i][j]) % mod; 
    }
    _d(i, ct - 2, 0) {
        int u = son[i];
        fill(sufp[i], sufp[i] + sufh[i] + 1, 0);
        fill(suff[i], suff[i] + sufh[i] + 1, 0);
        _f(j, 0, sufh[i + 1]) _f(k, 0, ht[u]) {
            int ret = 1ll * sufp[i + 1][j] * p[u][k] % mod;
            add(sufp[i][j + k], ret);
            add(suff[i][j + k], 1ll * ret * (suff[i + 1][j] + f[u][k]) % mod);
        }
        _f(j, 0, sufh[i]) suff[i][j] = 1ll * suff[i][j] * ksm(sufp[i][j]) % mod; 
    }
    memcpy(mf[0], suff[1], szt);
    memcpy(mf[ct - 1], pref[ct - 2], szt);
    memcpy(mp[0], sufp[1], szt);
    memcpy(mp[ct - 1], prep[ct - 2], szt);
    _f(i, 1, ct - 2) {
        fill(mp[i], mp[i] + preh[i - 1] + sufh[i + 1] + 1, 0);
        fill(mf[i], mf[i] + preh[i - 1] + sufh[i + 1] + 1, 0);
        _f(j, 0, preh[i - 1]) _f(k, 0, sufh[i + 1]) {
            int ret = 1ll * prep[i - 1][j] * sufp[i + 1][k] % mod;
            add(mp[i][j + k], 1ll * prep[i - 1][j] * sufp[i + 1][k] % mod);
            add(mf[i][j + k], 1ll * ret * (pref[i - 1][j] + suff[i + 1][k]) % mod);
        }
        _f(j, 0, preh[i - 1] + sufh[i + 1]) mf[i][j] = 1ll * mf[i][j] * ksm(mp[i][j]) % mod;
    }
    _f(i, mn[x] - 1, ht[x] - 1) {
        _f(j, 0, ct - 1) {
            int vp = 0, vf = 0, s = f[son[j]][i] + siz[x] - 1 - siz[son[j]];
            _f(S, premn[ct - 1] - mn[son[j]], preh[ct - 1] - ht[son[j]]) if(mp[j][S]) {
                int ret = 1ll * inv[S + i] * mp[j][S] % mod;
                add(vp, ret), add(vf, 1ll * ret * (s + mf[j][S]) % mod);
            }
            add(p[x][i + 1], 1ll * vp * p[son[j]][i] % mod), add(f[x][i + 1], 1ll * vf * p[son[j]][i] % mod);
        }
        f[x][i + 1] = 1ll * f[x][i + 1] * ksm(p[x][i + 1]) % mod;
        p[x][i + 1] = 1ll * p[x][i + 1] * i % mod;
    }
}

void solve() {
    cin >> n;
    _f(i, 1, n - 1) {
        int u, v; cin >> u >> v;
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }
    _f(i, 0, n) fill(f[i], f[i] + n + 1, 0), fill(p[i], p[i] + n + 1, 0);
    dfs(1, 0);
    int ans = 0;
    _f(i, 0, n) add(ans, 1ll * f[1][i] * p[1][i] % mod);
    cout << ans << '\n';
    _f(i, 1, n) G[i].clear();
}

signed main() {
    file(recollector);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    _f(i, 1, N - 5) inv[i] = ksm(i);
    cin >> c >> tt;
    while(tt--)
    solve();
    return 0;
}