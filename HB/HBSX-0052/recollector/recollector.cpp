//zhuyi or!!!!!!!!!!!!!!!!!
//clear!!!!!!!
//mod!!!!!!!!!!!!!!!
#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 998244353;
const int N = 5050;
vector<int>e[N];
int sz[N];
int num[N];
int ans = 0;
int qpow(int x,int y){
    int res = 1;
    while(y){
        if(y&1)res*=x,res%=mod;
        x = x*x,x%=mod;
        y>>=1;
    }
    return res;
}
//zhuyihanshuming!!!!!!!!!!!
void dfs1(int u,int fa){
    sz[u] = 1;
    for(auto v:e[u]){
        if(v==fa)continue;
        dfs1(v,u);
        sz[u]+=sz[v];
    }
}
void dfs2(int u,int fa){
    int sum = 0;
    for(auto v:e[u]){
        if(v==fa)continue;
        dfs2(v,u);
    }
    num[u] = 1;
    if(e[u].size()==1){
        return;
    }
    else{
        for(auto v:e[u]){
            if(v==fa)continue;
            sum+=num[v];
            sum%=mod;
        }
        int invsum = qpow(sum,mod-2);
        for(auto v:e[u]){
            if(v==fa)continue;
            num[u]+=(num[v]*num[v]%mod)*invsum%mod;
            num[u]%=mod;
        }
        for(auto v:e[u]){
            if(v==fa)continue;
            int p = ((sum-num[v])*invsum%mod);
            int k = p%mod*sz[v]%mod;
            ans+=k;
            ans%=mod;
        }
    }
}
int c,T;
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>T;
    while(T--){
        int n;
        cin>>n;
        ans = 0;
        for(int i = 1;i<=n;i++)e[i].clear(),sz[i] = 0;
        for(int i = 1;i<n;i++){
            int u,v;
            cin>>u>>v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs1(1,0);
        dfs2(1,0);
        cout<<ans<<"\n";
    }
    return 0;
}
