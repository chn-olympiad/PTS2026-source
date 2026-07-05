//SN-0054 jiangzhengyang xianshitieyizhongxue
#include <bits/stdc++.h>
#include "perm.h"
using namespace std;

#define fir first
#define sec second
#define pb push_back
#define bs basic_string
#define sz(v) (LL)(v).size()
#define cir(x) rep(__tmp, 1, x)
#define rd(x) scanf("%lld", &(x))
#define all(v) (v).begin(), (v).end()
#define erg(i, pre, x) for(LL i = (pre)[x];i;i = a[i].next)
#define rep(i, l, r) for(LL i = (l), _tmp = (r);i <= _tmp;i++)
#define per(i, l, r) for(LL i = (l), _tmp = (r);i >= _tmp;i--)
typedef long long LL;
typedef pair<LL, LL> PII;
const LL INF = 0x3f3f3f3f3f3f3f3f, INF_BIT = 0x3f;

const LL N = 3e4 + 10;

LL id;

void init(int c, int t){
    id = c;
}

LL n;

LL ans[N];

map<PII, LL> ma;
LL tot;
int _query(int l, int r){
    if(ma.count({l, r})) return ma[{l, r}];
    // tot++;
    // if(tot % 100 == 0 || tot >= 3e4) printf("%lld-th query\n", tot);
    return ma[{l, r}] = query(l - 1, r - 1);
}

namespace General{
    bool vis[N];
    
    void solve(LL p = -1){
        if(p == -1){
            LL l = 1, r = n;
            while(l < r){
                LL mid = l + (r - l) / 2;
                if(_query(l, mid) == 0) l = mid + 1;
                else r = mid;
            }
            p = l;
        }
        ans[p] = 1;
        LL l = p, r = p;
        set<LL> nos;
        rep(i, 1, n) if(i != l) nos.insert(i);
        auto fill = [&](LL l, LL r, LL vl, LL vr) -> void {
            if(vl > vr) return;
            // printf("fill %lld~%lld value=%lld~%lld\n", l, r, vl, vr);
            // rep(i, l, r) if(ans[i] == 0){
            //     ans[i] = vl++;
            //     if(vl > vr) break;
            // }
            auto it = nos.lower_bound(l);
            while(vl <= vr){
                if(it == nos.end()) break;
                LL p = *it;
                if(p > r) break;
                ans[p] = vl++;
                it++;
                nos.erase(p);
            }
        };
        while(true){
            auto lef = [&]() -> void {
                LL tar = _query(l, r);
                LL ll = 1, rr = l - 1;
                while(ll <= rr){
                    LL mid = ll + (rr - ll) / 2;
                    if(_query(mid, r) > tar) ll = mid + 1;
                    else rr = mid - 1;
                }
                LL p = ll - 1;
                // if(p >= 1) printf("%lld~%lld lef=%lld fill=%lld\n", l, r, p, tar + 1);
                if(p >= 1){
                    ans[p] = tar + 1;
                    nos.erase(p);
                    fill(p, r, tar + 2, _query(p, r));
                    l = p;
                }
            };
            auto rig = [&]() -> void {
                LL tar = _query(l, r);
                LL ll = r + 1, rr = n;
                while(ll <= rr){
                    LL mid = ll + (rr - ll) / 2;
                    if(_query(l, mid) > tar) rr = mid - 1;
                    else ll = mid + 1;
                }
                LL p = ll;
                // if(p <= n) printf("%lld~%lld rig=%lld fill=%lld\n", l, r, p, tar + 1);
                if(p <= n){
                    ans[p] = tar + 1;
                    nos.erase(p);
                    fill(l, p, tar + 2, _query(l, p));
                    r = p;
                }
            };
            if(l - 1 >= n - r) lef(), rig();
            else               rig(), lef();
            if(l == 1 && r == n) break;
        }
        
        // rep(i, 1, n) printf("%lld ", ans[i]);
        // puts("");
        rep(i, 1, n) vis[ans[i]] = true;
        bs<LL> v;
        per(i, n, 1) if(!vis[i]) v += i;
        rep(i, 1, n) if(ans[i] == 0) ans[i] = v.back(), v.pop_back();
    }
}

namespace SpecialA{
    void solve(){
        General::solve(1);
    }
}

namespace SpecialB{
    void solve(){
        /*
        LL l = 1, r = n;
        while(l < r){
            LL mid = l + (r - l) / 2;
            if(_query(l, mid) == 0) l = mid + 1;
            else r = mid;
        }
        ans[l] = 1;
        while(true){
            LL tar = r - l + 2;
            if(l > 1 && _query(l - 1, r) == tar) ans[--l] = tar;
            else                                 ans[++r] = tar;
        }
        */
        LL last = 0, lp = 0;
        LL l = 0;
        rep(i, 1, n){
            LL x = _query(1, i);
            // printf("%lld ", x);
            if(last == x) continue;
            if(l == 0){
                l = i;
                ans[i] = 1;
            }
            rep(i, lp + 1, i) ans[i] = ++last;
            while(last < x) ans[--l] = ++last;
            last = x, lp = i;
        }
        // puts("");
    }
}

vector<int> perm(int _n){
    // LL st = clock();
    n = _n;
    rep(i, 1, n) ans[i] = 0;
    ma.clear();
    tot = 0;
    
    //query(l,r)
    if(id == 9 || id == 10) SpecialA::solve();  //9-10(A) ok
    else if(id == 11 || id == 12) SpecialB::solve();  //11-12(B) ok
    else General::solve(); //1-3 13-14(C) ok
    
    // rep(i, 1, n) printf("%lld ", ans[i]);
    // puts("");
    vector<int> ret;
    rep(i, 1, n) ret.pb(ans[i] - 1);
    // LL ed = clock();
    // printf("use time : %lld ms\n", ed - st);
    return ret;
}
