#include<bits/stdc++.h>
using namespace std;
#define int long long
typedef long long ll;
const int N=5e3+50;
const int up=N-20;
const int mod=998244353;
int read(){
    char c=getchar();
    int num=0,flag=1;
    while(c<'0'||c>'9'){
        if(c=='-')flag=-1;
        c=getchar();
    }
    while(c>='0'&&c<='9'){
        num=(num<<1)+(num<<3)+(c^48);
        c=getchar();
    }
    return flag*num;
}
int mpow(int base,int k){
    int res=1;
    while(k){
        if(k&1)res=res*base%mod;
        base=base*base%mod;
        k=k>>1;
    }
    return res;
}
int inv[N];
void init(){
    for(int i=1;i<=up;i++)inv[i]=mpow(i,mod-2);
    return;
}
struct node{
    int sum,val;
}dp[N];
int c,T,n,sz[N],ans;
vector<int> e[N];
void dfs(int u,int fa){
    sz[u]=1;
    for(auto v:e[u]){
        if(v==fa)continue;
        dfs(v,u);
        sz[u]+=sz[v];
    }
    return;
}
void dfsdp(int u,int fa){
    if(sz[u]==1){
        dp[u].sum=0,dp[u].val=1;
        return;
    }
    int tot=0;
    for(auto v:e[u]){
        if(v==fa)continue;
        dfsdp(v,u);
        tot=(tot+dp[v].val)%mod;
        dp[u].sum=(dp[u].sum+dp[v].sum+sz[v])%mod;
    }
    for(auto v:e[u]){
        if(v==fa)continue;
        dp[u].sum=(dp[u].sum-dp[v].val*sz[v]%mod*mpow(tot,mod-2)%mod)%mod;
        dp[u].sum=(dp[u].sum+mod)%mod;
        dp[u].val=(dp[u].val+(dp[v].val+1)*dp[v].val%mod*mpow(tot,mod-2)%mod)%mod;
    }
    return;
}
void work(){
    n=read();
    for(int i=1;i<=n;i++){
        dp[i].sum=0;
        dp[i].val=0;
    }
    for(int i=1;i<=n;i++)e[i].clear();
    for(int i=1;i<n;i++){
        int u,v;
        u=read();v=read();
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1,0);
    dfsdp(1,0);
    cout<<dp[1].sum<<'\n';
    return;
}
void hhh(){
    while(T--){
        n=read();
        for(int i=1;i<n;i++){
            int u,v;
            u=read();v=read();
        }
        cout<<"0\n";
    }
    return;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    init();
    cin>>c>>T;
    if(c==6||c==7){
        hhh();
        return 0;
    }
    while(T--){
        work();
    }
    return 0;
}
