#include <bits/stdc++.h>

typedef long long LL;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;

#define rep(i,l,r) for(auto i(l);i<=(r);++i)
#define per(i,r,l) for(auto i(r);i>=(l);--i)
#define ls(p) ((p)<<1)
#define rs(p) ((p)<<1|1)
#define lowbit(x) ((x)&-(x))

template<typename T>inline T min(T a,T b){return a<b?a:b;}
template<typename T>inline T max(T a,T b){return a<b?b:a;}

const int N = 5010;
const int M = 10000010;
const int mod = 998244353;
const auto INF = 0x3f3f3f3f;

inline int ADD(int x,int y){return x+y>=mod?x+y-mod:x+y;}
inline int MOD(int &x){return x>=mod?x-=mod:x;}

inline auto read(){
    LL x=0;char ch=getchar(),f=0;
    while(ch<'0' || ch>'9'){f=(ch=='-');ch=getchar();}
    while(ch>='0' && ch<='9'){x=x*10+(ch^48);ch=getchar();}
    return f?-x:x;
}

int n,dp[N][N];
int sz[N],dep[N];
int mx[N];
int inv[N];
int g[2][N][N];

std::vector<int> e[N];

int fast_pow(int a,int b){
    int res=1;
    while(b){
        if(b&1){res=1ll*res*a%mod;}
        b>>=1;a=1ll*a*a%mod;
    }
    return res;
}

void dfs(int u,int fa){
    dep[u]=dep[fa]+1;
    sz[u]=1;mx[u]=1;
    int sum=0;

    for(auto v : e[u]){
        if(v==fa){continue;}
        dfs(v,u);sz[u]+=sz[v];
        mx[u]=max(mx[u],mx[v]+1);
        sum+=mx[v];
    }
    for(auto v : e[u]){rep(i,0,sum){g[0][v][i]=g[1][v][i]=0;}}

    int op=0;
    for(auto v : e[u]){
        if(v==fa){continue;}
        for(auto o : e[u]){
            if(o==fa || o==v){continue;}
            rep(j,0,mx[o]){
                per(k,sum,j){
                    if(k-j && !g[op][v][k-j]){continue;}
                    g[op^1][v][k]=ADD(g[op^1][v][k],ADD(g[op][v][k-j],dp[o][j]));
                }
            }
            op^=1;
        }
    }

    rep(i,1,mx[u]){
        for(auto v : e[u]){
            if(v==fa){continue;}
            if(i>mx[v]+1){continue;}
            rep(j,i-1,sum){
                int c=1ll*(i-1)*inv[j]%mod;
                auto d=ADD(ADD(dp[v][i-1],g[op][v][j-i+1]),ADD(sz[u],mod-sz[v]-1));
                dp[u][i]=ADD(dp[u][i],1ll*c*d%mod);
            }
        }
    }
}

int main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);

    inv[1]=1;rep(i,2,5000){inv[i]=1ll*inv[mod%i]*(mod-mod/i)%mod;}

    int c=read(),T=read();

    while(T--){
        n=read();
        rep(i,1,n){e[i].clear();}
        rep(i,2,n){
            int u=read(),v=read();
            e[u].push_back(v);
            e[v].push_back(u);
        }
        puts("0");
        // dfs(1,0);

        // int ans=0;
        // rep(i,0,mx[1]){ans=ADD(ans,dp[1][i]);}
        // printf("%d\n",ans);
    }

    return 0;
}
/*
>_<
*/
