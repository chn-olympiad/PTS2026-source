#include<bits/stdc++.h>
#define int long long
#define file(x,y) freopen(#x".in","r",stdin),freopen(#y".out","w",stdout)
using namespace std;
const int mod=998244353;
namespace Sub1234567{
int qpow(int a,int b){
    int res=1;
    while(b){
        if(b&1)res=res*a%mod;
        a=a*a%mod;
        b>>=1;
    }
    return res;
}
vector<int>g[510],son[510];
int n,wson[510],cnt[510],x[510],ans=0;
void dfs1(int u,int fa){
    for(auto v:g[u])if(v!=fa){
        son[u].push_back(v);
        dfs1(v,u);
    }
}
int calcp(int u){
    int all=0,ans=1;
    for(auto v:son[u])ans=ans*calcp(v)%mod,all+=cnt[v];
    if(son[u].size())ans=ans*cnt[wson[u]]%mod*qpow(all,mod-2)%mod;
    cnt[u]=cnt[wson[u]]+1;
    return ans;
}
void calcx(int u,int fa){
    if(fa)x[u]=x[fa]+(wson[fa]!=u);
    else x[u]=0;
    for(auto v:son[u])calcx(v,u);
}
void dfs(int now){
    if(now==n+1){
        for(int i=0;i<=n;i++)cnt[i]=x[i]=0;
        int p=calcp(1),sumx=0;
        calcx(1,0);
        for(int i=1;i<=n;i++)sumx+=x[i];
        ans+=sumx*p%mod;
        ans%=mod;
    }
    else{
        for(auto s:son[now]){
            wson[now]=s;
            dfs(now+1);
        }
        if(!son[now].size())dfs(now+1);
    }
}
void solve(){
    cin>>n;
    for(int i=1;i<=n;i++)g[i].clear(),son[i].clear(),wson[i]=0;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs1(1,0);
    ans=0;
    dfs(1);
    cout<<ans<<endl;
}
}
signed main(){
    file(recollector,recollector);
    int c,t;
    cin>>c>>t;
    while(t--)Sub1234567::solve();
}