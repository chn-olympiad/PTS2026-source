#include<bits/stdc++.h>
#define eb emplace_back
using namespace std;
const int N=5e3+5,mod=998244353;
int inv[N];
void Add(int &x,int y){ x=(x+y>=mod)?(x+y-mod):(x+y); }
int test_id,T,n,siz[N],mx[N],ans[N],f[N][N],g[N];
int psz[N],ssz[N],pre[N][N],suf[N][N];
vector<int> G[N];
void Init(){
    for(int i=1;i<=n;i++) G[i].clear();
}
void dfs0(int u,int fa){
    if(fa) G[u].erase(find(G[u].begin(),G[u].end(),fa));
    mx[u]=1,siz[u]=1;
    for(int v:G[u]){
        dfs0(v,u);
        siz[u]+=siz[v];
        mx[u]=max(mx[u],mx[v]+1);
    }
}
void dfs(int u){
    int sz=G[u].size();
    if(!sz){
        f[u][1]=1;
        return;
    }
    for(int v:G[u]) dfs(v);
    psz[0]=0,pre[0][0]=1;
    for(int i=1;i<=sz;i++){
        int v=G[u][i-1];
        psz[i]=psz[i-1]+mx[v];
        for(int j=0;j<=psz[i];j++) pre[i][j]=0;
        for(int x=0;x<=psz[i-1];x++){
            if(!pre[i-1][x]) continue;
            for(int y=1;y<=mx[v];y++) Add(pre[i][x+y],1ll*pre[i-1][x]*f[v][y]%mod);
        }
    }
    ssz[sz+1]=0,suf[sz+1][0]=1;
    for(int i=sz;i>=1;i--){
        int v=G[u][i-1];
        ssz[i]=ssz[i+1]+mx[v];
        for(int j=0;j<=ssz[i];j++) suf[i][j]=0;
        for(int x=0;x<=ssz[i+1];x++){
            if(!suf[i+1][x]) continue;
            for(int y=1;y<=mx[v];y++) Add(suf[i][x+y],1ll*suf[i+1][x]*f[v][y]%mod);
        }        
    }
    for(int i=1;i<=mx[u];i++) f[u][i]=0;
    for(int i=1;i<=sz;i++){
        int v=G[u][i-1],sum=psz[i-1]+ssz[i+1];
        for(int j=0;j<=sum;j++) g[j]=0;
        for(int x=0;x<=psz[i-1];x++){
            if(!pre[i-1][x]) continue;
            for(int y=0;y<=ssz[i+1];y++) Add(g[x+y],1ll*pre[i-1][x]*suf[i+1][y]%mod);
        }
        int res=0;
        for(int s=0;s<=sum;s++){
            for(int x=0;x<=mx[v];x++){
                int val=1ll*f[v][x]*g[s]%mod*x%mod*inv[s+x]%mod;
                Add(f[u][x+1],val);
                Add(res,val);
            }
        }
        ans[v]=(1-res+mod)%mod;
    }
}
void Main(){
    Init();
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v; cin>>u>>v;
        G[u].eb(v),G[v].eb(u);
    }
    dfs0(1,0);
    dfs(1);
    int res=0;
    for(int i=2;i<=n;i++) Add(res,1ll*ans[i]*siz[i]%mod);
    printf("%d\n",res);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false); cin.tie(0);
    inv[1]=1;
    for(int i=2;i<N;i++) inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
    cin>>test_id>>T;
    while(T--) Main();
    return 0;
}