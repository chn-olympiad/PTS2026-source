#include<bits/stdc++.h>
using namespace std;
const int Maxn=5005,Mod=998244353;
vector<int> G[Maxn];
int f[Maxn][Maxn],g[Maxn],h[Maxn],sz[Maxn],tmp[Maxn],inv[Maxn],res,n;
void Add(int &a,int b){(a+=b)>=Mod&&(a-=Mod);}
int qpow(int a,int n){int ans=1;for(;n;n>>=1,a=1ll*a*a%Mod) if (n&1) ans=1ll*ans*a%Mod;return ans;}
void dfs(int u,int fa){
    sz[u]=0;
    for(int v:G[u]) if (v!=fa) dfs(v,u);
    for(int i=0;i<=n;++i) h[i]=0;
    h[0]=1;
    for(int v:G[u]) if (v!=fa){
        for(int j=0;j<=sz[v]+sz[u];++j) tmp[j]=0;
        for(int i=0;i<=sz[u];++i) for(int j=0;j<=sz[v];++j) Add(tmp[i+j],1ll*h[i]*f[v][j]%Mod);
        sz[u]+=sz[v];
        for(int i=0;i<=sz[u];++i) h[i]=tmp[i];
    }
    if (sz[u]==0){sz[u]=1;f[u][1]=1;return ;}
    for(int v:G[u]) if (v!=fa){
        int tmpsz=sz[u]-sz[v];
        for(int j=0;j<=sz[u];++j) tmp[j]=h[j];
        int lst=0;while(lst<=n&&!f[v][lst]) ++lst;
        int invn=qpow(f[v][lst],Mod-2);
        for(int j=0;j<=tmpsz;++j){
            g[j]=1ll*tmp[j+lst]*invn%Mod;
            for(int i=0;i<=sz[v];++i) if (f[v][i]) Add(tmp[j+i],Mod-1ll*g[j]*f[v][i]%Mod);
        }
        for(int j=0;j<=tmpsz;++j) if (g[j]) for(int i=0;i<=sz[v];++i) if (f[v][i]){
            Add(res,1ll*g[j]*f[v][i]%Mod*inv[i+j]%Mod*i%Mod*tmpsz%Mod);
            Add(f[u][i+1],1ll*g[j]*f[v][i]%Mod*inv[i+j]%Mod*i%Mod);
        }
    }
    ++sz[u];
}
void work(){
    scanf("%d",&n);res=0;
    for(int i=1;i<=n;++i) G[i].clear();
    for(int i=1;i<=n;++i) inv[i]=qpow(i,Mod-2);
    for(int i=1,u,v;i<n;++i){
        scanf("%d%d",&u,&v);
        G[u].push_back(v);G[v].push_back(u);
    }
    for(int i=0;i<=n;++i) for(int j=0;j<=n;++j) f[i][j]=0;
    dfs(1,0);printf("%d\n",res);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int c,t;scanf("%d%d",&c,&t);
    while(t--) work();
    return 0;
}