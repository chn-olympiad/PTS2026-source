#include "perm.h"

#define ll int

#include <bits/stdc++.h>
using namespace std;
#define FOR(i,a,b) for(ll i=(a);i<=(b);i++)
#define rof(i,a,b) for(ll i=(a);i>=(b);i--)
#define BG(x) (begin(x))
#define ED(x) (end(x))


namespace Mine {
    void init(ll C,ll T) {
        return ;
    }
    const ll N=1e5+100;
    ll pre[N],bac[N],n;
    ll ask(ll ql,ll qr) {
        assert(ql==0 || qr==n-1);
        if(ql==0) return pre[qr];
        if(qr==n-1) return bac[ql];
        return -1;
    }
    vector<ll> sol(ll nn) {
        n=nn;
        vector<ll> res(n);
        ll pos0;
        FOR(i,1,n-1) {
            bac[i]=query(i,n-1);
            if(!bac[i]) {
                pos0=i-1;
                break;
            }
        }
        auto get = [&](ll ql,ll qr) {return min(ask(0,qr),ask(ql,n-1));};
        // FOR(i,pos0,n-1) ask(0,i);
        FOR(i,pos0,n-2) pre[i]=query(0,i);
        bac[0]=pre[n-1]=n;
        // ll pos0=getpos(0,n-1);
        // FOR(i,0,pos0) {
        //     ask(i,n);
        // }
        // cerr<<pos0<<endl;
        FOR(i,pos0,n-1) ask(0,i);
        set<ll> pos;
        {
            ll pl=pos0-1,pr=pos0+1;
            ll nowl=pos0,nowr=pos0,nowf=(ask(0,pos0)>1?0:1);
            auto fil = [&](ll vl,ll vr) {
                while(vl<=vr) {
                    auto t=BG(pos);
                    assert(t!=ED(pos));
                    res[*t]=vl++;
                    pos.erase(t);
                }
            };
            while(pl>=0 || pr<n) {
                ll lim=get(0,pr-1);
                while(pl>=0) {
                    if(get(pl+1,pr-1)==lim) break;
                    if(get(pl,pr-1)!=get(pl+1,pr-1)) {
                        res[pl]=get(pl+1,pr-1);
                        fil(res[pl]+1,get(pl,pr-1)-1);
                        pl--;
                    } else {pl--;pos.insert(pl+1);}
                }
                lim=get(pl+1,n-1);
                while(pr<n) {
                    if(get(pl+1,pr-1)==lim) break;
                    if(get(pl+1,pr)!=get(pl+1,pr-1)) {
                        res[pr]=get(pl+1,pr-1);
                        fil(res[pr]+1,get(pl+1,pr)-1);
                        pr++;
                    } else {pr++;pos.insert(pr-1);}
                }
            }
        }
        // FOR(i,0,n-1) cerr<<res[i]<<" ";
        // cerr<<endl;
        return res;
    }
}


void init(ll C,ll T) {
    Mine::init(C,T);
    return ;
}

vector<ll> perm(ll n) {
    return Mine::sol(n);
}
