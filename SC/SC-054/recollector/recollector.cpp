#include<bits/stdc++.h>
using namespace std;
const int N=5005,Mod=998244353;
int c,T,ans,n;
vector<int>e[N];
int f[N][N],g1[N][N],g2[N][N],tmp[N],g[N][N],sg[N],t[N],siz[N];
int qpow(int x,int y){
    int res=1;
    while(y){
        if(y&1){
            res=1ll*res*x%Mod;
        }
        x=1ll*x*x%Mod;
        y>>=1;
    }
    return res;
}
void dfs(int u,int fa){
    g1[u][0]=1,g2[u][0]=1;
    int sum=0;
    bool flag=0;
    for(int v:e[u]){
        if(v==fa)continue;
        flag=1;
        dfs(v,u);
        for(int i=0;i<=sum;i++){
            g[v][i]=g1[u][i];
        }
        for(int i=1;i<=siz[v];i++){
            for(int j=0;j<=sum;j++){
                tmp[i+j]=(tmp[i+j]+1ll*g1[u][j]*f[v][i])%Mod;
            }
        }
        for(int i=1;i<=siz[v]+sum;i++){
            g1[u][i]=tmp[i];
            tmp[i]=0;
        }
        sum+=siz[v];
    }
    if(!flag){
        f[u][1]=1;
        return;
    }
    siz[u]=sum+1,sum=0;
    for(int i=(int)e[u].size()-1;i>=0;i--){
        int v=e[u][i];
        if(v==fa)continue;
        for(int i=0;i<=sum;i++){
            for(int j=0;j<=siz[u]-1-sum-siz[v];j++){
                sg[i+j]=(sg[i+j]+1ll*g[v][j]*g2[u][i])%Mod;
            }
        }
        for(int i=1;i<=siz[v];i++){
            for(int j=0;j<=siz[u]-siz[v]-1;j++){
                int x=1ll*sg[j]*f[v][i]%Mod*i%Mod*qpow(i+j,Mod-2)%Mod;
                t[v]=(t[v]+x)%Mod;
                f[u][i+1]=(f[u][i+1]+x)%Mod;
            }
        }
        ans=(ans+1ll*(1-t[v]+Mod)*siz[v]%Mod)%Mod;
        for(int i=0;i<=siz[u]-1;i++){
            sg[i]=0;
        }
        for(int i=1;i<=siz[v];i++){
            for(int j=0;j<=sum;j++){
                tmp[i+j]=(tmp[i+j]+1ll*g2[u][j]*f[v][i])%Mod;
            }
        }
        for(int i=1;i<=siz[v]+sum;i++){
            g2[u][i]=tmp[i];
            tmp[i]=0;
        }
        sum+=siz[v];
    }
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&c,&T);
    while(T--){
        scanf("%d",&n);
        for(int i=1,u,v;i<n;i++){
            scanf("%d%d",&u,&v);
            e[u].push_back(v),e[v].push_back(u);
        }
        dfs(1,0);
        for(int i=1;i<=n;i++){
            printf("%d %d\n",f[i][1],f[i][2]);
        }
        printf("%d\n",ans);
        memset(e,0,sizeof e);
        for(int i=0;i<=n;i++){
            for(int j=0;j<=n;j++){
                f[i][j]=g[i][j]=g1[i][j]=g2[i][j]=0;
            }
        }
        for(int i=0;i<=n;i++){
            tmp[i]=sg[i]=t[i]=siz[i]=0;
        }
    }

    return 0;
}