#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=5005,P=998244353;
int Case,T;
int n;
vector<int> G[N];
int dist[N];
int dp[N][N],f[N][N],g[N][N],ans,tmp[N];
int inv[N];
int sz[N];
void A(int& x,int y){
    ((x+=y)>=P)&&(x-=P);
}
int fast(int a,int b=P-2,int res=1){
    while(b){
        if(b&1)res=1ll*res*a%P;
        a=1ll*a*a%P;
        b>>=1;
    }
    return res;
}
void dfs(int u,int fa){
    int son=0,len=0;
    sz[u]=1;
    dist[u]=0;
    for(auto v:G[u]){
        if(v==fa)continue;
        ++son;
        dfs(v,u);
        sz[u]+=sz[v];
        dist[u]=max(dist[u],dist[v]+1);
    }
    if(!son){
        dp[u][1]=1;
        dist[u]=1;
        return;
    }
    int sumsz=0,presz=0;
    f[0][0]=1;
    for(auto v:G[u]){
        if(v==fa)continue;
        ++len;
        for(int i=0;i<=sumsz;i++){
            for(int j=0;j<=dist[v];j++){
                A(f[len][i+j],1ll*f[len-1][i]*dp[v][j]%P);
            }
        }
        sumsz+=dist[v];
    }
    reverse(G[u].begin(),G[u].end());
    g[len+1][0]=1;
    sumsz=0;
    for(auto v:G[u]){
        if(v==fa)continue;
        for(int i=0;i<=sumsz;i++){
            for(int j=0;j<=dist[v];j++){
                A(g[len][i+j],1ll*g[len+1][i]*dp[v][j]%P);
            }
        }
        sumsz+=dist[v];
        --len;
    }
    reverse(G[u].begin(),G[u].end());
    for(auto v:G[u]){
        if(v==fa)continue;
        ++len;
        for(int i=0;i<=sumsz-dist[v];i++)tmp[i]=0;
        for(int i=0;i<=presz;i++){
            if(!f[len-1][i])continue;
            for(int j=0;j<=sumsz-dist[v]-presz;j++){
                A(tmp[i+j],1ll*f[len-1][i]*g[len+1][j]%P);
            }
        }
        for(int i=0;i<=sumsz-dist[v];i++){
            if(!tmp[i])continue;
            for(int j=0;j<=dist[v];j++){
                A(dp[u][j+1],1ll*tmp[i]*dp[v][j]%P*j%P*inv[i+j]%P);
                A(ans,1ll*tmp[i]*dp[v][j]%P*j%P*inv[i+j]%P*(sz[u]-sz[v]-1)%P);
            }
        }
        presz+=dist[v];
    }
    sumsz=0;
    len=0;
    f[0][0]=0;
    for(auto v:G[u]){
        if(v==fa)continue;
        ++len;sumsz+=dist[v];
        for(int i=0;i<=sumsz;i++){
            f[len][i]=0;
        }
    }
    reverse(G[u].begin(),G[u].end());
    g[len+1][0]=0;
    sumsz=0;
    for(auto v:G[u]){
        if(v==fa)continue;
        sumsz+=dist[v];
        for(int i=0;i<=sumsz;i++){
            g[len][i]=0;
        }
        --len;
    }
}
void solve(){
    ans=0;
    scanf("%d",&n);
    for(int i=1,u,v;i<n;i++){
        scanf("%d %d",&u,&v);
        G[u].push_back(v);
        G[v].push_back(u);
    }
    for(int i=1;i<=n;i++)inv[i]=fast(i);
    memset(dp,0,sizeof(dp));
    dfs(1,0);
    printf("%d\n",ans);
    for(int u=1;u<=n;u++)G[u].clear();
    return;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d %d",&Case,&T);
    while(T--)solve();
    return 0;
}