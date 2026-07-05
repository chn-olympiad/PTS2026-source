#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 5005, mod = 998244353;
vector<int> e[N];
int E[N], p[N][N], son[N], n, f[2][N * N], ans[N][N], dep[N];
int qpow(int a, int b) {
    int c = 1;
    while(b) {
        if(b & 1) c = (c * a) % mod;
        a = (a * a) % mod; b >>= 1;
    } return c;
} void dfs(int now, int _fa) {
    dep[now] = dep[_fa] + 1;
    if(e[now].size() == 1 && e[now][0] == _fa) {
        //leaf
        p[now][1] = 1; return ; 
    } for(auto x : e[now]) {
        if(x != _fa) dfs(x, now);
    } int cur = 0; 
    for(auto x : e[now]) {
        if(x == _fa) continue;
        son[++cur] = x;
    } int ss = 0; 
    for(int i = 1;i <= cur;i++) {
        int mx = 0;
        for(int j = 1;j <= n;j++)
            if(p[son[i]][j]) mx = max(mx, j);
        ss += mx;
    }
    for(int i = 1;i <= cur;i++) {
        //ji suan e[son[i]]
        for(int k = 0;k <= ss;k++)
            f[0][k] = f[1][k] = 0;
        f[0][0] = 1;
        for(int j = 1;j <= cur;j++) {
            if(j == i) continue; int nj = (j >= i ? j-1 : j);
            for(int k = 0;k <= ss;k++) f[nj % 2][k] = 0;
            for(int k = 1;k <= n;k++) {
                if(p[son[j]][k] == 0) continue; //cout << son[j] << " " << k << " work "<< nj << endl;
                for(int l = ss;l >= k;l--)
                    f[nj % 2][l] = (f[nj % 2][l] + f[(nj+1) % 2][l-k] * p[son[j]][k] % mod) % mod;
            }// cout << nj << endl;for(int k = 0;k <= n * n;k++) cout << f[nj % 2][k] << " \n"[k == n * n];
        }// cout << son[i] << " " << cur << endl;
        // for(int j = 1;j<=n;j++)cout<<p[son[i]][j]<<" \n"[j==n];
        // for(int j=0;j<=n*n;j++)cout<<f[(cur-1)%2][j]<<" \n"[j==n*n];
        // int sum = 0;
        // for(int j = 0;j <= ss;j++) sum = (sum + f[(cur-1) % 2][j]) % mod;
        // assert(sum == 1); 
        for(int j = 1;j <= n;j++)
            for(int k = (cur == 1 ? 0 : 1);k <= ss;k++) 
                if(p[son[i]][j] > 0 && f[(cur+1) % 2][k] > 0)
                    E[son[i]] = (E[son[i]] + j * qpow(j + k, mod-2) % mod * p[son[i]][j] % mod * f[(cur+1) % 2][k] % mod) % mod;
        // cout << E[son[i]] << endl; 
        // cout << endl << endl;
    }for(int i = 1;i <= n;i++) {
        for(int j = 1;j <= cur;j++)
            p[now][i] = (p[now][i] + p[son[j]][i-1] * E[son[j]] % mod) % mod;
    } 
} void dfs2(int now, int _fa) {
    if(now == 1) ans[now][1] = 1/*, cout << now << " " << 0 << " " << ans[now][0] << endl*/;
    else {
        for(int i = 1;i <= n;i++) 
            ans[now][i] = (ans[now][i] + ans[_fa][i] * (1 - E[now] + mod) % mod) % mod,
            ans[now][i+1] = (ans[now][i+1] + ans[_fa][i] * E[now] % mod) % mod;
            // cout << now << " " << i << " " << i+1 << " " << ans[now][i] << " " << ans[now][i+1] << endl;
    } for(auto x : e[now]) if(x != _fa) dfs2(x, now);
} signed main() { 
    freopen("recollector.in", "r", stdin);
    // freopen("ww.out","w",stdout);
    freopen("recollector.out", "w", stdout);
    int C, T; cin >> C >> T; while(T--) {
        cin >> n; bool speA = 1;
        for(int i = 1;i <= n;i++) e[i].clear();
        for(int i = 1, u, v;i < n;i++)
            cin >> u >> v, speA &= (u == i && v == (i+1)),
            e[u].push_back(v), e[v].push_back(u);
        if(speA) { cout << 0 << endl; continue; }
        for(int i = 0;i <= n;i++)
            for(int j = 0;j <= n;j++) p[i][j] = ans[i][j] = 0;
        for(int i = 0;i <= n;i++) E[i] = dep[i] = 0; 
        dfs(1, 0); 
        dfs2(1, 0); int _ans = 0;
        // for(int i = 1;i <= n;i++) cout << E[i] << " \n"[i == n]; 
        for(int i = 1;i <= n;i++)
            for(int j = 0;j <= dep[i];j++)/* cout << ans[i][j] << " \n"[j == dep[i]], */_ans = (_ans + (dep[i] - j) * ans[i][j] % mod) % mod;
        cout << _ans << endl; 
    }
    return 0;
}