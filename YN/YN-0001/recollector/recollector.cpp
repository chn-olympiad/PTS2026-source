#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
#define int long long
typedef long long ll;
using namespace std;
const int N=5005;
const int MOD=998244353;
int C,T,n,pp[N],tot=0,head[N],ans=0;
inline int qpow(int x,int y) {
    int res=1;
    while(y) {
        if(y&1) res=res*x%MOD;
        x=x*x%MOD; y>>=1;
    }return res;
}
inline void add(int &x,int y) {x=(x+y>MOD)?x+y-MOD:x+y;}
struct edge {
    int nxt,to;
}e[N<<2];
void addEdge(int u,int v) {
    e[++tot]=(edge){head[u],v};
    head[u]=tot;
    e[++tot]=(edge){head[v],u};
    head[v]=tot;
}
int dep[N],maxdep[N],leng[N],sump[N][N],dp[N],posi[N][N],siz[N],ppsoi[N];
vector<int> avai;
void dfs(int u,int anc) {
    bool isleaf=1;
    siz[u]=1;
    dep[u]=dep[anc]+1; maxdep[u]=dep[u];
    int sumdep=0,cntson=0;
    sump[u][0]=1;
    for(int i=head[u];i;i=e[i].nxt) {
        int v=e[i].to;
        if(v==anc) continue;
        dfs(v,u);
        maxdep[u]=max(maxdep[u],maxdep[v]);
        isleaf=0; siz[u]+=siz[v];
        for(int j=0;j<=sumdep+leng[v];j++) dp[j]=0;
        for(int j=0;j<=sumdep;j++) {
            for(int k=1;k<=leng[v];k++) add(dp[j+k],sump[u][j]*posi[v][k]%MOD);
        }
        for(int j=0;j<=sumdep+leng[v];j++) sump[u][j]=dp[j];
        sumdep+=leng[v]; cntson++;
    }
    int checkp=0; leng[u]=maxdep[u]-dep[u]+1;

    for(int i=head[u];i;i=e[i].nxt) {
        int v=e[i].to;
        if(v==anc) continue;
        avai.clear();
        for(int k=1;k<=leng[v];k++) if(posi[v][k]) avai.push_back(k);
        int ppsoi=qpow(posi[v][avai[0]],MOD-2);

        for(int j=0;j<=sumdep-leng[v]+avai[0];j++) dp[j]=sump[u][j];
        dp[cntson-1]=dp[cntson-1+avai[0]]*ppsoi%MOD;
        for(int it=1;it<avai.size();it++) add(dp[cntson-1+avai[it]],MOD-dp[cntson-1]*posi[v][avai[it]]%MOD);
        for(int j=cntson;j<=sumdep-leng[v];j++) {
            dp[j]=dp[j+avai[0]]*ppsoi%MOD;
            for(int it=1;it<avai.size();it++) add(dp[j+avai[it]],MOD-dp[j]*posi[v][avai[it]]%MOD);
        }
        int p=0;
        for(int j=cntson-1;j<=sumdep-leng[v];j++) {
            for(auto k:avai) {
                int edgeposi=k*pp[k+j]%MOD*posi[v][k]%MOD*dp[j]%MOD;
                add(p,edgeposi);
                add(posi[u][k+1],edgeposi%MOD);
            }
        }
        add(ans,(1-p+MOD)*siz[v]%MOD);
        add(checkp,p);
    }
    if(isleaf) posi[u][1]=1;
}
signed main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    for(int i=1;i<N;i++) pp[i]=qpow(i,MOD-2);
    scanf("%lld%lld",&C,&T);
    while(T--) {
        scanf("%lld",&n);
        tot=ans=0;
        for(int i=1;i<=n;i++) for(int j=0;j<=n;j++) posi[i][j]=sump[i][j]=0;
        for(int i=1;i<=n;i++) head[i]=dep[i]=maxdep[i]=siz[i]=leng[i]=0;
        for(int i=1,x,y;i<n;i++){
            scanf("%lld%lld",&x,&y);
            addEdge(x,y);
        }
        dfs(1,0);
        printf("%lld\n",ans);
    }
    return 0;
}
