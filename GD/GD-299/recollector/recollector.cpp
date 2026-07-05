#include<bits/stdc++.h>
#define mod 998244353
#define N 5003
using namespace std;
long long fpow(long long x,long long y=mod-2){
    long long res=1;
    while(y){
        if(y&1)res=res*x%mod;
        x=x*x%mod;
        y>>=1;
    }
    return res;
}
int id,t;
int n;
vector<int>g[N];
bool flag[N];
bool vis[N];
int fa[N];
long long sum,cnt;
void dfs(int u,int fa){
    ::fa[u]=fa;
    for(int v:g[u]){
        if(v==fa)continue;
        dfs(v,u);
    }
}
bool check(){
    for(int i=1;i<=n;i++){
        if((!vis[i])&&g[i].size()!=(i!=1)){
            return false;
        }
    }
    return true;
}
int dp[N];
long long p[N];
long long calc(int u,int fa,int dep){
    long long res=0;
    dp[u]=1;
    p[u]=1;
    long long sigma=0;
    for(int v:g[u]){
        if(v==fa)continue;
        res+=calc(v,u,dep+flag[v]);
        sigma+=dp[v];
        p[u]=p[u]*p[v]%mod;
        if(flag[v]){
            dp[u]=dp[v]+1;
            p[u]=p[u]*dp[v]%mod;
        }
    }
    if(sigma)p[u]=p[u]*fpow(sigma)%mod;
    return res+dep;
}
void solve(int p){
    if(p==n+1){
        if(!check())return;
        sum+=calc(1,0,0);
        cnt+=::p[1];
        sum%=mod;
        cnt%=mod;
    }else{
        flag[p]=false;
        solve(p+1);
        if(vis[fa[p]])return;
        vis[fa[p]]=true;
        flag[p]=true;
        solve(p+1);
        vis[fa[p]]=false;
        flag[p]=false;
    }
}
void work(){
    scanf("%d",&n);
    for(int i=1;i<=n;i++){
        g[i].clear();
    }
    for(int i=1;i<n;i++){
        int u,v;
        scanf("%d%d",&u,&v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    if(n>=20){
        printf("0\n");
        return;
    }
    sum=cnt=0;
    dfs(1,0);
    solve(1);
    cerr<<sum<<" "<<cnt<<"\n";
    printf("%lld\n",sum*fpow(cnt)%mod);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&id,&t);
    while(t--){
        work();
    }
}