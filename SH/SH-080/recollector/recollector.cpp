#include<bits/stdc++.h>
#define pb emplace_back
#define fplus(x, y) (((x) + (y)) % MOD)
#define fmult(x, y) (1LL*(x)*(y) % MOD)
using namespace std;
typedef long long ll;
const ll MOD = 998244353, N = 5005;

namespace IO {
int read() {
    int ret = 0, flag = 1;
    char ch = getchar();
    while(!isdigit(ch)) {
        if(ch == '-') flag = -1;
        ch = getchar();
    }
    while(isdigit(ch)) {
        ret = ret*10 + ch - 48;
        ch = getchar();
    }
    return ret;
}

void print(int x) {
    if(!x) {
        putchar(48);
        return;
    }
    if(x < 0) {
        putchar('-');
        x = -x;
    }
    int stk[20], top = 0;
    for(; x; x /= 10) stk[++top] = x % 10;
    for(; top; --top) putchar(stk[top] + 48);
}
}

using IO::read;
using IO::print;

namespace {
ll c, T, n;
ll f[N][N], g[N][N], h[N][N], tmp[N];
ll sz[N], ans;
vector<ll> e[N];

ll qpow(ll x, ll y) {
    ll ret = 1;
    for(; y; y >>= 1) {
        if(y & 1) ret = fmult(ret, x);
        x = fmult(x, x);
    }
    return ret;
}

void dfs(ll u, ll fa) {
    sz[u] = 1;
    ll lst = 0;
    for(ll v : e[u]) {
        if(v == fa) continue;
        dfs(v, u);
        sz[u] += sz[v];
        
    }
    for(ll v : e[u]) {
        if(v == fa) continue;
        if(!lst) {
            g[v][0] = 1;
            lst = v;
            continue;
        }
        for(ll i = 0; i <= n; ++i) {
            for(ll j = 0; j <= i; ++j) g[v][i] = fplus(g[v][i], fmult(g[lst][j], f[lst][i - j]));
        }
        lst = v;
    }
    reverse(e[u].begin(), e[u].end());
    lst = 0;
    for(ll v : e[u]) {
        if(v == fa) continue;
        if(!lst) {
            h[v][0] = 1;
            lst = v;
            continue;
        }
        for(ll i = 0; i <= n; ++i) {
            for(ll j = 0; j <= i; ++j) h[v][i] = fplus(h[v][i], fmult(h[lst][j], f[lst][i - j]));
        }
        lst = v;
    }
    reverse(e[u].begin(), e[u].end());
    ans = fplus(ans, sz[u] - 1);
    if(e[u].size() - (fa != 0) == 0) f[u][1] = 1; 
    for(ll v : e[u]) {
        if(v == fa) continue;
        memset(tmp, 0, sizeof(tmp));
        for(ll i = 0; i <= n; ++i) {
            for(ll j = 0; j <= i; ++j) tmp[i] = fplus(tmp[i], fmult(g[v][j], h[v][i - j]));
        }
        for(ll i = 0; i <= n; ++i) {
            ll inv = qpow(i, MOD - 2);
            for(ll j = 0; j <= i; ++j) {
                ans = fplus(ans, MOD - fmult(sz[v], fmult(fmult(j, inv), fmult(f[v][j], tmp[i - j]))));
                f[u][j + 1] = fplus(f[u][j + 1], fmult(fmult(j, inv), fmult(f[v][j], tmp[i - j])));
            }
        }
    }
}

void sol() {
    n = read();
    for(ll i = 1; i <= n; ++i) e[i].clear();
    ans = 0;
    memset(f, 0, sizeof(f));
    memset(g, 0, sizeof(g));
    memset(h, 0, sizeof(h));
    for(ll i = 1; i < n; ++i) {
        ll u, v;
        u = read();
        v = read();
        e[u].pb(v);
        e[v].pb(u);
    }
    dfs(1, 0);
    print(ans);
    putchar('\n');
}

void MAIN() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    c = read();
    T = read();
    while(T--) sol();
}
}

int main() {
    MAIN();
    return 0;
}