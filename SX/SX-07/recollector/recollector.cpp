#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod = 998244353;
inline int read() {
    int x = 0, f = 1;
    char ch = getchar();
    while(ch < '0' || ch > '9') {
        if(ch == '-')   f = -1;
        ch = getchar();
    }
    while(ch >= '0' && ch <= '9') {
        x = (x << 3) + (x << 1) + ch - '0';
        ch = getchar();
    }
    return x * f;
}
inline int qp(int x, int y) {
    int res = 1;
    while(y) {
        if(y & 1)   res = res * x % mod;
        x = x * x % mod;
        y >>= 1;
    }
    return res;
}
inline void Add(int &x, int y) {
    x += y;
    if(x >= mod)    x -= mod;
    return;
}
int n, Ans[5005], f[5005][5005], G[5005][5005], head[5005], tail[10005], nxt[10005], tot, dep[5005], siz[5005], inv[5005], now[5005];
vector<int> son[5005];
inline void add_edge(int u, int v) {
    tail[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
    tail[++tot] = u;
    nxt[tot] = head[v];
    head[v] = tot;
    return;
}
void dfs(int x, int fa) {
    dep[x] = 1;
    siz[x] = 1;
    for(int i = head[x]; i; i = nxt[i]) {
        int ed = tail[i];
        if(ed == fa)    continue;
        dfs(ed, x);
        son[x].push_back(ed);
        dep[x] = max(dep[x], dep[ed] + 1);
        siz[x] += siz[ed];
    }
    return;
}
inline void solveg(int *g, int y, int d) {
    for(int k = now[d] + 1; k <= now[d] + dep[y]; ++k)  g[k] = 0;
    for(int k = now[d] + dep[y]; k >= 0; --k) {
        g[k] = 0;
        for(int len = 1; len <= min(k, dep[y]); ++len) {
            g[k] = (g[k] + g[k - len] * f[y][len] % mod);
            if(g[k] >= mod) g[k] -= mod;
        }
    }
    now[d] += dep[y];
    return;
}
inline void getans(int *g, int x, int ed, int d) {
    for(int len = 1; len <= dep[ed]; ++len) {
        if(!f[ed][len]) continue;
        for(int sum = 0; sum <= now[d]; ++sum) {
            if(!g[sum]) continue;
            int res = f[ed][len] * g[sum] % mod * len % mod * inv[sum + len] % mod;
            Add(Ans[ed], res);
            Add(f[x][len + 1], res);
        }
    }
    return;
}
inline void solve(int x, int l, int r, int d) {
    if(l == r) {
        getans(G[d - 1], x, son[x][l], d - 1);
        return;
    }
    int mid = l + r >> 1;
    now[d] = now[d - 1];
    for(int i = 0; i <= now[d]; ++i) {
        G[d][i] = G[d - 1][i];
    }
    for(int i = l; i <= mid; ++i) {
        solveg(G[d], son[x][i], d);
    }
    solve(x, mid + 1, r, d + 1);
    now[d] = now[d - 1];
    for(int i = 0; i <= now[d]; ++i) {
        G[d][i] = G[d - 1][i];
    }
    for(int i = mid + 1; i <= r; ++i) {
        solveg(G[d], son[x][i], d);
    }
    solve(x, l, mid, d + 1);
    return;
}
void dfs2(int x, int fa) {
    if(dep[x] == 1) {
        f[x][1] = 1;
        return;
    }
    for(int i = head[x]; i; i = nxt[i]) {
        int ed = tail[i];
        if(ed == fa)    continue;
        dfs2(ed, x);
    }
    G[0][0] = 1;
    now[0] = 0;
    solve(x, 0, son[x].size() - 1, 1);
    return;
}
void work() {
    tot = 0;
    memset(head, 0, sizeof head);
    n = read();
    for(int i = 1; i <= n; ++i) {
        son[i].clear();
    }
    for(int i = 2; i <= n; ++i) {
        int u = read(), v = read();
        add_edge(u, v);
    }
    dfs(1, 0);
    dep[0] = n;
    for(int i = 0; i <= n; ++i) {
        for(int j = 0; j <= dep[i]; ++j) {
            f[i][j] = 0;
        }
    }
    dfs2(1, 0);
    int ans = 0;
  //  for(int i = 1; i <= n; ++i) {
    //    for(int j = 0; j <= dep[i]; ++j) {
  //          cout<<f[i][j]<<" ";
  //      }
  //      cout<<endl;
  //  }
    for(int i = 2; i <= n; ++i) {
        Ans[i] = mod + 1 - Ans[i];
        if(Ans[i] >= mod)   Ans[i] -= mod;
        Add(ans, Ans[i] * siz[i] % mod);
    }
    for(int i = 1; i <= n; ++i) Ans[i] = 0;
    printf("%lld\n", ans);
    return;
}
signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    for(int i = 0; i <= 5000; ++i) {
        inv[i] = qp(i, mod - 2);
    }
    int Tesc = read(), T = read();
    while(T--) {
        work();
    }
    return 0;
}
//recollector