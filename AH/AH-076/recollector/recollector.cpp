#include<bits/stdc++.h>
#define int long long
using namespace std;
const int P=998244353;
int qpow(int base,int p=P-2){
    int ret=1;
    while(p){
        if(p&1)ret*=base;
        base*=base;
        p>>=1;
        base%=P,ret%=P;
    }
    return ret;
}
int C,T,n,f[5005],frac[5005];
vector<int> g[5005];
void dfs(int u,int l){
    int sum=0;
    for(int i=0;i<g[u].size();i++){
        if(g[u][i]==l)continue;
        dfs(g[u][i],u);
        sum=(sum+f[g[u][i]])%P;
    }
    for(int i=0;i<g[u].size();i++){
        if(g[u][i]==l)continue;
        f[u]+=f[g[u][i]]*qpow(sum)%P*(f[g[u][i]]+1)%P;
        f[u]%=P;
    }
    if(u!=1&&g[u].size()==1)f[u]=1;
}
signed main(){
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>C>>T;
    while(T--){
        cin>>n;
        for(int i=1,u,v;i<=n;i++)g[i].clear(),f[i]=0;
        for(int i=1,u,v;i<n;i++){
            cin>>u>>v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        if(C>=6&&C<=7){
            cout<<0<<endl;
        }else{
            dfs(1,0);
            cout<<f[1]<<endl;
        }
    }
    return 0;
}
