#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
typedef pair<int,ll> pil;
typedef pair<ll,int> pli;
typedef pair<ll,ll> pll;
template<typename T>
void chkmin(T &x,const T &y){x=min(x,y);}
template<typename T>
void chkmax(T &x,const T &y){x=max(x,y);}
const int inf=0x3f3f3f3f;
const ll infll=0x3f3f3f3f3f3f3f3f;
const int MOD=998244353;
void add(int &x,int y){
    x+=y;
    if(x>=MOD) x-=MOD;
}
int qpow(int a,ll b){
    int mul=1;
    while(b){
        if(b&1) mul=(ll)mul*a%MOD;
        a=(ll)a*a%MOD;
        b>>=1;
    }
    return mul;
}
const int N=5005;
int Inv[N];
int n,ans,sz[N],f[N][N],g[N],ng[N],deg[N];
vector<int> G[N];
void dfs(int u,int fa){
    bool leaf=true;
    int tmp=0;
    deg[u]=0,sz[u]=1;
    for(auto v:G[u]){
        if(v==fa) continue;
        leaf=false;
        dfs(v,u);
        chkmax(deg[u],deg[v]+1),tmp+=deg[v],sz[u]+=sz[v];
    }
    if(leaf){
        deg[u]=1;
        f[u][0]=0,f[u][1]=1;
        return;
    }
    // printf("u=%d\n",u);
    for(int i=0;i<=tmp;i++) g[i]=0;
    tmp=0,g[0]=1;
    for(auto v:G[u]){
        if(v==fa) continue;
        for(int i=0;i<=tmp+deg[v];i++) ng[i]=0;
        for(int i=0;i<=tmp;i++) for(int j=0;j<=deg[v];j++) add(ng[i+j],(ll)g[i]*f[v][j]%MOD);
        tmp+=deg[v];
        for(int i=0;i<=tmp;i++) g[i]=ng[i];
    }
    // printf("g ");
    // for(int i=0;i<=tmp;i++) printf("%d ",g[i]);printf("\n");
    for(int i=0;i<=deg[u];i++) f[u][i]=0;
    for(auto v:G[u]){
        if(v==fa) continue;
        // printf(" v=%d\n",v);
        int inv=qpow(f[v][deg[v]],MOD-2);
        for(int i=tmp-deg[v];i>=0;i--){
            ng[i]=(ll)inv*g[i+deg[v]]%MOD;
            for(int j=0;j<=deg[v];j++) add(g[i+j],MOD-(ll)ng[i]*f[v][j]%MOD);
        }
        // for(int i=0;i<=tmp-deg[v];i++) printf("%d ",ng[i]);printf("\n");
        int p=0;
        for(int i=0;i<=deg[v];i++){
            for(int j=0;j<=tmp-deg[v];j++){
                int k=(ll)f[v][i]%MOD*ng[j]%MOD;
                add(g[i+j],k);
                k=(ll)i*Inv[i+j]%MOD*k%MOD;
                add(p,k),add(f[u][i+1],k);
            }
        }
        add(ans,(ll)(MOD+1-p)*sz[v]%MOD);
    }
    // for(int i=0;i<=deg[u];i++) printf("%d ",f[u][i]);
    // printf("\n");
}
void __INIT__(){
    for(int i=1;i<N;i++) Inv[i]=qpow(i,MOD-2);
}
void __SOLVE__(){
    scanf("%d",&n);
    for(int i=1;i<=n;i++) G[i].clear();
    for(int i=1;i<n;i++){
        int u,v;
        scanf("%d%d",&u,&v);
        G[u].push_back(v),G[v].push_back(u);
    }
    ans=0;
    dfs(1,1);
    printf("%d\n",ans);
}
int main(){
    #ifndef JZQ
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    #endif
    int T=1;
    scanf("%*d%d",&T);
    __INIT__();
    while(T--) __SOLVE__();
    return 0;
}