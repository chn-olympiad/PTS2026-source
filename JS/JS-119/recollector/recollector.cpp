#include<bits/stdc++.h>
#define ll long long
#define IOI printf("IAKIOI");
#define MOD 998244353
using namespace std;
int c,T,n,wc[5005],l[5005],qb[5005],fa[5005];
ll ans;
bool leaf[5005];
vector<int> g[5005];
ll qpow(ll A,ll N){
    ll ret=1;
    while(N){
        if(N&1) ret=ret*A%MOD;
        A=A*A%MOD;
        N>>=1;
    }
    return ret;
}
void calc(int u){
    if(g[u].size()==1&&u!=1){
        l[u]=1;
        return;
    }
    for(auto v:g[u])if(v!=fa[u]){
        if(v!=wc[u]) qb[v]=qb[u]+1;
        else qb[v]=qb[u];
        calc(v);
    }
    l[u]=l[wc[u]]+1;
    return;
}
void Dfs(int u,int f){
    fa[u]=f;
    for (auto v:g[u])if(v!=f){
        Dfs(v,u);
    }
}
void dfs(int u){
    if(u==n+1){
        ll p=1;
        calc(1);
        for(int i=1;i<=n;i++){
            if(leaf[i]) continue;
            ll tot=0;
            for(auto v:g[i])if(v!=fa[i]){
                tot+=l[v];
            }
            p=p*l[wc[i]]%MOD*qpow(tot,MOD-2)%MOD;
        }
        for(int i=1;i<=n;i++) ans=(ans+p*qb[i]%MOD)%MOD;
        return;
    }
    for(auto v:g[u])if(v!=fa[u]){
        wc[u]=v;
        dfs(u+1);
    }
    if(g[u].size()==1&&g[u][0]==fa[u]){
        leaf[u]=true;
        dfs(u+1);
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--){
        scanf("%d",&n);
        for(int i=1;i<n;i++){
            int u,v;
            scanf("%d%d",&u,&v);
            g[u].push_back(v);
            g[v].push_back(u);
        }
        if(n==1) printf("0\n");
        else{
            ans=0;
            Dfs(1,0);
            dfs(1);
            printf("%lld\n",ans);
        }
        for(int i=1;i<=n;i++) g[i].clear(),leaf[i]=false;
    }
    return 0;
}