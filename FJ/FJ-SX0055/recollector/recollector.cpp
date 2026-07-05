#include<bits/stdc++.h>
using namespace std;
#define maxn 5005
#define ll long long 
#define frp freopen
#define fio(in,out) frp(in,"r",stdin),frp(out,"w",stdout)
void bug(){cout<<endl;}
template<typename T,typename ... Ts>
void bug(T x,Ts ... y){cout<<x<<" ",bug(y...);}
template<typename T=int>
T read(){
    T res=0,f=1;char c;
    for(;(c=getchar())<'0'||c>'9';c=='-'?f=-f:0);
    while(c>='0'&&c<='9')res=(res<<3)+(res<<1)+c-'0',c=getchar();
    return res*f;
}
const int mod=998244353;
int n,sz[maxn],dep[maxn];
ll inv[maxn],ans;
vector<int>g[maxn];
ll qpow(ll a,int num=mod-2){
    ll ans=1;
    for(;num;a=a*a%mod,num>>=1)
        (num&1)&&(ans=ans*a%mod);
    return ans;
}
ll h[2][maxn],f[maxn][maxn],t[2][maxn];
void add(ll &x,ll y){x+=y,(x>=mod)&&(x-=mod);}
void dfs(int u,int fa){
    sz[u]=1,dep[u]=1;
    for(int v:g[u])if(v!=fa)dfs(v,u),sz[u]+=sz[v],dep[u]=max(dep[u],dep[v]+1);
    if(g[u].size()-bool(fa)==1){
        for(int v:g[u])if(v!=fa){
            for(int i=1;i<=dep[u];++i)f[u][i]=f[v][i-1];
        }
        return ;
    }
    memset(t,0,sizeof(t));
    int k=0,v,S=0;
    auto it=g[u].begin();
    t[k][0]=1;
    for(;it!=g[u].end();++it)if((v=*it)!=fa){
        memset(h,0,sizeof(h));
        int nw=0,SZ=S,x;
        for(int i=0;i<=S;++i)h[0][i]=t[k][i];
        for(auto y=next(it);y!=g[u].end();++y)if((x=*y)!=fa&&x!=v){
            nw^=1;
            for(int i=SZ;~i;--i)if(h[nw^1][i])for(int j=1;j<=dep[x]&&j+i<=sz[u];++j){
                add(h[nw][i+j],h[nw^1][i]*f[x][j]%mod);
            }
            for(int i=SZ;~i;--i)h[nw^1][i]=0;
            SZ+=dep[x];
        }
        ll s=0;
        for(int i=1;i<=dep[v];++i)for(int j=0;j+i<sz[u];++j){
            ll w=f[v][i]*i%mod*inv[i+j]%mod*h[nw][j]%mod;
            add(f[u][i+1],w),add(s,(sz[u]-1-sz[v])*w%mod);
        }
        add(ans,s);
        k^=1;
        for(int i=S;~i;--i)if(t[k^1][i])for(int j=1;j<=dep[v]&&j+i<=sz[u];++j){
            add(t[k][i+j],t[k^1][i]*f[v][j]%mod);
        }
        for(int i=S;~i;--i)t[k^1][i]=0;
        S+=dep[v];
    }
    if(g[u].size()-bool(fa)==0)f[u][1]=1;
}
int main(){
    fio("recollector.in","recollector.out");
    read();
    int i,T=read(),u,v;
    while(T--)
    {
        n=read();ans=0;
        for(i=1;i<=n;++i)inv[i]=qpow(i),g[i].clear(),memset(f[i],0,sizeof(f[i]));
        for(i=1;i<n;++i)u=read(),v=read(),g[u].push_back(v),g[v].push_back(u);
        dfs(1,0);
        printf("%lld\n",ans);
    }
    return 0;
}