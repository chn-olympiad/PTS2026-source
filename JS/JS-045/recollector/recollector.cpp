#include<bits/stdc++.h>
//#define int long long
using namespace std;
const int N = 5e3 + 5;
const int mod = 998244353;
int f[N],g[N][N],p[N][N],q[N][N],siz[N],dep[N];
int tmp[N];
int inv[N];
int qpow(int a,int b){
    int ans = 1;
    while(b){
        if(b%2) ans = 1ll * ans * a % mod;
        a = 1ll * a * a % mod;
        b /= 2;
    }
    return ans;
}
int n;
vector<int>a[N];
void add(int &x,int y){
    x += y;
    if(x>=mod) x -= mod;
}
void dfs(int x,int fa){
    f[x] = 0; siz[x] = 1;
    dep[x] = 1;
    for(auto c:a[x]){
        if(c==fa) continue;
        dfs(c,x);
        add(f[x],f[c]);
        dep[x] = max(dep[x],dep[c]+1);
        siz[x] += siz[c];
    }
    vector<int>s;
    s.push_back(0);
    for(auto c:a[x]){
        if(c==fa) continue;
        s.push_back(c);
    }
    int l = s.size(); --l;
    if(!l){
        g[x][1] = 1;
        return;
    }
    for(int i=0;i<=l+1;++i){
        for(int j=0;j<=siz[x]+1;++j) p[i][j] = q[i][j] = 0;
    }
    p[0][0] = q[l+1][0] = 1;
    int tot = 0;
    for(int i=1;i<=l;++i){
        int v = s[i];
        for(int j=0;j<=tot;++j){ // heavy chain lengths total
            for(int k=0;k<=dep[v];++k) add(p[i][j+k],1ll*p[i-1][j]*g[v][k]%mod);
        }
        tot += siz[v];
    }
    tot = 0;
    int sum = 0;
    for(int i=l;i>=1;--i){
        int v = s[i];
        for(int j=0;j<=tot;++j){ // heavy chain lengths total
            for(int k=0;k<=dep[v];++k) add(q[i][j+k],1ll*q[i+1][j]*g[v][k]%mod);
        }
        tot += siz[v];
        sum += dep[v];
    }
    for(int i=1;i<=l;++i){ // current son to be heavy son
        for(int j=0;j<=siz[x]+2;++j) tmp[j] = 0;
        int v = s[i];
        int mx = 0;
        for(int j=0;j<=siz[x]-siz[v];++j){
            for(int k=0;j+k<=siz[x]-siz[v];++k){
                add(tmp[j+k],1ll*p[i-1][j]*q[i+1][k]%mod);
                if(tmp[j+k]) mx = max(mx,j+k);
            }
        }

        for(int j=1;j<=dep[v];++j){
            for(int k=0;j+k<=siz[x] && k<=mx;++k){
                int pr = 1ll*g[v][j]*tmp[k]%mod;
                add(g[x][j+1],1ll*pr*j%mod*inv[j+k]%mod);
                add(f[x],1ll*siz[v]*pr%mod*k%mod*inv[j+k]%mod);
            }
        }
    }
}
void solve(){
    memset(g,0,sizeof g);
    cin>>n;
    for(int i=1;i<=n;++i) a[i].clear();
    for(int i=1;i<n;++i){
        int u,v;
        cin>>u>>v;
        a[u].push_back(v);
        a[v].push_back(u);
    }
    dfs(1,0);
    cout<<f[1]<<'\n';
}
signed main(){
    inv[0] = 1;
    for(int i=1;i<N;++i) inv[i] = qpow(i,mod-2);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int c,t;
    cin>>c>>t;
    while(t--) solve();
    return 0;
}
