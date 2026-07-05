#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=5e3+5,mod=998244353;

int qpow(int x,int y){
    int sum=1;
    while(y){
        if(y&1) sum=sum*x%mod;
        x=x*x%mod;
        y/=2;
    }
    return sum;
}

int c,t,n,fa[N],tr[N],vis[N],ans,l[N],tot,cnt;
vector<int> g[N];

void dfs(int u){
    tr[u]=1;
    for(auto v:g[u]){
        if(v==fa[u]) continue;
        fa[v]=u;
        dfs(v);
        tr[u]+=tr[v];
    }
}

void slove(int u){
    l[u]=1;
    int sum=0,c=0;
    for(auto v:g[u]){
        if(v==fa[u]) continue;
        slove(v);
        if(vis[v]) c=v;
        sum+=l[v];
    }
    if(fa[u]==0 || g[u].size()!=1){
        tot*=l[c]*qpow(sum,mod-2)%mod;
        tot%=mod;
    }
    cnt+=(tr[u]-tr[c]-1);
    l[u]+=l[c];
}

void dfs1(int u){
    if(u==n+1){
        tot=1,cnt=0;
        for(int i=1;i<=n;i++) l[i]=0;
        slove(1);
        ans+=tot*cnt;
        return ;
    }
    for(auto v:g[u]){
        if(v==fa[u]) continue;
        vis[v]=1;
        dfs1(u+1);
        vis[v]=0;
    }
    if(fa[u]!=0 && g[u].size()==1){
        dfs1(u+1);
    }
}

void work(){
    ans=0;
    scanf("%lld",&n);
    for(int i=1;i<=n;i++){
        g[i].clear();
    }
    for(int i=1;i<n;i++){
        int u,v;
        scanf("%lld%lld",&u,&v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1);
    dfs1(1);
    printf("%lld\n",ans%mod);
}

signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%lld%lld",&c,&t);
    while(t--){
        work();
    }

    return 0;
}
