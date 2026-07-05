#include<bits/stdc++.h>
#define mod 998244353
#define N 5005
using namespace std;
int f[N][N],siz[N],g[N][N],to[N],Inv[N],n,ans=0;
vector<int>G[N];
int mpow(int a,int p){
    int res=1;
    while(p){
        if(p&1)res=1ll*res*a%mod;
        a=1ll*a*a%mod;
        p=p/2;
    }
    return res;
}
void dfs(int u,int Fa){
    siz[u]=0;
    g[u][0]=1;
    for(int i=0;i<G[u].size();i++)if(G[u][i]!=Fa){
        dfs(G[u][i],u);
        for(int j=0;j<=siz[u];j++)for(int k=0;k<=siz[G[u][i]];k++)to[j+k]=(to[j+k]+1ll*g[u][j]*f[G[u][i]][k]%mod)%mod;
        siz[u]+=siz[G[u][i]];
        for(int j=0;j<=siz[u];j++){
            g[u][j]=to[j];
            to[j]=0;
        }
    }
    if(!siz[u]){
        siz[u]++;
        f[u][1]=1;
        return;
    }
    int summ=0;
    for(int i=0;i<G[u].size();i++)if(G[u][i]!=Fa){
        int v=G[u][i];
        int minn=0;
        while(!f[v][minn])minn++;
        int now=mpow(f[v][minn],mod-2);
        for(int j=minn;j<=siz[u]-siz[v]+minn;j++){
            int res=g[u][j];
            for(int k=minn+1;k<=min(j,siz[v]);k++)if(j-k>=0)res=(res-1ll*to[j-k]*f[v][k]%mod+mod)%mod;
            to[j-minn]=1ll*res*now%mod;
        }
        for(int j=1;j<=siz[v];j++){
            int res=1ll*f[v][j]*j%mod,had=siz[u]-siz[v];
            for(int k=0;k<=had;k++){
                f[u][j+1]=(f[u][j+1]+1ll*res*to[k]%mod*Inv[j+k]%mod)%mod;
                ans=(ans+1ll*res*to[k]%mod*had%mod*Inv[j+k]%mod)%mod;
            }
        }
        for(int j=0;j<=siz[u];j++)to[j]=0;
    }
    siz[u]++;
    return;
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,T;
    scanf("%d%d",&c,&T);
    while(T--){
        scanf("%d",&n);
        for(int i=1;i<=n;i++)Inv[i]=mpow(i,mod-2);
        for(int i=1;i<n;i++){
            int u,v;
            scanf("%d%d",&u,&v);
            G[u].push_back(v);
            G[v].push_back(u);
        }
        dfs(1,0);
        printf("%d\n",ans);
        ans=0;
        for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)f[i][j]=g[i][j]=0;
        for(int i=1;i<=n;i++){
            G[i].clear();
            siz[i]=0;
        }
    }
    return 0;
}