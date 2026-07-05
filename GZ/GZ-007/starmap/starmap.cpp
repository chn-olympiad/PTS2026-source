#include "starmap.h"



#include <bits/stdc++.h>

using namespace std;


// #define ll long long
#define ll int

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

namespace Mine {
    const ll N=21;
    ll mp[N][N],id[N][N];
    void init(ll C,ll T) {
        ;
    }
    void sol(ll n,ll m,ll K,ll P,vi u,vi v) {
        memset(mp,0,sizeof mp);
        ll idx=0;
        FOR(i,1,n) {
            FOR(j,i+1,n) {
                id[i][j]=id[j][i]=idx++;
            }
        }
        auto get = [&]() -> ll {
            ll ret=0;
            FOR(i,1,n) {
                FOR(j,i+1,n) {
                    ret|=(mp[i][j]<<id[i][j]);
                }
            }
            return ret;
        } ;
        FOR(i,0,m-1) {
            ll x=u[i],y=v[i];
            mp[x][y]=mp[y][x]=1;
        }
        VC<pair<ll,vi> > mdf;
        FOR(st,0,(1<<n)-1) if(ppct(st)==K) {
            ll r=0;
            vi t(K);
            ll tot=0;
            FOR(j,0,n-1) if(st>>j & 1) FOR(k,j+1,n-1) if(st>>k & 1) {
                r|=(1<<id[j+1][k+1]);
            }
            FOR(j,0,n-1) if(st>>j & 1) t[tot++]=j+1;
            mdf.pb(mkp(r,t));
        }
        unordered_map<ll,ll> pre;
        ll ST=get();
        pii res={0,ST};
        queue<ll> q;
        auto bfs = [&](ll now) -> void {
            gmax(res,mkp(ppct(now),now));
            FOR(I,0,SZ(mdf)-1) {
                auto i=mdf[I];
                ll to=now^i.x;
                if(!pre.count(to)) {pre[to]=I; q.push(to);}
            }
        } ;
        q.push(ST);
        while(q.size()) bfs(q.front()),q.pop();
        cerr<<res.x<<" "<<res.y<<endl;
        report(res.x);
        ll now=res.y;
        while(now!=ST) {
            auto I=pre[now];
            cerr<<now<<"  "<<I<<"  ";
            for(auto i:mdf[I].y) cerr<<i<<" ";
            cerr<<endl;
            invert(mdf[I].y);
            now^=mdf[I].x;
        }
        return ;
    }
}

void init(int c, int t) {
    Mine::init(c,t);
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    Mine::sol(n,m,k,p,u,v);
}
