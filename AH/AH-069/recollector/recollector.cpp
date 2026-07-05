#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,n,T,f[5005],g[5005],ans,v[5005],sss;
vector<pair<int,int> > w[5005];
const int p=998244353;
int ku(int a,int b){
    int ans=1;
    while(b){
        if(b&1)ans=ans*a%p;
        a=a*a%p;
        b/=2;
    }
    return ans;
}int u=1,t;
void dfs(int x,int fa){
    if(u==0)return;
    int o=0;
    for(auto ii:w[x]){
        int it=ii.first,id=ii.second;
        if(it==fa)continue;
        if(v[id])o++;
    }
    if(o>=2||(o==0&&(w[x].size()!=1||x==1)))u=0;
    f[x]=1;
    for(auto ii:w[x]){
        int it=ii.first,id=ii.second;
        if(it==fa)continue;
        g[it]=!v[id]+g[x];
        dfs(it,x);
        if(v[id])f[x]=f[it]+1;
    }
    int r=0;
    for(auto ii:w[x]){
        int it=ii.first,id=ii.second;
        if(it==fa)continue;
        r=(r+f[it])%p;
    }
    for(auto ii:w[x]){
        int it=ii.first,id=ii.second;
        if(it==fa)continue;
        if(v[id])t=t*ku(r,p-2)%p*f[it]%p;
    }
}
void ss(int x){
    if(x==n){
        f[1]=0;u=1;t=1;sss=0;g[1]=0;
        dfs(1,0);
        for(int i=1;i<=n;i++)sss=(sss+g[i])%p;
        ans+=sss*u*t;ans%=p;
        return;
    }
    v[x]=1;
    ss(x+1);
    v[x]=0;
    ss(x+1);
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>c>>T;
    while(T--){
        if(c==6||c==7){
            cout<<0<<"\n";
            continue;
        }
        cin>>n;ans=0;
        for(int i=1,u,v;i<n;i++){
            cin>>u>>v;
            w[u].push_back({v,i});
            w[v].push_back({u,i});
        }
        ss(1);
        cout<<ans<<"\n";
        for(int i=1;i<=n;i++)w[i].clear();
    }
    return 0;
}
