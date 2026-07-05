#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MAXN=5100,mod=998244353;
int n;
vector<int> p[MAXN];
int dp[MAXN][MAXN],f[MAXN],h[MAXN],siz[MAXN],inv[MAXN];
int qpow(int x, int y) {
    return (!y ? 1 : (y%2 ? x : 1)*qpow(x*x%mod,y/2)%mod);
}
void dfs(int u, int fa) {
    if (p[u].size()==1) {
        dp[u][1]=1;
        h[u]=1;
    }
    siz[u]=1;
    vector<int> son;
    for (int v : p[u]) {
        if (v!=fa) {
            dfs(v,u);
            h[u]=max(h[u],h[v]+1);
            siz[u]+=siz[v];
            son.push_back(v);
        }
    }
    for (int v : son) {
        vector<int> g(n+1),gg(n+1);
        g[0]=1;
        for (int x : son) {
            if (x!=v) {
                for (int j=0; j<=h[x]; j++) {
                    for (int i=0; i+j<=siz[u]; i++) {
                        (gg[i+j]+=g[i]*dp[x][j]%mod)%=mod;
                    }
                }
                for (int i=0; i<=siz[u]; i++) {
                    g[i]=gg[i];
                    gg[i]=0;
                }
            }
        }
        for (int o=1; o<=h[v]; o++) {
            for (int i=0; i<=siz[u]; i++) {
                (dp[u][o+1]+=dp[v][o]*o%mod*inv[o+i]%mod*g[i]%mod)%=mod;
                (f[v]+=dp[v][o]*o%mod*inv[o+i]%mod*g[i]%mod)%=mod;
            }
        }

    }
}
void solve() {
    cin >> n;
    for (int i=1,u,v; i<n; i++) {
        cin >> u >> v;
        p[u].push_back(v);
        p[v].push_back(u);
    }
    dfs(1,0);
    int ans=0;
    for (int i=2; i<=n; i++) {
        //cout << f[i] << " ";
        (ans+=(siz[i]-f[i]%mod*siz[i]%mod+mod)%mod)%=mod;
    }
    //cout << "\n";
    for (int i=1; i<=n; i++) {
        p[i].clear();
        siz[i]=h[i]=f[i]=0;
        for (int j=0; j<=n; j++) {
            dp[i][j]=0;
        }
    }
    cout << ans<< "\n";
}
signed main() {
    freopen("recollector6.in","r",stdin);
   // freopen("recollector.out","w",stdout);
     ios::sync_with_stdio(0);
    cin.tie(0);
    int C,T=1;
    cin >> C >> T;
    for (int i=1; i<=5000; i++) {
        inv[i]=qpow(i,mod-2);
    }
    while (T--) {
        solve();
    }
    return 0;
}
/*
18
16 13
3 6
9 1
2 1
12 1
11 4
7 17
8 6
8 12
2 4
11 17
14 15
5 6
10 7
7 13
13 14
18 8
*/
