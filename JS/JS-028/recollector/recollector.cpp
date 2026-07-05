#include<bits/stdc++.h>
#ifdef LOCAL
#define debug(...) fprintf(stderr,__VA_ARGS__)
#else
#define debug(...) __VA_ARGS__
#endif
#define int long long
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define per(i,r,l) for(int i=(r);i>=(l);i--)
using namespace std;
int rd() {int x=0,f=1;char c=getchar();while(!isdigit(c))f=c=='-'?-1:f,c=getchar();while(isdigit(c))x=x*10+(c^48),c=getchar();return x*f;}
const int N=5005,mod=998244353;
int qp(int a,int k=mod-2) {int r=1;for(;k;k>>=1,a=a*a%mod)if(k&1)r=r*a%mod;return r;}   
bool m_st;
int n,inv[N],dep[N],ped[N],sz[N],dp[N][N],pd[N][N],f[N],g[N],ans;
bool m_en;
vector<int> G[N];
void dfs(int u,int fa) {
    ped[u]=n;
    for(int v:G[u]) if(v!=fa) dfs(v,u),dep[u]=max(dep[u],dep[v]),ped[u]=min(ped[u],ped[v]),sz[u]+=sz[v];
    ped[u]++,dep[u]++,sz[u]++;
    int k=G[u].size();
    rep(i,0,k-1) if(G[u][i]==fa) swap(G[u][i],G[u][k-1]);
    // debug("u=%d fa=%d\n",u,fa);
    if(fa) G[u].pop_back(),k--;
    if(k==0) {
        dp[u][1]=1,ped[u]=1;
        return;
    }
    sort(G[u].begin(),G[u].end(),[](int x,int y){return dep[x]<dep[y];});
    memset(f,0,sizeof(f));
    f[0]=1;
    int sum=0;
    rep(id,0,k-1) {
        int v=G[u][id];
        if(v==G[u].back()) {
            rep(i,0,sum) rep(j,1,dep[v]) {
                int P=f[i]*dp[v][j]%mod*j%mod*inv[i+j]%mod;
                (dp[u][j+1]+=P)%=mod,(ans+=(f[i]*dp[v][j]%mod-P)*sz[v])%=mod;
            }
        }
        swap(f,g),memset(f,0,sizeof(f));
        rep(i,0,sum) rep(j,1,dep[v]) (f[i+j]+=g[i]*dp[v][j])%=mod;
        sum+=dep[v];
    }
    rep(id,0,k-2) {
        int v=G[u][id];
        memset(g,0,sizeof(g));
        int p=0;
        per(j,dep[v],1) if(dp[v][j]) p=j;
        int I=qp(dp[v][p]);
        rep(i,p,sum) {
            g[i]=f[i];
            per(j,min(i,dep[v]),p+1) (g[i]-=g[i-j]*dp[v][j])%=mod;
            g[i-p]=g[i]*I%mod,g[i]=0;
        }
        rep(i,0,sum) rep(j,1,dep[v]) {
            int P=g[i]*dp[v][j]%mod*j%mod*inv[i+j]%mod;
            (dp[u][j+1]+=P)%=mod,(ans+=(g[i]*dp[v][j]%mod-P)*sz[v])%=mod;
        }
    }
}
void Main() {
    n=rd();
    rep(i,2,n) {
        int u=rd(),v=rd();
        G[u].push_back(v);
        G[v].push_back(u);
    }
    ans=0,dfs(1,0);
    printf("%lld\n",(ans+mod)%mod);
    rep(i,1,n) G[i].clear(),dep[i]=sz[i]=0;
    rep(i,1,n) rep(j,0,n) dp[i][j]=0;
}
signed main() {
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    rep(i,1,N-1) inv[i]=qp(i);
    int c=rd(),T=rd();
    while(T--) Main();
    return 0;
}
//g++ -std=c++14 -O2 -Wall -fsanitize=address,undefined -o recollector recollector.cpp -DLOCAL
//for i in 1 2 3 4 5 6 7; do echo $i; ./recollector < recollector$i.in > recollector$i.out; diff recollector$i.out recollector$i.ans -Z; done