#include <bits/stdc++.h>
using namespace std;
#define ll long long 
inline int read(){
    int d=0,f=0;char ch=getchar();
    while (!isdigit(ch)) f|=(ch=='-'),ch=getchar();
    while (isdigit(ch)) d=d*10+ch-'0',ch=getchar();
    return f?-d:d;
}
const int N=5005,mod=998244353;
inline void add(int &x,int y) {x+=y;(x>=mod)&&(x-=mod);}
int n,h[N],idx,e[N<<1],ne[N<<1],inv[N];
inline void add_e(int a,int b) {e[idx]=b,ne[idx]=h[a];h[a]=idx++;}
int f[N][N],g[30][N],sz[N],ans,s[N],dep[N],p[N];
int tot;
inline void calc(int u,int v,int g[]){
    for (int i=2;i<=dep[u]&&i-1<=dep[v];i++){
        if (!f[v][i-1]) continue;
        for (int j=0;j+i-1<sz[u];j++) {
            if (!g[j]) continue;
            int val=1ll*f[v][i-1]*g[j]%mod*(i-1)%mod*inv[j+i-1]%mod;
            add(f[u][i],val),add(ans,1ll*val*(sz[u]-sz[v]-1)%mod);
        }
    }
}
inline void updata(int l,int r,int g[],int u){
    tot+=r-l+1;
    for (int k=l;k<=r;k++){
        int w=p[k];
        for (int j=0;j<=sz[u];j++) s[j]=g[j],g[j]=0;
        for (int i=sz[u]-1;i>=0;i--){
            if (!s[i]) continue;
            for (int j=1;i+j<=sz[u]-1&&j<=dep[w];j++)
                if (f[w][j]) add(g[i+j],1ll*s[i]*f[w][j]%mod);
        }
    }
}
void solve(int l,int r,int u,int d){
    if (l==r) {calc(u,p[l],g[d]);return ;}
    int mid=l+r>>1;
    memcpy(g[d+1],g[d],sizeof(int)*(sz[u]+1));
    updata(l,mid,g[d+1],u),solve(mid+1,r,u,d+1);
    memcpy(g[d+1],g[d],sizeof(int)*(sz[u]+1));
    updata(mid+1,r,g[d+1],u),solve(l,mid,u,d+1);
}
void dfs(int u,int fa){
    sz[u]=1;
    for (int i1=h[u];i1;i1=ne[i1]){
        int v=e[i1];
        if (v==fa) continue;
        dfs(v,u),sz[u]+=sz[v];
        dep[u]=max(dep[u],dep[v]+1);
    }

    for (int i=1;i<=n;i++) f[u][i]=0;
    if (sz[u]==1) {f[u][1]=1,dep[u]=1;return ;}
    
    int son=0;
    for (int i=h[u];i;i=ne[i]) {
        int v=e[i];
        if (v==fa) continue;
        p[++son]=v;
    }
    // for (int i=1;i<=son;i++){
    //     for (int i=0;i<=sz[u];i++) g[0][i]=0;
    //     g[0][0]=1;
    //     if (i>1) updata(1,i-1,g[0],u);
    //     if (i<son) updata(i+1,son,g[0],u);
    //     calc(u,p[i],g[0]);
    // }   
    
    for (int i=0;i<=sz[u];i++) g[0][i]=0;
    g[0][0]=1;
    solve(1,son,u,0);
}
inline void work(){
    n=read(),idx=1,ans=0,tot=0;
    for (int i=1;i<=n;i++) h[i]=0;
    for (int i=1;i<n;i++){
        int u=read(),v=read();
        add_e(u,v),add_e(v,u);
    } 
    dfs(1,0);
    printf("%d\n",ans);
}
inline void init(int n){
    inv[0]=inv[1]=1;
    for (int i=2;i<=n;i++) inv[i]=1ll*(mod-mod/i)*inv[mod%i]%mod;
}
int main(){
    // auto st=clock();
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c=read(),T=read();init(N-1);
    while (T--) work();
    // cerr<<"cost:"<<1000*(clock()-st)/CLOCKS_PER_SEC<<"ms\n";
    return 0;
}


//recollector