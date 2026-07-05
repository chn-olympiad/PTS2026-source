#include <bits/stdc++.h>
#define loop(i, a, b) for(int i = (a) ; i <= (b) ; i++)
#define rloop(i, a, b) for(int i = (a) ; i >= (b) ; i--)
#define chkmax(a, b) (a = max(a, b))
#define chkmin(a, b) (a = min(a, b))
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const int N = 5e3 + 5;
const int mod = 998244353;
int n, choose[N], ans, prob, len[N], sum;
vector<int> a[N], son[N];
int fpow(ll a, ll b) {
    ll res = 1;
    for(a %= mod ; b ; (a *= a) %= mod, b >>= 1) if(b & 1) (res *= a) %= mod;
    return res;
}
void dfs1(int u, int f) {
    for(int v : a[u]) {
        if(v == f) continue;
        son[u].push_back(v);
        dfs1(v, u);
    }
}
void dfs3(int u, int now) {
    sum += now;
    if(son[u].size() == 0) {
        len[u] = 1;
        return ;
    }
    int tot = 0, clen;
    for(int v : son[u]) {
        dfs3(v, now + (v != son[u][choose[u]]));
        tot += len[v];
    }
    clen = len[son[u][choose[u]]];
    prob = 1ll * prob * clen % mod * fpow(tot, mod - 2) % mod;
    // cout << u << ' ' << now << ' ' << clen << ' ' << tot << ' ' << prob << '\n';
    len[u] = len[son[u][choose[u]]] + 1;
}
int calc() {
    prob = 1, sum = 0;
    dfs3(1, 0);
    // cout << prob << ' ' << sum << '\n';
    return 1ll * prob * sum % mod;
}
void dfs2(int p) {
    if(p == n + 1) {
        // loop(i, 1, n) cout << choose[i] << " \n"[i == n];
        (ans += calc()) %= mod;
        return ;
    }
    loop(i, 0, max((int)son[p].size() - 1, 0)) {
        choose[p] = i;
        dfs2(p + 1);
    }
}
void subtask1() {
    dfs1(1, 0);
    dfs2(1);
    cout << ans << '\n';
}
void subtask2() {
    cout << 0 << '\n';
}
// -------------------------------
int dp[N][N], dpl[N][N], dpr[N][N], lsum[N], rsum[N], p[N], dep[N], siz[N];
void dfs(int u, int f) {
    int depsum = 0, soncnt = 0;
    dep[u] = siz[u] = 1;
    vector<int> son {0};
    for(int v : a[u]) {
        if(v == f) continue;
        dfs(v, u), soncnt++;
        son.push_back(v);
        chkmax(dep[u], dep[v] + 1);
        siz[u] += siz[v];
        depsum += dep[v];
    }
    if(soncnt == 0) {
        dp[u][1] = 1;
        return ;
    }
    loop(i, 0, soncnt + 1) loop(j, 0, depsum) dpl[i][j] = dpr[i][j] = 0;
    dpl[0][0] = dpr[soncnt + 1][0] = 1;
    int now = 0;
    loop(i, 1, soncnt) {
        loop(j, 0, now) {
            if(dpl[i - 1][j] == 0) continue;
            loop(k, 1, dep[son[i]]) (dpl[i][j + k] += 1ll * dpl[i - 1][j] * dp[son[i]][k] % mod) %= mod;
        }
        lsum[i] = (now += dep[son[i]]);
    }
    now = 0;
    rloop(i, soncnt, 1) {
        loop(j, 0, now) {
            if(dpr[i + 1][j] == 0) continue;
            loop(k, 1, dep[son[i]]) (dpr[i][j + k] += 1ll * dpr[i + 1][j] * dp[son[i]][k] % mod) %= mod;
        }
        rsum[i] = (now += dep[son[i]]);
    }
    lsum[0] = rsum[soncnt + 1] = 0;
    loop(i, 1, soncnt) loop(j, 1, dep[son[i]]) {
        if(dp[son[i]][j] == 0) continue;
        loop(jl, 0, lsum[i - 1]) {
            if(dpl[i - 1][jl] == 0) continue;
            loop(jr, 0, rsum[i + 1]) {
                // cout << u << ' ' << son[i] << ' ' << j << ' ' << jl << ' ' << jr << ' ' << dp[son[i]][j] << ' ' << dpl[i - 1][jl] << ' ' << dpr[i + 1][jr] << '\n';
                int res = 1ll * dp[son[i]][j] * dpl[i - 1][jl] % mod * dpr[i + 1][jr] % mod * j % mod * fpow(j + jl + jr, mod - 2) % mod;
                // cout << res << '\n';
                (dp[u][j + 1] += res) %= mod;
                (p[son[i]] += res) %= mod;
            }
        }
    }
}
void subtask3() {
    loop(i, 1, n) p[i] = 0;
    loop(i, 1, n) loop(j, 0, n) dp[i][j] = 0;
    dfs(1, 0);
    int ans = 0;
    loop(i, 2, n) (ans += 1ll * ((mod + 1 - p[i]) % mod) * siz[i] % mod) %= mod;
    // loop(i, 2, n) cout << p[i] << " \n"[i == n];
    cout << ans << '\n';
}
void solve(int id) {
    cin >> n;
    loop(i, 1, n) a[i].clear(), son[i].clear(), choose[i] = ans = 0;
    loop(i, 1, n - 1) {
        int u, v; cin >> u >> v;
        a[u].push_back(v);
        a[v].push_back(u);
    }
    if(id <= 5) subtask1();
    else if(id <= 7) subtask2();
    else subtask3();
}
signed main() {
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int c, t; cin >> c >> t; while(t--)
    solve(c);
    return 0;
}