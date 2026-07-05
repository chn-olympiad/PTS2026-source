#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=5005,p=998244353;
vector<int> G[N];
int cid,T,n,inv[N],sz[N],lim[N],len[N],dp[N][N],f[N][N],g[N],ans;
int qpow(int a,int b) {
    int ans=1;
    while(b) {
        if(b&1) ans=ans*a%p;
        a=a*a%p;
        b>>=1;
    }
    return ans;
}
void add(int &x,int y) {x+=y;if(x>=p) x-=p;}
void dfs(int u,int pre) {
    sz[u]=f[u][0]=1,lim[u]=len[u]=f[u][1]=0;
    int mn=1e9,mx=0;
    for(int v:G[u]) {
        if(v==pre) continue;
        dfs(v,u);
        for(int i=0; i<=len[u]+len[v]; i++) g[i]=0;
        for(int i=0; i<=len[u]; i++) for(int j=0; j<=len[v]; j++) add(g[i+j],f[u][i]*dp[v][j]%p);
        for(int i=0; i<=len[u]+len[v]; i++) f[u][i]=g[i];
        sz[u]+=sz[v],lim[u]+=lim[v],len[u]+=len[v];
        mn=min(mn,lim[v]+1),mx=max(mx,lim[v]+len[v]+1);
    }
    for(int i=0; i<=mx-mn; i++) dp[u][i]=0;
    for(int v:G[u]) {
        if(v==pre) continue;
        int mul=qpow(dp[v][0],p-2);
        for(int i=0; i<=len[u]-len[v]; i++) {
            g[i]=f[u][i];
            for(int j=1; j<=min(i,len[v]); j++) add(g[i],p-g[i-j]*dp[v][j]%p);
            g[i]=g[i]*mul%p;
        }
        int sum=1;
        for(int i=0; i<=len[u]-len[v]; i++) for(int j=0; j<=len[v]; j++) {
            int ii=i+lim[u]-lim[v],jj=j+lim[v];
            int val=dp[v][j]*g[i]%p*jj%p*inv[ii+jj]%p;
            add(dp[u][jj+1-mn],dp[v][j]*g[i]%p*jj%p*inv[ii+jj]%p);
            add(sum,p-val);
        }
        add(ans,sum*sz[v]%p);
    }
    if(sz[u]==1) dp[u][0]=1,lim[u]=1,len[u]=0;
    else {
        lim[u]=mn,len[u]=mx-mn;
        int pos;
        for(int i=0; i<=len[u]; i++) if(dp[u][i]) {pos=i;break;}
        lim[u]+=pos,len[u]-=pos;
    }
}
void work() {
    cin>>n;
    for(int i=1; i<=n; i++) G[i].clear();
    for(int i=1; i<n; i++) {
        int u,v;
        cin>>u>>v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    ans=0;
    dfs(1,0);
    cout<<ans<<"\n";
}
signed main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(nullptr),cout.tie(nullptr);
    inv[0]=inv[1]=1;
    for(int i=2; i<=5000; i++) inv[i]=(p-p/i)*inv[p%i]%p;
    cin>>cid>>T;
    while(T--) work();
    return 0;
}
