#include<bits/stdc++.h>
using namespace std;
#define int long long
const int maxn = 5e3+114;
int dp[maxn][maxn];
int g[maxn];
int G[maxn];
const int mod = 998244353;
int qpow(int a,int b){
    if(b==0) return 1;
    if(b==1) return a;
    int res=qpow(a,b>>1);
    res=res*res%mod;
    if(b&1) res=res*a%mod;
    return res;
}
int n;
vector<int> E[maxn];
int d[maxn];
int sz[maxn];
int son[maxn];//u 成为重儿子的期望
int Inv[maxn];//预处理逆元
void Add(int &x,int y){
    x+=y;
    if(x>=mod) x-=mod;
}
void dfs1(int u,int fa){
    sz[u]=1;
    for(int v:E[u]){
        if(v!=fa){
            dfs1(v,u);
            sz[u]+=sz[v];
        }
    }
    for(int i=0;i<=n;i++) g[i]=0;
    g[0]=1;
    for(int v:E[u]){
        if(v!=fa){
            for(int i=1;i<=sz[v];i++){
                for(int j=0;j<=sz[u]-sz[v];j++){
                    Add(G[i+j],dp[v][i]*g[j]%mod);
                }
            }
            for(int i=0;i<=sz[u];i++) g[i]=G[i],G[i]=0;
        }
    }
    int cntson=0;//特判叶子
    for(int v:E[u]){
        if(v!=fa){
            cntson++;
            //回退背包
            for(int i=0;i<=sz[u];i++) G[i]=g[i];
            int spec=0;
            //找到 dp[v][*] 中第一个非 0 项
            for(int i=0;i<=sz[v];i++){
                if(dp[v][i]!=0){
                    spec=i;
                    break;
                }
            }
            //if(spec==0) assert(0);
            int inv=qpow(dp[v][spec],mod-2);
            for(int i=0;i<=sz[u]-sz[v];i++){
                //考察 G[u][i+spec]=dp[u][i]*dp[v][spec]+dp[u][i-1]*dp[v][spec+1]....
                int res=G[i+spec];
                //i+spec-j<=sz[v]
                //j>=i+spec-sz[v]
                for(int j=max(0*1ll,i+spec-sz[v]);j<i;j++){
                    Add(res,(mod-G[j]*dp[v][i+spec-j]%mod)%mod);
                }
                //dp[u][i]=res/dp[v][spec]
                G[i]=res*inv%mod;
            }
            //计算概率
            for(int i=0;i<=sz[u]-sz[v];i++){
                for(int j=1;j<=sz[v];j++){
                    int val=G[i]*dp[v][j]%mod*j%mod*Inv[i+j]%mod;
                    Add(dp[u][j+1],val);
                    Add(son[v],val);
                }
            }
            //清空 G
            for(int i=0;i<=sz[u];i++) G[i]=0;
        }
    }
    int sum=0;
    for(int v:E[u]){
        if(v!=fa){
            sum=(sum+son[v])%mod;
        }
    }
    for(int v:E[u]){
        if(v!=fa){
            //sum-son[v]
            d[v]=(d[v]+sum+mod-son[v])%mod;
        }
    }
    if(cntson==0){
        dp[u][1]=1;
    }
    //清空 g
    for(int i=0;i<=n;i++) g[i]=0;
}
void dfs2(int u,int fa){
    for(int v:E[u]){
        if(v!=fa){
            d[v]=(d[v]+d[u])%mod;
            dfs2(v,u);
        }
    }
}
void work(){
    cin>>n;
    for(int i=1;i<n;i++){
        int u,v;
        cin>>u>>v;
        E[u].push_back(v);
        E[v].push_back(u);
    }
    dfs1(1,0);
    dfs2(1,0);
    int ans=0;
    for(int i=1;i<=n;i++) ans=(ans+d[i])%mod;
    cout<<ans<<"\n";
    //清空
    for(int i=0;i<=n+1;i++){
        E[i].clear();
        g[i]=G[i]=0;
        for(int j=0;j<=n+1;j++) dp[i][j]=0;
        d[i]=sz[i]=son[i]=0;
    }
}
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    for(int i=1;i<maxn;i++) Inv[i]=qpow(i,mod-2);
    int c,t;
    cin>>c>>t;
    while(t--) work();
    return 0;
}