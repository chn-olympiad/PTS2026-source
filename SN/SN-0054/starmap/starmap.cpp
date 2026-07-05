//SN-0054 jiangzhengyang xianshitieyizhongxue
#include <bits/stdc++.h>
#include "starmap.h"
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

const LL N = 510, M = 1.3e5 + 10;

LL id;

void init(int c, int t){
    id = c;
}

LL n, m, k, p;
vector<PII> e;

LL ans;
vector<bs<LL>> ansv;

namespace K3{
    bool g[N][N];
    LL ge(LL i, LL j, LL k){
        return g[i][j] + g[i][k] + g[j][k];
    }
    struct Node{
        LL i, j, k;
        Node(LL _i = 0, LL _j = 0, LL _k = 0) : i(_i), j(_j), k(_k) {}
    };
    Node make(LL i, LL j, LL k){
        if(i > j) swap(i, j);
        if(j > k) swap(j, k);
        return Node(i, j, k);
    }
    vector<Node> q[2];
    void insert(LL i, LL j, LL k){
        LL x = ge(i, j, k);
        if(x > 1) return;
        q[x].pb(make(i, j, k));
    }
    Node get(LL x){
        while(sz(q[x])){
            auto it = q[x].back();
            q[x].pop_back();
            if(ge(it.i, it.j, it.k) == x) return it;
        }
        return Node();
    }
    void solve(){
        rep(i, 1, n) rep(j, 1, n) g[i][j] = false;
        rep(i, 0, 1) q[i].clear();
        
        for(auto it : e) g[it.fir][it.sec] = true;
        rep(i, 1, n) rep(j, i + 1, n) rep(k, j + 1, n) insert(i, j, k);
        while(true){
            Node p;
            p = get(0);
            if(p.i == 0){
                p = get(1);
                if(p.i == 0) break;
                else ans += 1;
            }else ans += 3;
            LL i = p.i, j = p.j, k = p.k;
            // printf("opt %lld %lld %lld\n", i, j, k);
            // rep(l, 1, n) if(l != i && l != j && l != k){
            //     q.erase(make(l, i, j));
            //     q.erase(make(l, i, k));
            //     q.erase(make(l, j, k));
            // }
            g[i][j] ^= 1, g[i][k] ^= 1, g[j][k] ^= 1;
            ansv.pb({i, j, k});
            rep(l, 1, n) if(l != i && l != j && l != k){
                insert(l, i, j);
                insert(l, i, k);
                insert(l, j, k);
            }
        }
    }
}

void starmap(int _n, int _m, int _k, int _p, vector<int> _u, vector<int> _v){
    n = _n, m = _m, k = _k, p = _p, e.clear();
    rep(i, 0, m - 1) e.pb({_u[i], _v[i]});
    ans = m;
    ansv.clear();
    
    // K3::solve();
    if(id == 5 || id == 6 || id == 7) K3::solve();
    
    //report(c)
    //invert(s)
    report(ans);
    for(auto &_v : ansv){
        vector<int> v;
        for(auto it : _v) v.pb(it);
        invert(v);
    }
}
