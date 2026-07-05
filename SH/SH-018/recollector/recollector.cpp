#include<bits/stdc++.h>
using namespace std;
#define int long long

const int mod = 998244353;
const int N = 5010;
int n, sz[N], f[N][N], g[N][N], h[N][N], ans, mxd[N], inv[N];

vector<int> mp[N];

inline int qpow(int x,int y){
    int res = 1;
    while(y){
        if(y&1) res = res*x%mod;
        x=x*x%mod;
        y >>= 1;
    }
    return res;
}

void polymul(int *f,int *g,int szf,int szg){
    // cout << szf << " " << szg << "\n";
    for(int i = szf; i >= 0; i--){
        if(f[i])
            for(int j = 1; j <= szg; j++)
                f[i+j] = (f[i+j]+f[i]*g[j])%mod;
        f[i] = 0;
    }
}

void polyinv(int *f,int *g,int szf,int szg,int *h){
    int st = 0;
    for(st = 0; st <= szg; st++)
        if(g[st] != 0) break;
    int inv = qpow(g[st],mod-2);
    for(int i = 0; i <= szf-st; i++)
        h[i] = f[i+st];
    for(int i = 0; i <= szf-szg; i++){
        int sq = h[i]*inv%mod;
        h[i] = sq;
        if(!sq) continue;
        for(int j = st+1; j <= szg; j++){
            h[i+j-st] = (h[i+j-st]-sq*g[j])%mod+mod;
            h[i+j-st] = (h[i+j-st]>=mod?h[i+j-st]-mod:h[i+j-st]);
        }
    }
}

void dfs(int x,int fa){
    f[x][0] = 1;
    sz[x] = 1;
    mxd[x] = 1;
    if(mp[x].size() == 1 && x != 1){
        g[x][1] = 1;
        return;
    }
    for(auto v : mp[x]){
        if(v == fa) continue;
        dfs(v,x);
        polymul(f[x],g[v],mxd[x],mxd[v]);
        sz[x] += sz[v];
        mxd[x] += mxd[v];
    }
    for(auto v : mp[x]){
        if(v == fa) continue;
        polyinv(f[x],g[v],mxd[x],mxd[v],h[v]);
        for(int i = 1; i <= mxd[v]; i++){
            if(g[v][i] == 0) continue;
            for(int j = 0; j <= mxd[x]-mxd[v]; j++){
                int P = g[v][i]*h[v][j]%mod*inv[i+j]%mod*i%mod;
                g[x][i+1] = (g[x][i+1]+P)%mod;
                ans = (ans+P*(sz[x]-sz[v]-1))%mod;
            }
        }//O(sz[v]*sz[x]) -> O(sz[v]*n)
    }
    mxd[x] = 1;
    for(auto v : mp[x]){
        if(v == fa) continue;
        mxd[x] = max(mxd[x],mxd[v]+1);
    }
}

void tst(){


        for(int i = 1; i <= n; i++,cout << "\n"){
            for(int j = 1; j <= n; j++){
                cout << f[i][j] << " ";
            }
        }

    cout << "\n";
        for(int i = 1; i <= n; i++,cout << "\n"){
            for(int j = 1; j <= n; j++){
                cout << g[i][j] << " ";
            }
        }
    cout << "\n";

        for(int i = 1; i <= n; i++,cout << "\n"){
            for(int j = 1; j <= n; j++){
                cout << h[i][j] << " ";
            }
        }
        cout << "\n";
}

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c, t;
    cin >> c >> t;
    while(t--){
        memset(f,0,sizeof(f));
        memset(g,0,sizeof(g));
        memset(h,0,sizeof(h));
        cin >> n;
        for(int i = 1; i < n; i++){
            int u, v;
            cin >> u >> v;
            mp[u].push_back(v);
            mp[v].push_back(u);
        }
        for(int i = 1; i <= n; i++) inv[i] = qpow(i,mod-2);
        dfs(1,0);

        // tst();

        cout << ans << "\n";
        for(int i = 1; i <= n; i++) mp[i].clear();
        ans = 0;
    }
}