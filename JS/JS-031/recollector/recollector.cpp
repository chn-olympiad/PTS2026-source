#include<bits/stdc++.h>
#define inf 0x3f3f3f3f3f
#define int long long
#define rst(a,x) memset(a,x,sizeof(a))
#define cmax(a,b) a=max(a,b)
#define cmin(a,b) a=min(a,b)
#define ls p<<1
#define rs p<<1|1
#define lowbit(x) ((x)&(-x))
#define pb push_back
#define btp __builtin_popcount

using namespace std;

const int N(5005);
const int P(998244353);

int Pow(int x,int k){
    int res=1;
    while(k){
        if(k&1) res=res*x%P;
        k>>=1;
        x=x*x%P;
    }
    return res;
}

void add(int &x,int y){
    x=(x+y)%P;
}

int n,dp[N][N],inv[N],f[N],g[N],len[N],tmp[N],sz[N],ans;
vector <int> G[N];

void dfs(int u,int fa){
    for(auto it=G[u].begin();it!=G[u].end();it++){
        if(*it==fa){
            G[u].erase(it);
            break;
        }
    }
    len[u]=1;sz[u]=1;
    if(!G[u].size()){
        dp[u][1]=1;
        return ;
    }
    for(int v:G[u]){
        dfs(v,u);
        sz[u]+=sz[v];
        cmax(len[u],len[v]+1);
    }
    f[0]=1;int mx=0;
    sort(G[u].begin(),G[u].end(),[&](int x,int y){
        return len[x]<len[y];
    });
    for(int v:G[u]){
        if(v==G[u].back()){
            for(int j=0;j<=mx;j++){
                if(!f[j]) continue;
                for(int k=0;k<=len[v];k++){
                    int val=f[j]*dp[v][k]%P*inv[j+k]%P;
                    add(ans,val*sz[v]%P*j%P);
                    add(dp[u][k+1],val*k%P);
                }
            }            
        }
        for(int j=0;j<=mx;j++){
            if(!f[j]) continue;
            for(int k=0;k<=len[v];k++){
                add(g[j+k],f[j]*dp[v][k]);
            }
        }
        mx+=len[v];
        for(int j=0;j<=mx;j++){
            f[j]=g[j];
            g[j]=0;
        }
    }
    for(int v:G[u]){
        if(v==G[u].back()) continue;
        for(int j=0;j<=mx;j++) g[j]=f[j];
        int iv=Pow(dp[v][len[v]],P-2);
        for(int j=mx-len[v];j>=0;j--){
            tmp[j]=g[j+len[v]]*iv%P;
            if(!tmp[j]) continue;
            for(int k=0;k<=len[v];k++){
                add(g[j+k],P-tmp[j]*dp[v][k]%P);
            }
        }
        for(int j=0;j<=mx-len[v];j++){
            if(!tmp[j]) continue;
            for(int k=0;k<=len[v];k++){
                int val=tmp[j]*dp[v][k]%P*inv[j+k]%P;
                add(ans,val*sz[v]%P*j%P);
                add(dp[u][k+1],val*k%P);
                // cout<<u<<' '<<v<<' '<<tmp[j]<<' '<<j<<' '<<k<<' '<<val<<'\n';
            }
            tmp[j]=0;
        }
        
    }
    // cout<<u<<": ";
    // for(int i=0;i<=len[u];i++) cout<<dp[u][i]<<' ';cout<<'\n';
}

void solve(){
    cin>>n;ans=0;rst(dp,0);
    for(int i=1;i<=n;i++) G[i].clear();
    for(int i=1;i<n;i++){
        int u,v;cin>>u>>v;
        G[u].pb(v);
        G[v].pb(u);
    }
    dfs(1,0);
    cout<<ans<<'\n';
}

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    inv[1]=1;
    for(int i=2;i<=5000;i++) inv[i]=(P-P/i)*inv[P%i]%P;
    int t;cin>>t>>t;    
    while(t--) solve();

    return 0;
}