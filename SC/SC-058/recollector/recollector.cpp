#include<bits/stdc++.h>
using namespace std;

const int mod=998244353;
const int N=5050;

int n,ans=0,inv[N],f[N][N],g[N][N],tmp[N],tmp2[N],hit[N],sz[N];
vector<int> e[N];

inline int qpow(int x,int y=mod-2){
    int res=1;
    while(y){
        if(y&1) res=1ll*res*x%mod;
        x=1ll*x*x%mod;
        y>>=1;
    }
    return res;
}
void dfs(int u,int fr){
    f[u][0]=1,sz[u]=1,hit[u]=1;

    int su=0,deg=0;
    for(int v:e[u]) if(v!=fr){
        dfs(v,u),++deg,sz[u]+=sz[v],hit[u]=max(hit[u],hit[v]+1);
        // for(int i=su+hit[v];i>=0;i--)
        //     tmp[i]=0;
        for(int i=su;i>=0;i--){
            for(int j=hit[v];j>=1;j--)
                tmp[i+j]=(tmp[i+j]+1ll*f[u][i]*g[v][j])%mod;
        }
        su+=hit[v];
        for(int i=0;i<=su;i++)
            f[u][i]=tmp[i],tmp[i]=0;
        // if(u==1){
        //     printf("spcc: ");
        //     for(int i=0;i<=su;i++)
        //         printf("%d ",f[u][i]);
        //     puts("");
        // }
    }
    // printf("f[%d]: ",u);
    // for(int i=0;i<=su;i++)
    //     printf("%d ",f[u][i]);
    // puts("");
    if(!deg) return g[u][1]=1,void();
    for(int v:e[u]) if(v!=fr){
        int iv=qpow(g[v][hit[v]]);
        for(int i=su;i>=0;i--)  tmp2[i]=f[u][i];
        for(int i=su-hit[v];i>=0;i--){
            tmp[i]=1ll*tmp2[i+hit[v]]*iv%mod;
            for(int j=hit[v];j>=1;j--)
                tmp2[i+j]=(tmp2[i+j]+mod-1ll*tmp[i]*g[v][j]%mod)%mod;
        }
        // if(u==1){
        //     printf("solve1: ");
        //     for(int i=0;i<=su-hit[v];i++)
        //         printf("%d ",tmp[i]);
        //     puts("");
        // }
        for(int i=su-hit[v];i>=0;tmp[i]=0,i--)
            for(int j=1;j<=hit[v];j++){
                int P=1ll*j*inv[i+j]%mod*tmp[i]%mod*g[v][j]%mod;
                // if(u==1) printf("choose v=%d -- %d %d %d\n",v,i,j,P);
                (g[u][j+1]+=P)%=mod;
                ans=(ans+1ll*(sz[u]-sz[v]-1)*P)%mod;
            }
    }
    // printf("g[%d]: ",u);
    // for(int i=1;i<=hit[u];i++)
        // printf("%d ",g[u][i]);
    // puts("");
}
void solve(){
    scanf("%d",&n);
    memset(f,0,sizeof(f)),memset(g,0,sizeof(g));
    for(int i=1;i<=n;i++) e[i].clear(),inv[i]=qpow(i,mod-2);
    for(int i=1,u,v;i<n;i++)
        scanf("%d%d",&u,&v),e[u].push_back(v),e[v].push_back(u);
    ans=0,dfs(1,0);
    printf("%d\n",ans);
}

int main(){
    // auto beg=clock();
    freopen("recollector.in","r",stdin);
    // freopen("./recollector/recollector7.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int T;
    scanf("%*d%d",&T);
    while(T--)
        solve();
    // cerr<<1.0*(clock()-beg)/CLOCKS_PER_SEC<<endl;
    return 0;
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/