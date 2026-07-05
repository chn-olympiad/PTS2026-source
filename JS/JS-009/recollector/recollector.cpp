#include<bits/stdc++.h>
using namespace std;
#define N 5005
vector<int>T[N];
int n;
int inv[N],invf[N];
int f[N][N],g[N],h[N],sz[N],cnt[N];
#define mod 998244353
int ANS=0;
void add(int &x,int y){
    (x+=y)%=mod;
}
int qp(int x,int y){
    int ans=1;
    while(y){
        if(y&1)ans=1LL*ans*x%mod;
        x=1LL*x*x%mod;
        y>>=1;
    }
    return ans;
}
void dfs1(int x,int fa){
    int isleaf=1;
    sz[x]=cnt[x]=1;
    for(int v:T[x])if(v!=fa){
        isleaf=0;
        dfs1(v,x);
        cnt[x]+=cnt[v];
        sz[x]=max(sz[x],sz[v]+1);
    }
    if(isleaf){
        f[x][1]=1;
    }
    memset(g,0,sizeof(g));
    g[0]=1;
    int sum=0;
    for(int v:T[x])if(v!=fa){
        memset(h,0,sizeof(h));
        for(int i=0;i<=sum;i++){
            for(int j=1;j<=sz[v];j++){
                add(h[i+j],1LL*g[i]*f[v][j]%mod);
            }
        }
        sum+=sz[v];
        for(int i=0;i<=sum;i++)g[i]=h[i];
    }
    for(int v:T[x])if(v!=fa){
        sum-=sz[v];
        memset(h,0,sizeof(h));
        for(int i=sum;i>=0;i--){
            h[i]=1LL*g[i+sz[v]]*invf[v]%mod;
            for(int j=1;j<=sz[v];j++)add(g[i+j],mod-1LL*h[i]*f[v][j]%mod);
        }
        for(int i=1;i<=sz[v];i++)for(int j=0;j<=sum;j++){
            int tmp=1LL*h[j]*f[v][i]%mod*inv[i+j]%mod;
            add(f[x][i+1],1LL*i*tmp%mod);
            add(ANS,1LL*j*tmp%mod*cnt[v]%mod);
        }
        memset(g,0,sizeof(g));
        for(int i=0;i<=sum;i++){
            for(int j=1;j<=sz[v];j++){
                add(g[i+j],1LL*h[i]*f[v][j]%mod);
            }
        }
        sum+=sz[v];
    }
    invf[x]=qp(f[x][sz[x]],mod-2);
    // for(int j=1;j<=sz[x];j++)printf("f[%d][%d]=%d\n",x,j,f[x][j]);
}
int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int cid,Tc;
    scanf("%d%d",&cid,&Tc);
    while(Tc--){
        ANS=0;
        memset(f,0,sizeof(f));
        scanf("%d",&n);
        for(int i=1;i<=n;i++)inv[i]=qp(i,mod-2);
        for(int i=1;i<=n;i++)T[i].clear();
        for(int i=1;i<n;i++){
            int u,v;
            scanf("%d%d",&u,&v);
            T[u].push_back(v);
            T[v].push_back(u);
        }
        dfs1(1,0);
        printf("%d\n",ANS);
    }
    return 0;
}