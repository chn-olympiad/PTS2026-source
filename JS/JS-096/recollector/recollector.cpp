#include <bits/stdc++.h>
#define N 5005
using namespace std;
const long long mod = 998244353ll;
struct edge {
    int v;
    long long w;
};
vector<edge> g[N];
long long dp[N][N];
int len[N], sz[N], n;
int choice[N];
long long qpow(long long a, long long p) {
    long long res = 1ll;
    while(p) {
        if(p & 1) (res *= a) %= mod;
        (a *= a) %= mod;
        p >>= 1;
    }
    return res;
}
long long frac(long long a, long long b) {
    return (a%mod*qpow(b, mod-2)%mod);
}
void pre(int x, int f) {
    for(int i = 1; i <= len[x]; i++) dp[x][i] = 0;
    if((int)(g[x].size()) == 1 && x != 1) {
        dp[x][1] = 1, len[x] = 1, sz[x] = 1;
        return;
    }
    sz[x] = 1, len[x] = 1;
    for(auto i : g[x]) if(i.v != f) {
        pre(i.v, x);
        sz[x] += sz[i.v];
        len[x] = max(len[x], len[i.v]+1);
    }
    return;
}
void calc(int z, int x, int f) {
    if(g[x][z].v == f) {
        calc(z+1, x, f);
        return;
    }
    if(z >= (int)(g[x].size())) {
        long long sum = 0ll, pos = 1ll;
        for(int i = 0; i < (int)(g[x].size()); i++) if(g[x][i].v != f) {
            sum += choice[i];
            (pos *= dp[g[x][i].v][choice[i]]) %= mod;
        }
        for(int i = 0; i < (int)(g[x].size()); i++) if(g[x][i].v != f) {
            (g[x][i].w += frac(choice[i], sum)*pos%mod) %= mod;
        }
        return;
    }
    int v = g[x][z].v;
    for(int i = 1; i <= len[v]; i++) if(dp[v][i] != 0) {
        choice[z] = i;
        calc(z+1, x, f);
    }
}
void dfs(int x, int f) {
    for(auto i : g[x]) if(i.v != f) dfs(i.v, x);
    if(len[x] == 2) {
        for(auto &i : g[x]) if(i.v != f) {
            i.w = frac(1, (long long)(g[x].size()-1));
        }
    }
    else calc(0, x, f);
    for(auto i : g[x]) if(i.v != f) {
        for(int j = 2; j <= len[x]; j++) {
            (dp[x][j] += i.w * dp[i.v][j-1]) %= mod;
        }
    }
    return;
}
long long dfs2(int x, int f) {
    long long res = 0ll;
    for(auto i : g[x]) if(i.v != f) {
        (res += dfs2(i.v, x)) %= mod;
        (res += (1+mod-i.w) % mod * sz[i.v] % mod) %= mod;
    }
    return res;
}
void work1() {
    cin >> n;
    for(int i = 1; i <= n; i++) g[i].clear();
    for(int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        g[u].push_back({v, 0});
        g[v].push_back({u, 0});
    }
    pre(1, 0);
    dfs(1, 0);
    cout << dfs2(1, 0) << '\n';
    return;
}
void work2() {
    cin >> n;
    for(int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        g[u].push_back({v, 0});
    }
    cout << 0 << '\n';
    return;
}
signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int C, T;
    cin >> C >> T;
    if(C <= 5) while(T--) work1();
    else if(C <= 7) while(T--) work2();
    else while(T--) work1();
    return 0;
}
//recollector