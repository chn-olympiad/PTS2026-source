#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int MAXN=50;
const ll MOD=998244353;

bitset<MAXN> vis;

vector<int> G[MAXN],son[MAXN];
int fa[MAXN],siz[MAXN];
ll ans=0;
ll f[MAXN][MAXN],P[MAXN],F[MAXN][MAXN][MAXN];
int len[MAXN];
int n;

ll pown(ll x,ll k){
    if(!k) return 1;
    if(k&1) return x*pown(x*x%MOD,k>>1)%MOD;
    return pown(x*x%MOD,k>>1);
}//

ll inv(ll x){return pown(x,MOD-2);}
//double inv(double x){return 1/x;}

void dfs(int u){
    siz[u]=1;len[u]=1;
    for(int v:G[u]){
        if(v==fa[u]) continue;
        fa[v]=u;dfs(v);
        son[u].push_back(v);
        siz[u]+=siz[v];
        len[u]=max(len[u],len[v]+1);
    }
    if(siz[u]==1){
        f[u][1]=1;
        return ;
    }
    int w=son[u].size();
    memset(F,0,sizeof F);
    for(int v=0;v<w;++v){
        F[0][v][0]=1;
        for(int i=1;i<=w;++i){
            if(i-1==v){
                for(int k=0;k<=n;++k) F[k][v][i]=F[k][v][i-1];
                continue;
            }
            for(int k=0;k<=n;++k){
                for(int j=0;j<=k;++j)
                    F[k][v][i]=(F[k-j][v][i-1]*f[son[u][i-1]][j]%MOD);
            }
        }
        for(int i=1;i<=n;++i) for(int k=0;k<=n;++k) P[son[u][v]]=(P[son[u][v]]+f[son[u][v]][i]*i%MOD*inv(k+i)%MOD*F[k][v][w]%MOD)%MOD;
        ans=(ans+siz[son[u][v]]*(1-P[son[u][v]]+MOD)%MOD)%MOD;
    }
    for(int i=1;i<=len[u];++i){
        for(int v:son[u]){
            f[u][i]=(f[u][i]+f[v][i-1]*P[v]%MOD)%MOD;
        }
    }
}//

void work(){
    scanf("%d",&n);
    for(int i=1;i<=n;++i) G[i].clear();
    for(int i=1,u,v;i<n;++i){
        scanf("%d%d",&u,&v);
        G[u].push_back(v);
        G[v].push_back(u);
    }
    ans=0;
    dfs(1);
    //(int i=1;i<=n;++i) printf("[%d]:%.02lf\n",i,P[i]);
    printf("%lld\n",ans);
}

int main(){
    //printf("%lld",25*inv(4)%MOD);
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    int c,t;
    scanf("%d%d",&c,&t);
    while(t--) work();
    return 0;
}
