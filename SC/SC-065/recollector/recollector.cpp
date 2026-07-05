#include<bits/stdc++.h>
using namespace std;
const int N = 5010, mod = 998244353;
int c, T;
int n, siz[N], dep[N];
int mxdep[N], l[N], mndep[N], f[N][N];
int inv[N];
vector<int> g[N];

int qpow(int x, int y){
    int res = 1;
    while(y){
        if(y & 1) res = 1ll * res * x % mod;
        y >>= 1, x = 1ll * x * x % mod;
    }
    return res;
}

void init(){
    for(int i = 1; i <= 5000; i++) inv[i] = qpow(i, mod - 2);
}

void add(int &x, int y){
    x += y, x = (x >= mod) ? x - mod : x;
}

int modint(int x){
    return x >= mod ? x - mod : x;
}

void pre_dfs(int u, int fa){
    siz[u] = 1, dep[u] = dep[fa] + 1, mxdep[u] = dep[u];
    mndep[u] = 1e9;
    for(int v : g[u]){
        if(v == fa) continue;
        pre_dfs(v, u), siz[u] += siz[v], mxdep[u] = max(mxdep[u], mxdep[v]);
        mndep[u] = min(mndep[u], mndep[v] + 1);
    }
    if(mndep[u] == 1e9) mndep[u] = 1; 
    l[u] = mxdep[u] - dep[u] + 1;
}

namespace BF{
    int s[N], len[N], leaf[N], tot, res = 0, sum = 0, ivl = 1;
    int l[N]; vector<int> son[N];
    void pre_d(int u, int fa){
        for(int v : g[u]) if(v != fa) son[u].push_back(v), pre_d(v, u);
        leaf[u] = (son[u].size() == 0) ? 1 : 0;
    }
    void calc(int u, int fa){
        if(!s[u]) return len[u] = 1, void();
        int L = 0; for(int v : g[u]) if(v != fa) calc(v, u), L += len[v];
        len[u] = len[s[u]] + 1, add(sum, siz[u] - siz[s[u]] - 1), ivl = 1ll * ivl * len[s[u]] % mod * inv[L] % mod;
    }
    void dfs(int step){
        if(step == tot + 1){
            sum = 0, ivl = 1, calc(1, 0);
            add(res, 1ll * sum * ivl % mod); return ;
        }
        int cur = l[step];
        for(int v : son[cur]) s[cur] = v, dfs(step + 1);
    }
    void solve(){
        for(int i = 1; i <= n; i++) son[i].clear(), s[i] = 0;
        pre_d(1, 0); res = tot = 0;
        for(int i = 1; i <= n; i++)
            if(!leaf[i]) l[++tot] = i;
        dfs(1);
        cout << res << endl;
    }
}

void solve(){
    cin >> n;
    for(int i = 1; i <= n; i++) g[i].clear();
    for(int i = 1; i < n; i++){
        int u, v; cin >> u >> v;
        g[u].push_back(v), g[v].push_back(u);
    }
    pre_dfs(1, 0);
    if(n <= 20){
        BF::solve();
        return ;
    }
    cout << 0 << endl;
}

signed main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> c >> T; init();
    while(T--) solve();
    return 0;
}