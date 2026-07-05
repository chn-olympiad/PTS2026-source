#include<iostream>
#include<cstdio>
#include<vector>
#include<cstring>
#include<queue>
#include<map>
#include<set>
#include<bitset>
#include<algorithm>
#define int long long
#define fopen(x) freopen(x".in", "r", stdin); freopen(x".out", "w", stdout);
#define pii pair<int, int>
#define fi first
#define se second
#define maxn 5005

using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;

const int mod = 998244353;

int n, h[maxn], en, siz[maxn], f[maxn][maxn], g[maxn][maxn], t[maxn], z[maxn];

int inv[1048576];

int ans;

inline int qpow(int x, int y) {
    int xum = 1;
    while(y) {
        if(y & 1) (xum *= x) %= mod;
        (x *= x) %= mod;
        y >>= 1;
    }
    return xum;
}

struct Edge {
    int u, v, next;
} e[maxn * 2];
void add(int u, int v) {
    e[en] = (Edge){ u, v, h[u] }; h[u] = en++;
}

void clr() {
    memset(h, 0xff, sizeof(h));
    memset(g, 0, sizeof(g));
    memset(f, 0, sizeof(f));
    en = ans = 0;
}

void dfs(int r, int fa = 0) {
    siz[r] = 1;
    g[r][0] = 1;
    for(int j = h[r]; ~j; j = e[j].next) {
        int v = e[j].v;
        if(v == fa) continue;
        dfs(v, r);
    }
    for(int j = h[r]; ~j; j = e[j].next) {
        int v = e[j].v;
        if(v == fa) continue;
        memset(t, 0, sizeof(t));
        for(int p = 0; p <= siz[r]; p++) {
            for(int q = 0; q <= siz[v]; q++) {
                (t[p + q] += g[r][p] * f[v][q]) %= mod;
            }
        }
        siz[r] += siz[v];
        for(int i = 0; i <= siz[r]; i++) g[r][i] = t[i];
    }

    for(int j = h[r]; ~j; j = e[j].next) {
        int v = e[j].v;
        if(v == fa) continue;
        memset(z, 0, sizeof(z));
        memset(t, 0, sizeof(t));
        for(int i = 0; i <= siz[r]; i++) t[i] = g[r][i];
        int P = siz[r], Q = siz[v];
        while(!f[v][Q] && Q > 0) Q--;
        while(!g[r][P] && P > 0) P--;
        if(P < Q) {
            cout << "??\n";
            exit(0);
        }
        P -= Q;
        for(int p = P; p >= 0; p--) {
            z[p] = t[p + Q] * qpow(f[v][Q], mod - 2) % mod;
            for(int q = Q; q >= 0; q--) {
                (t[p + q] -= z[p] * f[v][q]) %= mod;
            }
        }
        for(int p = 0; p <= P; p++) {
            for(int q = 0; q <= Q; q++) {
                int zfi = z[p] * f[v][q] % mod * inv[p + q] % mod;
                (ans += p * zfi % mod * siz[v]) %= mod;
                (f[r][q + 1] += q * zfi) %= mod;
            }
        }
    }
    // cout << "f g @ " << r << endl;
    if(siz[r] == 1) f[r][1] = 1;
    // for(int i = 0; i <= siz[r]; i++) cout << f[r][i] << ' '; cout << endl;
    // for(int i = 0; i <= siz[r]; i++) cout << g[r][i] << ' '; cout << endl;
}

void work() {
    clr();
    cin >> n;
    for(int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    dfs(1);
    cout << (ans + mod) % mod << '\n';
}

signed main() {

    // int st = clock();

    fopen("recollector");

    ios::sync_with_stdio(false); cin.tie(0);

    inv[1] = 1;
    for(int i = 2; i < 1048576; i++) inv[i] = (mod - mod / i) * inv[mod % i] % mod;

    int cid, _ = 1; cin >> cid >> _; while(_--) work();

    // cerr << (1.0 * (clock() - st) / CLOCKS_PER_SEC) << '\n';
}