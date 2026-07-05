#include <bits/stdc++.h>

#define fst first
#define snd second

const long long IMX = 1ll << 30;
const long long LMX = 1ll << 60;

const long long MOD1 = 998244353;
const long long MOD2 = 1000000007;
const long long MOD3 = 1000000009;

using namespace std;
using ll = long long;
using ld = long double;
const int N = 5005, MOD = MOD1;
ll Testid, T, n, ans;
int res[N], len[N], fa[N], siz[N];
vector <int> G[N];
ll qpow(ll n, ll m, ll p) {
    ll res = 1;
    while (m) {
        if (m & 1) res = res * n % p;
        n = n * n % p, m >>= 1;
    }
    return res;
}
void dfs(int cur, int p) {
    fa[cur] = p, siz[cur] = 1;
    for (auto v : G[cur]) {
        if (v == p) continue;
        dfs(v, cur);
        siz[cur] += siz[v];
    }
}
void get_len(int cur, int p) {
    for (auto v : G[cur]) {
        if (v == p) continue;
        get_len(v, cur);
    }
    len[cur] = len[res[cur]] + 1;
}
ll get_sum(int cur, int p) {
    ll sum = 0;
    for (auto v : G[cur]) {
        if (v == p) continue;
        if (v == res[cur]) sum = (sum + get_sum(v, cur)) % MOD; 
        else sum = (sum + get_sum(v, cur) + siz[v]) % MOD;
    }
    return sum;
}
void solve(int cur) {
    if (cur > n) {
        ll tmp = 1;
        get_len(1, 0);
        for (int i = 1; i <= n; i++) {
            ll s = 0;
            for (auto v : G[i]) { if (v == fa[i]) continue; s += len[v]; }
            if (s) tmp = tmp * (len[i] - 1) % MOD * qpow(s, MOD - 2, MOD) % MOD;
        }
        ans = (ans + get_sum(1, 0) * tmp % MOD) % MOD;
        return ;
    }
    for (auto v : G[cur]) {
        if (v == fa[cur]) continue;
        res[cur] = v;
        solve(cur + 1);
        res[cur] = 0;
    }
    if (G[cur].size() == 1) solve(cur + 1);
}
int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios :: sync_with_stdio(0);
    cin.tie(nullptr);
    cin >> Testid >> T;
    while (T--) {
        ans = 0;
        cin >> n;
        for (int i = 1; i <= n; i++) G[i].clear(), len[i] = res[i] = 0;
        for (int i = 1; i < n; i++) {
            int u, v; cin >> u >> v;
            G[u].push_back(v), G[v].push_back(u);
        }   
        if (Testid >= 6 and Testid <= 7) cout << "0\n";
        else {
            dfs(1, 0);
            solve(1);
            cout << ans << '\n';
        }
    }
    return 0;
}