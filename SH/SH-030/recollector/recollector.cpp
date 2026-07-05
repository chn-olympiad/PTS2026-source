#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back
#define ALL(v) (v).begin(), (v).end()
#define rep(i, a, b) for(ll i = (a); i <= (b); ++i)
#define per(i, a, b) for(ll i = (a); i >= (b); --i)
template <class T>
using Ve = vector<T>;
bool Mbe;
ll read() {
    ll x = 0, f = 1; char ch = getchar();
    while(!isdigit(ch)) {
        if(ch == '-') f = -f;
        ch = getchar();
    }
    while(isdigit(ch)) {
        x = x * 10 + ch - '0';
        ch = getchar();
    }
    return x * f;
}
void write(ll x) {
    if(x < 0) putchar('-'), x = -x;
    if(x > 9) write(x / 10);
    putchar(x % 10 + '0');
}
const ll N = 5e3 + 9, Mod = 998244353;
ll typ, n, fac[N], ifac[N], inv[N], dp[N][N];
ll pw(ll x, ll p) {
    ll res = 1;
    while(p) {
        if(p & 1) res = res * x % Mod;
        x = x * x % Mod, p >>= 1;
    }
    return res;
}
Ve<ll> to[N];
ll len[N], son[N], fa[N], ans, sz[N];
void dfs1(ll x, ll f) {
    fa[x] = f, sz[x] = 1;
    if(f) to[x].erase(find(ALL(to[x]), f));
    len[x] = 1, son[x] = 0;
    for(ll y : to[x]) {
        dfs1(y, x), sz[x] += sz[y];
        if(len[y] + 1 > len[x]) len[x] = len[y] + 1, son[x] = y;
    }
}
ll f[N], g[N], tmp[N];
void dfs2(ll x) {
    if(to[x].empty()) {
        dp[x][1] = 1;
        return ;
    }
    for(ll y : to[x]) dfs2(y);
    f[0] = 1; ll mx = 0;
    for(ll y : to[x]) {
        if(y == son[x]) continue;
        rep(i, 0, mx + len[y]) tmp[i] = 0;
        rep(i, 0, mx) {
            if(!f[i]) continue;
            rep(j, 1, len[y]) {
                if(!dp[y][j]) continue;
                tmp[i + j] = (tmp[i + j] + f[i] * dp[y][j]) % Mod;
            }
        }
        mx += len[y];
        rep(i, 0, mx) f[i] = tmp[i];
    }
    ll y = son[x];
    rep(i, 1, len[y]) {
        if(!dp[y][i]) continue;
        rep(j, 0, mx) {
            if(!f[j]) continue;
            dp[x][i + 1] = (dp[x][i + 1] + dp[y][i] * f[j] % Mod * i % Mod * inv[i + j]) % Mod;
            ans = (ans + dp[y][i] * f[j] % Mod * sz[y] % Mod * j % Mod * inv[i + j]) % Mod;
        }
    }
    rep(i, 0, mx) f[i] = 0;
    mx = 0, f[0] = 1;
    for(ll y : to[x]) {
        rep(i, 0, mx + len[y]) tmp[i] = 0;
        rep(i, 0, mx) {
            if(!f[i]) continue;
            rep(j, 1, len[y]) {
                if(!dp[y][j]) continue;
                tmp[i + j] = (tmp[i + j] + f[i] * dp[y][j]) % Mod;
            }
        }
        mx += len[y];
        rep(i, 0, mx) f[i] = tmp[i];
    }
    for(ll y : to[x]) {
        if(y == son[x]) continue;
        ll iv = pw(dp[y][len[y]], Mod - 2);
        rep(i, 0, mx) tmp[i] = f[i], g[i] = 0;
        per(i, mx, len[y]) {
            ll cof = tmp[i] * iv % Mod;
            g[i - len[y]] = cof;
            per(j, len[y], 1) tmp[i - len[y] + j] = (tmp[i - len[y] + j] - cof * dp[y][j] % Mod + Mod) % Mod;
        }
        rep(j, 0, mx - len[y]) {
            if(!g[j]) continue;
            rep(k, 1, len[y]) {
                if(!dp[y][k]) continue;
                dp[x][k + 1] = (dp[x][k + 1] + dp[y][k] * g[j] % Mod * k % Mod * inv[j + k]) % Mod;
                ans = (ans + dp[y][k] * g[j] % Mod * sz[y] % Mod * j % Mod * inv[j + k]) % Mod;
            }
        }
    }
}
void solve() {
    n = read();
    rep(i, 0, n + 1) to[i].clear();
    rep(i, 0, n + 1) {
        rep(j, 0, n + 1) dp[i][j] = 0;
    }
    fac[0] = 1;
    rep(i, 1, n) fac[i] = fac[i - 1] * i % Mod;
    ifac[n] = pw(fac[n], Mod - 2);
    per(i, n - 1, 0) ifac[i] = ifac[i + 1] * (i + 1) % Mod;
    rep(i, 1, n) inv[i] = ifac[i] * fac[i - 1] % Mod;
    rep(i, 2, n) {
        ll x = read(), y = read();
        to[x].pb(y), to[y].pb(x);
    }
    ans = 0;
    dfs1(1, 0);
    dfs2(1);
    write(ans), putchar('\n');
}
bool Med;
int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cerr << fabs(&Med - &Mbe) / 1048576.0 << "MB\n";
    typ = read(); ll T = read();
    while(T--) solve();
    cerr << "\n" << clock() * 1.0 / CLOCKS_PER_SEC * 1000 << "ms\n";
    return 0;
}
/*
g++ -std=c++14 -O2 -Wall -Wextra recollector.cpp -o recollector && ./recollector
*/