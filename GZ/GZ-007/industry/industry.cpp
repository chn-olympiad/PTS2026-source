#include <bits/stdc++.h>

using namespace std;


#define ll long long
// #define ll int

#define FOR(i,a,b) for(ll i=(a);i<=(b);i++)
#define rof(i,a,b) for(ll i=(a);i>=(b);i--)
#define vi vector<ll>
#define pb push_back
#define SZ(x) ((ll)(x.size()))
#define BG(x) (begin(x))
#define ED(x) (end(x))
#define pii pair<ll,ll>
#define mkp make_pair
#define x first
#define y second
#define gmin(x,y) (x=min(x,y))
#define gmax(x,y) (x=max(x,y))
#define MD(x) ((x)%=mod)
#define VC vector
#define DB double
#define ppct __builtin_popcountll

ll CASE;

namespace Mine {
    ll read() {
        ll x;
        cin>>x;
        return x;
    }

    const ll N=1e5+100;

    ll n,siz[N],fa[N],dfn[N],R[N],f[N][20];
    vi G[N];

    bool isa(ll x,ll y) {
        return dfn[x]<=dfn[y] && dfn[y]<=dfn[x];
    }
    ll get(ll x,ll y) {
        rof(i,19,0) {
            ll to=f[y][i];
            if(!isa(to,x)) y=to;
        }
        return y;
    }
    namespace sub1 {
        map<multiset<ll> ,ll> mp;
        ll idx=0;
        multiset<ll> S[N],SD[N],SS[N];
        ll in[N],idd[N],idu[N],idR[N];
        struct bit {
            ll tr[N*10];
            void mdf(ll pos,ll val) {
                for(pos++;pos<N*5;pos+=pos&-pos) tr[pos]+=val;
            }
            ll ask(ll pos) {
                ll ret=0;
                for(pos++;pos;pos&=pos-1) ret+=tr[pos];
                return ret;
            }
            ll ask(ll ql,ll qr) {
                return ask(qr)-ask(ql-1);
            }
        } T;
        void main() {
            {
                priority_queue<pii,VC<pii> ,greater<pii> > pq;
                FOR(i,1,n) in[fa[i]]++;
                {
                    multiset<ll> S;
                    mp[S]=1;
                }
                idx=0;
                FOR(i,1,n) if(!in[i]) pq.push(mkp(1,i));
                while(pq.size()) {
                    auto [id,u]=pq.top();
                    pq.pop();
                    S[fa[u]].insert(-id);
                    if(!(--in[fa[u]])) {
                        ll now=0;
                        // S[fa[u]].insert(0);
                        if(!mp.count(S[fa[u]])) mp[S[fa[u]]]=now=(++idx)*N*10;
                        else now=mp[S[fa[u]]];
                        pq.push(mkp(now,fa[u]));
                    }
                }
            }
            {
                memset(in,0,sizeof in);
                FOR(i,1,n) SS[i]=SD[i]=S[i];
                FOR(i,1,n) S[i].clear();
                priority_queue<pii,VC<pii>,greater<pii> > pq;
                FOR(i,1,n) for(ll to:G[i]) in[to]++;
                idx=1;
                FOR(i,1,n) if(!in[i]) pq.push(mkp(1,i));
                while(pq.size()) {
                    auto [id,u]=pq.top();
                    pq.pop();
                    for(ll to:G[u]) {
                        // S[to].insert(id);
                        S[to]=SS[u];
                        S[to].erase(S[to].find(-mp[SD[to]]));
                        SS[to].insert(-id);
                        if(!(--in[to])) {
                            ll now=0;
                            if(!mp.count(S[to])) {
                                auto it=mp.lower_bound(S[to]);
                                if(it!=BG(mp)) {
                                    it--;
                                    mp[S[to]]=(*it).y+2;
                                } else {
                                    mp[S[to]]=0;
                                }
                            }
                            else now=mp[S[to]];
                            pq.push(mkp(now,to));
                        }
                    }
                }
                FOR(i,1,n) mp[SS[i]]=0;
            }
            {
                ll now=0;
                for(auto &i:mp) {
                    i.y=++now;
                }
                FOR(i,1,n) idd[i]=mp[SD[i]],idu[i]=mp[S[i]],idR[i]=mp[SS[i]];
            }
            FOR(i,0,n) {
                T.mdf(idd[i],1);
            }
            T.mdf(idR[1],1);
            ll q=read();
            auto makeroot = [&](ll x,ll ty) -> void {
                T.mdf(idR[1],-ty);
                T.mdf(idR[x],ty);
                x=fa[x];
                while(x) {
                    T.mdf(idd[x],-ty);
                    T.mdf(idu[x],ty);
                    x=fa[x];
                }
            } ;
            FOR(i,1,n) {
                cerr<<idu[i]<<" ";
            }
            cerr<<endl;
            FOR(i,1,q) {
                ll s=read(),t=read(),ox=read(),oy=read(),r=read();
                ll x=s,y=t;
                makeroot(x,1);
                ll id=idd[y];
                if(y==x) id=idR[x];
                else {
                    if(isa(y,x)) id=idu[get(y,x)];
                }
                ll ans=((T.ask(id+1,N*4)+1)<=r);
                cout<<ans<<"\n";
                makeroot(x,-1);
            }
            return ;
        }
    }
    void main() {
        n=read();
        FOR(i,1,n-1) {
            ll a=read(),b=read();
            G[a].pb(b);
            G[b].pb(a);
        }
        {
            ll tot=0;
            auto init = [&](auto &&self,ll u,ll fa) -> void  {
                f[u][0]=fa;
                FOR(i,1,19) f[u][i]=f[f[u][i-1]][i-1];
                Mine::fa[u]=fa;
                siz[u]=1;
                vi F;
                dfn[u]=++tot;
                for(ll to:G[u]) if(to!=fa) self(self,to,u),siz[u]+=siz[to],F.pb(to);
                G[u]=F;
                R[u]=tot;
            } ;
            init(init,1,0);
        }
        sub1::main();
    }
}

signed main() {
    // multiset<ll> S1{1,1,1},S2{1,1,1,2},S3{1,1,2};
    // cerr<<(S1<S2)<<" "<<(S2<S3)<<" "<<(S1<S3)<<endl;
    freopen("industry.in","r",stdin);
    freopen("industry.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    CASE=Mine::read();
    ll _=1;
    while(_--) Mine::main();
    return 0;
}