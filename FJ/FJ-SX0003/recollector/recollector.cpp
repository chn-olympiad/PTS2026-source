#include<bits/stdc++.h>
const int N=5000,mod=998244353;
int n;
std::vector<int>e[N+5];
int f[N+5][N+5],g[N+5],sz[N+5],tmp[N+5],mxd[N+5],inv[N+5];
int sn[N+5],ans,cf[N+5];
void clean(){
    for(int i=1;i<=n;++i)e[i].clear(),cf[i]=0,sn[i]=0,sz[i]=0,tmp[i]=0,mxd[i]=0,inv[i]=0,g[i]=0;
    ans=0;
}
int ksm(int x,int y){
    int s=1;
    while(y){
        if(y&1)s=1ll*s*x%mod;
        x=1ll*x*x%mod,y>>=1;
    }
    return s;
}
void dfs(int x,int y){
    mxd[x]=1,sn[x]=0;
    for(int v:e[x])if(v!=y){
        dfs(v,x);
        mxd[x]=std::max(mxd[x],mxd[v]+1);
        if(mxd[v]+1==mxd[x])sn[x]=v;
    }
    if(mxd[x]==1){
        f[x][1]=1;
        return;
    }
    g[0]=1,sz[x]=0;
    for(int v:e[x])if(v!=y&&v!=sn[x]){
        for(int i=0;i<=sz[x]+mxd[v];++i)tmp[i]=0;
        for(int i=0;i<=sz[x];++i){
            for(int j=1;j<=mxd[v];++j){
                tmp[i+j]=(tmp[i+j]+1ll*g[i]*f[v][j])%mod;
            }
        }
        sz[x]+=mxd[v];
        for(int i=0;i<=sz[x];++i)g[i]=tmp[i];
    }
    for(int i=1;i<=mxd[x];++i)f[x][i]=0;
    if(sn[x]){
        for(int i=0;i<=sz[x];++i){
            for(int j=1,s;j<=mxd[sn[x]];++j){
                s=1ll*f[sn[x]][j]*g[i]%mod*j%mod*inv[i+j]%mod;
                f[x][j+1]=(f[x][j+1]+s)%mod;
                cf[sn[x]]=(cf[sn[x]]+s)%mod;
            }
        }
        for(int i=0;i<=sz[x]+mxd[sn[x]];++i)tmp[i]=0;
        for(int i=0;i<=sz[x];++i){
            for(int j=1;j<=mxd[sn[x]];++j){
                tmp[i+j]=(tmp[i+j]+1ll*g[i]*f[sn[x]][j])%mod;
            }
        }
        sz[x]+=mxd[sn[x]];
        for(int i=0;i<=sz[x];++i)g[i]=tmp[i];
    }
    for(int v:e[x])if(v!=y&&v!=sn[x]){
        int t=0;
        for(int i=1;i<=mxd[v];++i)if(f[v][i]){
            t=i;
            break;
        }
        //for(int i=0;i<=sz[x];++i)tmp[i]=g[i];
        //sz[x]+=mxd[v];
        int c=ksm(f[v][t],mod-2);
        for(int i=0;i<=sz[x]-mxd[v];++i){
            tmp[i]=g[i+t];
            for(int j=t+1;j<=mxd[v]&&i+t-j>=0;++j){
                tmp[i]=(tmp[i]-1ll*f[v][j]*tmp[i+t-j]%mod)%mod;
            }
            tmp[i]=1ll*tmp[i]*c%mod;
        }
        for(int i=0;i<=sz[x]-mxd[v];++i){
            for(int j=1,s;j<=mxd[v];++j){
                s=1ll*f[v][j]*tmp[i]%mod*j%mod*inv[i+j]%mod;
                f[x][j+1]=(f[x][j+1]+s)%mod;
                cf[v]=(cf[v]+s)%mod;
            }
        }
    }
}
void dfs2(int x,int y){
    sz[x]=1;
    for(int v:e[x])if(v!=y){
        dfs2(v,x);
        sz[x]+=sz[v];
    }
    if(x!=1)ans=(ans+(1ll-cf[x]+mod)*sz[x])%mod;
}
void work(){
    scanf("%d",&n);
    inv[1]=1;
    for(int i=2;i<=n;++i)inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
    for(int i=1,u,v;i<n;++i){
        scanf("%d%d",&u,&v);
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1,0);
    ans=0;
    dfs2(1,0);
    printf("%d\n",ans);
    //return 0;
}
int cid,Tcase;
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    scanf("%d%d",&cid,&Tcase);
    while(Tcase--){
        clean();
        work();
    }
    return 0;
}