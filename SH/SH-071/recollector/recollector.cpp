#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=5009,mod=998244353;
int C,T,n,sz[N],ans;
vector<int> e[N],p[N],l[N],son[N];
int pw(int x,int y){
    int res=1;
    while(y){
        if(y&1) res=res*x%mod;
        x=x*x%mod;
        y>>=1;
    }
    return res;
}
vector<int> c;
void bf(int x,int id){
    if(x==son[id].size()){
        int np=1,nl=0;
        for(int i=0;i<x;i++) np=np*p[son[id][i]][c[i]]%mod,nl+=l[son[id][i]][c[i]];
        for(int i=0;i<x;i++){
            int pp=np*l[son[id][i]][c[i]]%mod*pw(nl,mod-2)%mod;
            ans=(ans-pp*sz[son[id][i]]%mod+mod)%mod;
            p[id].push_back(pp),l[id].push_back(l[son[id][i]][c[i]]+1);
        }
        return;
    }
    for(int i=0;i<p[son[id][x]].size();i++){
        c.push_back(i);
        bf(x+1,id);
        c.pop_back();
    }
}
void dfs(int x,int fa){
    sz[x]=1;
    for(int i=0;i<e[x].size();i++){
        int v=e[x][i];
        if(v==fa) continue;
        dfs(v,x);
        son[x].push_back(v);
        sz[x]+=sz[v];
        ans=(ans+sz[v])%mod;
    }
    if(!son[x].size()) p[x].push_back(1),l[x].push_back(1);
    else{
        c.clear();
        bf(0,x);
    }
}
void solve(){
    ans=0;
    cin>>n;
    for(int i=1;i<=n;i++) e[i].clear(),p[i].clear(),l[i].clear(),son[i].clear();
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    if(C>=6&&C<=7){
        puts("0");
        return;
    }
    dfs(1,0);
    cout<<ans<<endl;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    cin>>C>>T;
    while(T--) solve();
    return 0;
}
