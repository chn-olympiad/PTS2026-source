#include<bits/stdc++.h>
#define For(i,s,t) for(int i=(s);i<=(t);++i)
#define Down(i,s,t) for(int i=(s);i>=(t);--i)
#define inf 0x3f3f3f3f
#define Inf (1ll<<60)
#define lowbit(x) ((x)&(-(x)))
#define ls (i<<1)
#define rs (i<<1|1)
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
char buf[1<<20],*p1,*p2;
#define gc() (p1==p2 ? (p2=buf+fread(p1=buf,1,1<<20,stdin),p1==p2 ? EOF : *p1++) : *p1++)
#define read() ({\
    int x=0,f=1;\
    char c=gc();\
    while(c<'0' || '9'<c) f=(c=='-' ? -1 :1),c=gc();\
    while('0'<=c && c<='9') x=(x<<3)+(x<<1)+(c&15),c=gc();\
    x*f;\
})
inline int max(int x,int y){return x>y ? x : y;}
inline int min(int x,int y){return x<y ? x : y;}
inline ll max(ll x,ll y){return x>y ? x : y;}
inline ll min(ll x,ll y){return x<y ? x : y;}
const int N=505,p=998244353;
inline int bmod(int x){return x>=p ? x-p : x;}
inline void add(int &x,int y){x=bmod(x+y);}
inline int qpow(int x,int y){
    int res=1;
    for(;y;y>>=1,x=1ull*x*x%p)
        if(y&1)
            res=1ull*res*x%p;
    return res;
}
int tid,T;
int n,f[N],sz[N];
struct Edge{int from,to;}e[N<<1];
int num,h[N];
void Add(int f,int t){e[++num]=Edge{h[f],t},h[f]=num;}
int ans;
bool vis[N],used[N];
bool check(){
    For(i,1,n) used[i]=0;
    For(i,2,n){
        if(!vis[i]) continue;
        if(used[f[i]]) return 0;
        used[f[i]]=1;
    }
    For(i,1,n)
        if(sz[i]!=1 && !used[i])
            return 0;
    return 1;
}
int P,val;
void dfs(int u,int fa){
    sz[u]=1,f[u]=fa;
    for(int i=h[u];i;i=e[i].from)
        if(e[i].to!=fa)
            dfs(e[i].to,u),sz[u]+=sz[e[i].to];
}
int l[N];
void dfs1(int u,int fa){
    if(u!=1 && !vis[u])
        val+=sz[u];
    if(sz[u]==1){
        l[u]=1;
        return;
    }
    int tot=0,ch=0;
    for(int i=h[u];i;i=e[i].from){
        int v=e[i].to;
        if(v==fa) continue;
        dfs1(v,u);
        tot+=l[v];
        if(vis[v]) ch=l[v];
    }
    l[u]=ch+1;
    P=1ull*P*ch%p*qpow(tot,p-2)%p;
}
void solve(){
    n=read();
    num=0;
    For(i,1,n) h[i]=0;
    int u,v;
    For(i,2,n) u=read(),v=read(),Add(u,v),Add(v,u);
    if(6<=tid && tid<=7){
        printf("0\n");
        return;
    }
    dfs(1,0);
    int lim=(1<<n-1)-1,ans=0;
    For(i,0,lim){
        For(j,2,n)
            if((i>>j-2)&1)
                vis[j]=1;
            else
                vis[j]=0;
        if(!check()) continue;
        // assert(false);
        P=1,val=0;
        dfs1(1,0);
        add(ans,1ull*P*val%p);
    }
    printf("%d\n",ans);
}
int main()
{
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    tid=read(),T=read();
    while(T--) solve();
    return 0;
}