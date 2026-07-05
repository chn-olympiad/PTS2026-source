#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int maxn=5005;
const ll mod=998244353;
inline ll QPow(ll x,ll y,ll p){
    ll res=1;
    for(;y;y>>=1,x=x*x%p){
        if(y&1) res=res*x%p;
    }
    return res;
}
int O,n;
struct edge{int v,next;}e[maxn<<1];int head[maxn],cnt;
inline void add(int u,int v){
    e[++cnt]=(edge){v,head[u]};
    head[u]=cnt;
}
int siz[maxn];
ll f[maxn][maxn],p[maxn];
vector<int>g;int now[maxn];
vector<int>h[maxn];
inline void calc(int x,ll y,int u,int k){
    if(y==0) return;
    if(x==g.size()){
        for(auto v:g){
            ll o=y*1ll*now[v]%mod*QPow(k,mod-2,mod)%mod;
            p[v]=(p[v]+o)%mod;
            f[u][now[v]+1]=(f[u][now[v]+1]+o)%mod;
        }
        return;
    }
    int v=g[x];//if(u==2) printf("%d\n",v);
    for(auto i:h[v]){
        now[v]=i;
        calc(x+1,y*f[v][i]%mod,u,k+i);
    }
}
bool hh[maxn];
inline void dfs(int u,int F){
    siz[u]=1;h[u].clear();
    for(int i=head[u];i;i=e[i].next){
        int v=e[i].v;
        if(v==F) continue;
        dfs(v,u);
        siz[u]+=siz[v];
    }
    g.clear();vector<int>t;
    for(int i=head[u];i;i=e[i].next){
        int v=e[i].v;
        if(v==F) continue;
        g.push_back(v);
        for(auto x:h[v]) t.push_back(x);
    }
    for(int i=1;i<=n;++i) hh[i]=0;
    for(auto i:t){
        if(!hh[i]) h[u].push_back(i+1),hh[i]=1;
    }
    calc(0,1,u,0);
    if(siz[u]==1) f[u][1]=1,h[u].push_back(1);
}
inline void init(int n){
    cnt=0;
    for(int i=1;i<=n;++i){
        head[i]=0;p[i]=0;
    }
    for(int i=1;i<=n;++i){
        for(int j=1;j<=n;++j){
            f[i][j]=0;
        }
    }
}
inline void solve(){
    scanf("%d",&n);init(n);
    for(int i=1,u,v;i<n;++i){
        scanf("%d%d",&u,&v);
        add(u,v);add(v,u);
    }
    dfs(1,0);
    ll ans=0;
    for(int i=2;i<=n;++i){
        ans=(ans+(1-p[i]+mod)*1ll*siz[i]%mod)%mod;
    }
    printf("%lld\n",ans);
    //for(int i=1;i<=n;++i){
    //    for(int j=1;j<=n;++j){
    //        printf("%lld%c",f[i][j]," \n"[j==n]);
    //    }
    //}
    //for(int i=1;i<=n;++i){
    //    printf("%lld\n",p[i]);
    //}
}
signed main(){
    //double cl=clock();
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    //printf("%lld\n",117ll*QPow(20,mod-2,mod)%mod);
    int T;for(scanf("%d%d",&O,&T);T;--T) solve();
    //cerr<<clock()-cl;
    return 0;
}
/*
为什么会有如此之弱的样例让我O(n*n^n)能在0.4s内过recollector6啊
不是CCF你这么喜欢把一个n=100的树上面挂一个1400长的链伪装成n=1500是吗
唉没事反正我是来玩的。也没想要进队
高二了，也得滚去学whk了
(有本事你数据也造这么长的链)
Goodbye,OI.
*/
//ywzabg
//Win@2026SX_Day1#AK!
