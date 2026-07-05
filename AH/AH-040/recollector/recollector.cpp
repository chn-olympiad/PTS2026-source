#include <bits/stdc++.h>
#define int long long
#define fi first
#define se second
using namespace std;

const int N = 5005,mod = 998244353;

int f[N][N],g[N][N],h1[N][N],h2[N][N],ans[N],sz[N],tmp[N * 2],inv[N * 2],pre[N],suf[N],n,h[N];
vector <int> G[N],T[N];

void clears(){
    for(int i = 0;i <= n;i ++){
        for(int j = 0;j <= n;j ++){
            f[i][j] = g[i][j] = h1[i][j] = h2[i][j] = 0;
        }
        ans[i] = sz[i] = tmp[i] = h[i] = 0;
        G[i].clear();T[i].clear();
    }
}

int fpow(int x,int y){
    int ans = 1;
    while(y){
        if(y & 1) ans = ans * x % mod;
        x = x * x % mod,y >>= 1;
    }return ans;
}

void dfs1(int u,int fa){
    sz[u] = 1;h[u] = 1;
    for(int v : G[u]){
        if(v != fa){
            T[u].push_back(v);
            dfs1(v,u);sz[u] += sz[v];
            h[u] = max(h[u],h[v] + 1);
        }
    }
}

void add(int &x,int y){x += y;if(x >= mod) x -= mod;}

void dp(int u){
    if(T[u].size() == 0){
        f[u][1] = 1;return;
    }
    for(int v : T[u]) dp(v);
    for(int i = 0;i <= T[u].size();i ++){
        memset(h1[i],0,sizeof(h1[i]));
        memset(h2[i],0,sizeof(h2[i]));
    }
    for(int i = 0;i <= sz[T[u][0]];i ++) h1[0][i] = f[T[u][0]][i];
    int sum = sz[T[u][0]];
    for(int i = 1;i < T[u].size();i ++){
        int v = T[u][i];//cout << u << ' ' << v << '\n';
        for(int j = 0;j <= sz[v];j ++){
            for(int k = 0;k <= sum;k ++){
                add(h1[i][j + k],h1[i - 1][k] * f[v][j] % mod);
               // cout << j << ' ' << k << ' ' << h1[i - 1][k] << ' ' << f[v][j] << '\n';
            }
        }sum += sz[v];
    }
    h2[T[u].size()][0] = 1;sum = 0;
    for(int i = T[u].size() - 1;i >= 0;i --){
        int v = T[u][i];
        for(int j = 0;j <= sz[v];j ++){
            for(int k = 0;k <= sum;k ++){
                add(h2[i][j + k],h2[i + 1][k] * f[v][j] % mod);
            }
        }sum += sz[v];
    }

		//for(int i = 0;i <= T[u].size();i ++){
      //  for(int j = 1;j <= sz[u];j ++) cout << u << ' ' << i << ' ' << j << ' ' << h1[i][j] << ' ' << h2[i][j] << '\n';
    //}
    memset(pre,0,sizeof(pre));memset(suf,0,sizeof(suf));
    pre[0] = h[T[u][0]];
    for(int i = 1;i < T[u].size();i ++){
        int v = T[u][i];pre[i] = pre[i - 1] + h[v];
    }
    for(int i = T[u].size() - 1;i >= 0;i --){
        int v = T[u][i];suf[i] = suf[i + 1] + h[v];
    }

    for(int i = 0;i < T[u].size();i ++){
            memset(tmp,0,sizeof(tmp));
        if(i == 0) memcpy(tmp,h2[i + 1],sizeof(tmp));
        else for(int j = 0;j <= pre[i - 1] + 5;j ++){
            for(int k = 0;k <= suf[i + 1] + 5;k ++){
                add(tmp[j + k],h1[i - 1][j] * h2[i + 1][k] % mod);
            }
        }
        int v = T[u][i];
        for(int j = 2;j <= h[v] + 1;j ++){
            for(int k = 0;k <= suf[0] - h[v] + 1;k ++){
                add(f[u][j],f[v][j - 1] * inv[j - 1 + k] % mod * (j - 1) % mod * tmp[k] % mod);
                add(g[u][v],f[v][j - 1] * inv[j - 1 + k] % mod * (j - 1) % mod * tmp[k] % mod);
                //if(f[u][j]) mx[u] = max(mx[u],j);
            }
        }
    }
    //for(int i = 0;i <= sz[u];i ++) cout << u << ' ' << i << ' ' << f[u][i] << '\n';
   // cout << n;
   // for(int i = 1;i <= n;i ++) cout << u << ' ' << i << ' ' << g[u][i] << '\n';
}

void dfs(int u){
    for(int v : T[u]){
        dfs(v);
        add(ans[v],1 - g[u][v] + mod);
    }
}

void dfs2(int u){
    for(int v : T[u]){
         add(ans[v],ans[u]);
        dfs2(v);
    }
}

signed main(){

    ios::sync_with_stdio(0);
    cin.tie(0);

    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    int c,T;cin >> c >> T;
    for(int i = 1;i <= 10000;i ++) inv[i] = fpow(i,mod - 2);

    while(T --){
        cin >> n;clears();
        for(int i = 1;i < n;i ++){
            int u,v;cin >> u >> v;
            G[u].push_back(v);G[v].push_back(u);
        }
        dfs1(1,0);//for(int i = 1;i <= n;i ++) cout << sz[i] << ' ';
        dp(1);
        dfs(1);dfs2(1);
        int sum = 0;
        for(int i = 1;i <= n;i ++) add(sum,ans[i]);cout << sum << '\n';
    }

    return 0;
}
