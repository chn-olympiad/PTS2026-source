#include <bits/stdc++.h>
using namespace std;

#define ll long long
// #define ll int

#define FOR(i,a,b) for(ll i=(a);i<=(b);i++)
#define rof(i,a,b) for(ll i=(a);i>=(b);i--)
#define vi vector<ll>
#define VC vector
#define pii pair<ll,ll>
#define pb push_back
#define mkp make_pair
#define x first
#define y second
#define SZ(x) ((ll)(x).size())
#define BG(x) (begin(x))
#define ED(x) (end(x))
#define ppct __builin_popcountll
#define gmin(x,y) (x=min(x,y))
#define gmax(x,y) (x=max(x,y))
#define MD(x) ((x)%=mod)
#define DB long double

/*

首先，直接设f[u][i]表示 u 子树内mxd=i的概率。
答案直接拆贡献，拆成每一条边作为轻边的概率。
然后f的转移就是一个树上计数背包的形式，然后需要缺一之后钦点一个儿子的深度？
这里合并之后退背包即可。
然后考虑根据这个求答案，其实枚举儿子的同时枚举儿子深度，然后根据退背包求出这种情况的概率之后，就能直接无痛拆贡献了。
先写一个n3看看？
算了还是先看看t2咋做。感觉这个题可能蓝~紫

*/

ll CASE;

bool BB=0;

namespace Mine {
    ll read() {
        ll x;
        cin>>x;
        return x;
    }
    const ll mod=998244353,N=5050;
    ll qpow(ll a,ll b=mod-2) {
        ll ret=1;
        for(;b;b>>=1,a=1ll*a*a%mod) if(b&1) ret=1ll*ret*a%mod;
        return ret;
    }
    ll n,inv[N],fac[N],fac_[N];
    struct info {
        ll f[N],siz;
        info(ll n=0) {memset(f,0,sizeof f); siz=n;}
        void debug() {
            FOR(i,0,siz) cerr<<f[i]<<" ";
            cerr<<endl;
        }
        ll& operator[](ll x) {return f[x];}
    } f[N],F0=info(0);
    void merge(info & f,info & g) {
        info ret=F0;
        ret.siz=f.siz+g.siz;
        rof(i,f.siz,0) FOR(j,0,g.siz) {
            assert(i+j<N);
            MD(ret[i+j]+=f[i]*g[j]%mod);
        }
        // f.siz+=g.siz;
        f=ret;
        return ;
    }
    void del(info & f,info & g) {
        info ret=F0;
        ret.siz=f.siz-g.siz;
        while(g.siz>0 && g[g.siz]==0)g.siz--;
        ll tmp=qpow(g[g.siz]);
        rof(i,f.siz,g.siz){
            ll t=(ret[i-g.siz]=f[i]*tmp%mod);
            FOR(j,0,g.siz) MD(f[j+i-g.siz]+=mod-t*g[j]%mod);
        }
        f=ret;
        return ;
        // return ret;
    }
    void init() {
        fac[0]=fac_[0]=1;
        FOR(i,1,N-1) fac[i]=1ll*fac[i-1]*i%mod;
        FOR(i,1,N-1) inv[i]=qpow(i,mod-2),fac_[i]=1ll*fac_[i-1]*inv[i]%mod;
        // cerr<<fac[3]<<" "<<fac_[3]*fac[3]%mod<<endl;
    }
    void main() {
        n=read();
        VC<vi> G(n+10);
        vi dep(n+10),siz(n+10),fa(n+10),mxd(n+10);
        FOR(i,1,n-1){
            ll a=read(),b=read();
            G[a].pb(b);G[b].pb(a);
        }
        {
            auto init=[&](auto &&self,ll u,ll FA) -> void  {
                fa[u]=FA;
                siz[u]=1,dep[u]=dep[fa[u]]+1;
                mxd[u]=1;
                vi F;
                for(ll to:G[u]) if(to!=fa[u]) self(self,to,u),siz[u]+=siz[to],F.pb(to),gmax(mxd[u],mxd[to]+1);
                G[u]=F;
            } ;
            init(init,1,0);
        }
        ll ans=0;
        // FOR(i,1,n) cerr<<mxd[i]<<endl;
        // cerr<<inv[2]*2%mod<<endl;
        vi P(n+10);
        auto dfs = [&](auto && self,ll u) -> void  {
            FOR(i,0,SZ(G[u])-1) {
                ll to=G[u][i];
                // cerr<<u<<" "<<to<<endl;
                self(self,to);
            }
            // f[u]=info(mxd[u]);
            f[u]=F0; f[u].siz=mxd[u];
            if(!SZ(G[u])) {f[u][1]=1; return ; }
            info h=F0;
            h[0]=1;
            for(ll to:G[u]) merge(h,f[to]);
            // cerr<<u<<":\\\n";
            // h.debug();
            // cerr<<endl;
            FOR(i,0,SZ(G[u])-1) {
                // info h=info(0);
                // h[0]=1;
                // FOR(j,0,SZ(G[u])-1) {
                //     if(i!=j) merge(h,f[G[u][j]]);
                // }
                ll to=G[u][i];
                del(h,f[to]);
                FOR(j,0,f[to].siz) {
                    FOR(S,0,h.siz) {
                        ll tmp=f[to][j]*h[S]%mod*j%mod*inv[S+j]%mod;
                        MD(f[u][j+1]+=tmp);
                        MD(P[to]+=tmp);
                    }
                }
                // cerr<<u<<" "<<to<<":\n";
                // h.debug();
                // cerr<<endl;
                merge(h,f[to]);
            }
        } ;
        dfs(dfs,1);
        // FOR(u,1,n) {
        //     cerr<<u<<":\n";
        //     f[u].debug();
        //     cerr<<endl;
        // }
        FOR(i,2,n) {
            // cerr<<P[i]<<" ";
            MD(ans+=siz[i]*(mod+1-P[i])%mod);
        }
        // cerr<<endl;
        cout<<ans<<"\n";
    }
}

bool TT=0;

signed main() {
    DB T=clock();
    freopen("recollector.in","r",stdin);
    freopen("recollector.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    Mine::init();
    CASE=Mine::read();
    ll _=Mine::read();
    // ll _=1;
    while(_--) Mine::main();
    // cerr<<"\n\nmem: "<<(&TT-&BB)<<endl;
    // cerr<<"\n\n----------------\n Time::"<<(clock()-T)*1.0/CLOCKS_PER_SEC;
    return 0;
}