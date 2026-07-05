#include <bits/stdc++.h>
#define int long long
using namespace std;
bool Mbeg;
const int P(998244353);
template<int P>
struct modint {
    static inline int D(int x) {return x >= P ? x-P : x;}
    int v;
    modint(int v=0) : v(D(v%P+P)) {}
    typedef modint m;
    static inline m R(int x) {m v; return v.v=x,v;}
    friend inline m operator+(m x, m y) {return R(D(x.v+y.v));}
    friend inline m operator-(m x, m y) {return R(D(x.v-y.v+P));}
    friend inline m operator*(m x, m y) {return R(1ull*x.v*y.v%P);}
    friend inline m operator^(m x, int p) {m r=1; for (; p; p >>= 1, x = x * x) if (p & 1) r = r * x; return r;}
    friend inline m operator~(m x) {return x^(P-2);}
    friend inline m operator/(m x, m y) {return x*~y;}
    friend inline m&operator+=(m&x, m y) {return x=x+y;}
    friend inline m&operator-=(m&x, m y) {return x=x-y;}
    friend inline m&operator*=(m&x, m y) {return x=x*y;}
    friend inline m&operator^=(m&x, int y) {return x=x^y;}
    friend inline m&operator/=(m&x, m y) {return x=x/y;}
};
typedef modint<P> mint;
const int N(5005);
int n, sz[N], le[N], tsz[N];
vector<int> G[N];
mint dp[N][N], tmp[N], t2[N], ans;
mint E[N][N], fac[N], ifac[N], inv[N];
void init(int x) {
    fac[0] = 1;
    for (int i = 1; i <= x; i++) fac[i] = fac[i - 1] * i;
    ifac[x] = ~fac[x];
    for (int i = x; i; i--) ifac[i - 1] = ifac[i] * i;
    for (int i = 1; i <= x; i++) inv[i] = ifac[i] * fac[i - 1];
}
void dfs(int u, int f=0) {
    sz[u] = 0, le[u] = tsz[u] = 1;
    dp[u][0] = 1;
    for (auto &v: G[u]) {
        if (v == f) continue;
        dfs(v, u);
        for (int i = 0; i <= sz[u] + le[v]; i++) tmp[i] = 0;
        for (int i = 0; i <= sz[u]; i++) {
            for (int j = 1; j <= le[v]; j++) {
                tmp[i + j] += dp[u][i] * E[v][j];
            }
        }
        sz[u] += le[v];
        tsz[u] += tsz[v];
        le[u] = max(le[u], le[v] + 1);
        for (int i = 0; i <= sz[u]; i++) dp[u][i] = tmp[i];
    }
    for (auto &v: G[u]) {
        if (v == f) continue;
        memcpy(t2, dp[u], sizeof t2);
        memset(tmp, 0, sizeof tmp);
        mint invv = 1 / E[v][le[v]];
        for (int i = sz[u]; i >= le[v]; i--) {
            tmp[i - le[v]] = t2[i] * invv;
            for (int j = i; j >= i - le[v]; j--) {
                t2[j] -= tmp[i - le[v]] * E[v][j - i + le[v]];
            }
        }
        for (int i = 1; i <= le[v]; i++) {
            for (int j = 0; j <= sz[u] - le[v]; j++) {
                mint val = i * inv[i + j] * E[v][i] * tmp[j];
                E[u][i + 1] += val;
                ans -= tsz[v] * val;
            }
        }
    }
    if (le[u] == 1) {
        E[u][1] = 1;
    }
}
void work(int kase, int tid) {
    cin >> n;
    for (int i = 1; i <= n; i++) G[i].clear();
    for (int i = 1; i < n; i++) {
        int x, y;
        cin >> x >> y;
        G[x].emplace_back(y);
        G[y].emplace_back(x);
    }
    for (int i = 1; i <= n; i++) sz[i] = le[i] = tsz[i] = 0;
    memset(dp, 0, sizeof dp);
    memset(E, 0, sizeof E);
    ans = 0;
    dfs(1);
    for (int i = 2; i <= n; i++) ans += tsz[i];
    cout << ans.v << '\n';
}
bool Med;
signed main() {
    cin.tie(0), cout.tie(0)->sync_with_stdio(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int c, T;
    cin >> c >> T;
    init(N-5);
    clock_t cl = clock();
    for (int i = 1; i <= T; i++) work(c, i);
    cerr << (clock()-cl)*1.0/CLOCKS_PER_SEC << "s\n";
    cerr << (&Med-&Mbeg)*1.0/1024/1024 << " MB\n";
    return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
