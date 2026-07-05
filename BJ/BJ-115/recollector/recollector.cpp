#include <iostream>
#include <vector>
using namespace std;
//#define int long long
const int N = 5005, mod = 998244353;
int n, ans, dep[N], mxdep[N], siz[N], inv[N], ssz[N];
int dp[N][N], he[N][N], hf[N][N], siz1[N][N], siz2[N][N], g[N];
vector<int> G[N], son[N];
int ksm(int x, int y) {
    int as = 1;
    while(y) {
        if(y & 1) as = 1ll * as * x % mod;
        x = 1ll * x * x % mod, y >>= 1;
    }
    return as;
}
void dfs(int u, int fa) {
    mxdep[u] = 1, dep[u] = dep[fa] + 1, siz[u] = 1;
    for(int v : G[u]) {
        if(v == fa) continue;
        dfs(v, u);
        son[u].push_back(v);
        mxdep[u] = max(mxdep[u], mxdep[v] + 1);
        siz[u] += siz[v], siz[u] %= mod;
    }
    ssz[u] = son[u].size();
    if(u != 1) ans = (ans + siz[u]) % mod;
    //random_shuffle(son[u].begin(), son[u].end());
}
void dfs1(int u, int fa) {
    if(!ssz[u]) {
        dp[u][1] = 1;
        return;
    }
    for(int v : son[u]) dfs1(v, u);
    siz1[u][0] = siz2[u][ssz[u]] = 0;
    he[0][0] = hf[ssz[u]][0] = 1;
    //cout << he[1][1] << "\n";
    for(int x = 0; x < ssz[u]; x++) {
        int v = son[u][x];
        for(int i = 0; i <= siz1[u][x]; i++) for(int j = 0; j <= mxdep[v]; j++) he[x + 1][i + j] = (he[x + 1][i + j] + 1ll * dp[v][j] * he[x][i] % mod) % mod;
        siz1[u][x + 1] = siz1[u][x] + mxdep[v];
    }
    for(int x = ssz[u] - 1; x >= 0; x--) {
        int v = son[u][x];
        for(int i = 0; i <= siz2[u][x + 1]; i++) for(int j = 0; j <= mxdep[v]; j++) hf[x][i + j] = (hf[x][i + j] + 1ll * dp[v][j] * hf[x + 1][i] % mod) % mod;
        siz2[u][x] = siz2[u][x + 1] + mxdep[v];
    }
    for(int x = 0; x < ssz[u]; x++) {
        int v = son[u][x];
        for(int i = 0; i <= siz1[u][x]; i++) for(int j = 0; j <= siz2[u][x + 1]; j++) g[i + j] = (g[i + j] + 1ll * he[x][i] * hf[x + 1][j] % mod) % mod;
        for(int i = 0; i <= mxdep[v]; i++) {
            for(int j = 0; j <= siz1[u][x] + siz2[u][x + 1]; j++) {
                int tp = 1ll * i * inv[i + j] % mod * dp[v][i] % mod * g[j] % mod;
                //cout << u << " " << v << " " << i << " " << j << " " << tp << " " << siz[v] << "\n";
                dp[u][i + 1] = (dp[u][i + 1] + tp) % mod, ans = (ans + mod - 1ll * tp * siz[v] % mod) % mod;
            }
        }
        for(int j = 0; j <= siz1[u][x] + siz2[u][x + 1]; j++) g[j] = 0;
    }
    for(int x = 0; x <= ssz[u]; x++) {
        for(int i = 0; i <= siz1[u][x + 1]; i++) he[x + 1][i] = 0;
        for(int i = 0; i <= siz2[u][x]; i++) hf[x][i] = 0;
        siz1[u][x + 1] = siz2[u][x] = 0;
    }
}
void solve() {
    scanf("%d", &n), ans = 0;
    for(int i = 1; i <= n; i++) {
        G[i].clear(), son[i].clear(), ssz[i] = siz[i] = 0;
        for(int j = 0; j <= n; j++) dp[i][j] = he[i][j] = hf[i][j] = siz1[i][j] = siz2[i][j] = 0;
    }
    for(int i = 1, u, v; i < n; i++) {
        scanf("%d%d", &u, &v);
        G[u].push_back(v);
        G[v].push_back(u);
    }
    dfs(1, 0);
    dfs1(1, 0);
    printf("%d\n", ans);
}
signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    //freopen("1.out", "w", stdout);
    //cout << (7ll *ksm(10, mod - 2) % mod) << "\n";
    // 0;
    for(int i = 1; i <= 5000; i++) inv[i] = ksm(i, mod - 2);
    int cc, T;
    scanf("%d%d", &cc, &T);
    while(T--) solve();
    return 0;
}
