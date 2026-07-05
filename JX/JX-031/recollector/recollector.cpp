#include<bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i, l, r) for(int i = (l); i <= (r); i ++)
#define per(i, r, l) for(int i = (r); i >= (l); i --)
const int N = 2010, mod = 998244353;
int C, T, n, f[N][N], g[N][N], dep[N], fl[N], c[N][N], s[N][N], ji[N][N], sz[N], ans;
vector<int> G[N];
void add(int &x, int y){x += y;if(x >= mod)x -= mod;}
int inv(int a, int b = mod - 2){
    int ans = 1;
    while(b){
        if(b & 1)ans = ans * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return ans;
}
void dfs(int x, int fa){
    dep[x] = dep[fa] + 1, sz[x] = 1, fl[x] = 0;
    if(G[x].size() == 1 && x != 1){
        f[x][1] = 0, g[x][1] = 1, fl[x] = 1;
        return;
    }
    for(auto i : G[x]){
        if(i == fa)continue;
        dfs(i, x);
        sz[x] += sz[i];
        fl[x] = max(fl[x], fl[i] + 1);
    }
    for(auto i : G[x]){
        if(i == fa)continue;
        int now = 0, ss = 0;
        rep(i, 0, fl[x])c[0][i] = s[0][i] = 0, ji[0][i] = 0;
        c[0][0] = ji[0][0] = 1;
        for(auto j : G[x]){
            if(j == fa || j == i)continue;
            now ++, ss += fl[j];
            rep(a, 1, fl[x]){
                c[now][a] = c[now - 1][a], s[now][a] = s[now - 1][a], ji[now][a] = ji[now - 1][a];
                rep(b, 1, min(a, fl[j]))
                    if(g[j][b] != 0)
                    add(c[now][a], c[now - 1][a - b] % mod),
                    add(s[now][a], (s[now - 1][a - b] + f[j][b] * c[now - 1][a - b]) % mod),
                    add(ji[now][a], ji[now - 1][a - b] * g[j][b] % mod);
            }
        }
        rep(a, 2, fl[x])rep(b, 1, ss)
            add(f[x][a], ((f[i][a - 1] % mod + sz[i]) * c[now][b] % mod + s[now][b]) % mod * g[i][a - 1] % mod * ji[now][b] % mod * (a - 1) % mod * inv(a - 1 + b) % mod),
            add(g[x][a], g[i][a - 1] * (a - 1) % mod * inv(a - 1 + b) % mod * ji[now][b] % mod);
    }
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> C >> T;
    while(T --){
        ans = 0;
        cin >> n;
        rep(i, 1, n){
            G[i].clear();
            rep(j, 0, n)f[i][j] = g[i][j] = 0;
        }
        rep(i, 2, n){
            int u, v;
            cin >> u >> v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        dep[0] = -1;
        dfs(1, 0);
        rep(i, 1, n)add(ans, (dep[i] - f[1][i] + mod) % mod);
        cout << ans << '\n';
        // rep(i, 1, n)cout << g[1][i] << ' ';
        // cout << '\n';
    }
    return 0;
}