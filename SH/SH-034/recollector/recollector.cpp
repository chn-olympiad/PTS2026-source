#include<bits/stdc++.h>
using namespace std;

bool bg;
int C;
namespace GSK{
template<typename T>
void read(T &a){
    a=0;char c;int f=1;
    while(!isdigit(c=getchar()))if(c=='-')f=-1;
    do a=a*10+c-'0';
    while(isdigit(c=getchar()));
    a*=f;
}
const int MAXN=5010;
const int P=998244353;
int n;
vector<int> G[MAXN];
typedef long long ll;
int fa[MAXN],dep[MAXN],siz[MAXN],ht[MAXN];
ll f[MAXN][MAXN],g[MAXN],h[MAXN],inv[MAXN];
void madd(ll &x,ll y){x=(x+y)%P;}
void dfs0(int x){
    siz[x]=1;ht[x]=1;
    for(int y:G[x])if(y!=fa[x]){
        fa[y]=x;
        dep[y]=dep[x]+1;
        dfs0(y);
        siz[x]+=siz[y];
        ht[x]=max(ht[x],ht[y]+1);
    }
}
ll qpow(ll a,ll b,ll p){
    ll c=1;for(;b;b>>=1,a=a*a%p)if(b&1)c=c*a%p;return c;
}
ll Inv(ll x){
    return qpow(x,P-2,P);
}
ll ans;
void dfs(int x){
    if(siz[x]==1){
        f[x][0]=0;
        f[x][1]=1;
        return;
    }
    for(int y:G[x])if(y!=fa[x])dfs(y);
    int sz=0;
    g[0]=1;
    for(int y:G[x])if(y!=fa[x]){
        for(int i=0;i<=sz+siz[y];++i)h[i]=0;
        for(int i=0;i<=sz+siz[y];++i)
            for(int j=max(i-siz[y],0);j<=min(sz,i-1);++j)
                h[i]+=g[j]*f[y][i-j]%P;
        for(int i=0;i<=sz+siz[y];++i)g[i]=h[i]%P;
        sz+=siz[y];
    }
    for(int i=0;i<=siz[x];++i)f[x][i]=0;
    for(int y:G[x])if(y!=fa[x]){
        int deg=siz[y];while(deg>=0&&f[y][deg]==0)--deg;
        for(int i=sz-siz[y];i>=0;--i){
            h[i]=g[i+deg];
            for(int j=i+1;j<=min(sz-siz[y],(i+deg)-1);++j)
                h[i]+=-h[j]*f[y][i+deg-j]%P;
            h[i]=h[i]%P*Inv(f[y][deg])%P;
        }
        for(int i=1;i<=siz[y];++i){
            for(int j=0;j<=sz-siz[y];++j){
                ll val=f[y][i]*h[j]%P*i%P*inv[i+j]%P;
                ans+=-val*siz[y]%P;
                f[x][i+1]+=val;
            }
        }
        ans%=P;
    }
    for(int i=0;i<=siz[x];++i)f[x][i]%=P;
}
void main(){
    read(n);
    inv[1]=1;for(int i=2;i<=n;++i)inv[i]=P-inv[P%i]*(P/i)%P;
    for(int i=1;i<=n;++i)G[i].clear();
    for(int i=1,u,v;i<=n-1;++i){
        read(u),read(v);
        G[u].emplace_back(v);
        G[v].emplace_back(u);
    }
    dep[1]=1;fa[1]=0;
    dfs0(1);
    ans=0;
    dfs(1);
    for(int i=2;i<=n;++i)ans=(ans+siz[i])%P;
    printf("%lld\n",(ans%P+P)%P);
}
}
bool ed;
signed main(){
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    int T;cin>>C>>T;
    while(T--)GSK::main();
    // cerr<<"Time "<<(double)clock()/CLOCKS_PER_SEC<<endl;
    // cerr<<"Memo "<<(&ed-&bg)/1024.0/1024<<endl;
    return 0;
}