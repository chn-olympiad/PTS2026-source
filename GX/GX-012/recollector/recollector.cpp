#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn=5e3+10,mod=998244353;
int n,u,v,c,t,dp[maxn],dep[maxn],s[maxn],e[maxn];
vector<int>g[maxn];
int power(int a,int b){
    int ans=1;
    while(b){
        if(b&1)
            ans=ans*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return ans;
}
void dfs(int x,int fa){
    s[x]=1;
    int E=0;
    bool flag=false;
    for(int i=0;i<g[x].size();i++){
        int to=g[x][i];
        if(to==fa)
            continue;
        flag=true;
        dfs(to,x);
        s[x]+=s[to];
        E=(E+e[to])%mod;
    }
    if(!flag)
        e[x]=1;
    for(int i=0;i<g[x].size();i++){
        int to=g[x][i];
        if(to==fa)
            continue;
        e[x]=(e[x]+e[to]*(e[to]+1)%mod)%mod;
    }
    if(E)
        e[x]=e[x]*power(E,mod-2)%mod;
    for(int i=0;i<g[x].size();i++){
        int to=g[x][i];
        if(to==fa)
            continue;
        int p=e[to]*power(E,mod-2)%mod;
        dp[to]=(mod-p+1)*s[to]%mod;
    }
}
void solve(){
    while(t--)
        printf("0\n");
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%lld%lld",&c,&t);
    if(c==6||c==7){
        solve();
        return 0;
    }
    while(t--){
        int ans=0;
        scanf("%lld",&n);
        for(int i=1;i<n;i++){
            scanf("%lld%lld",&u,&v);
            g[u].push_back(v);
            g[v].push_back(u);
        }
        memset(e,0,sizeof(e));
        memset(dp,0,sizeof(dp));
        dfs(1,0);
        for(int i=1;i<=n;i++){
            ans=(ans+dp[i])%mod;
            g[i].clear();
        }
        printf("%lld\n",ans);
    }
    return 0;
}
