#include "perm.h"
#include <bits/stdc++.h>

using namespace std;
namespace my_std{
#define rp(i, a, b) for (int i = (a); i <= (b); ++i)
    void Ios(){ cin.tie(nullptr)->ios::sync_with_stdio(false); }
    void Fro(string __name){ if (__name != ""){ assert(freopen((__name + ".in").c_str(), "r", stdin)), assert(freopen((__name + ".out").c_str(), "w", stdout)); } }
#define cp(a, b) make_pair(a, b)
#define fi first
#define se second
    template <class A, class B> ostream &operator <<(ostream &ot, const pair<A,B> &a){ return ot << '(' << a.fi << ',' << a.se << ')'; }
#define vec vector
#define pb(...) emplace_back(__VA_ARGS__)
#define all(a) begin(a), end(a)
#define sz(a) ((int)((a).size()))
    template <class A> ostream &operator <<(ostream &ot, const vec<A> &a){ size_t count = 0; ot << '['; for (auto &inr : a){ ot << (count++ ? "," : "") << inr; } return ot << ']'; }
#ifdef Local
    template <class... Args> void OTT(Args... args){ size_t count = 0; ((cerr << (count++ ? "," : "") << args), ...); }
    #define dbg(...) cerr << " #: " << __LINE__ << " @: " << __func__ << " [", OTT(#__VA_ARGS__), cerr << "] = {", OTT(__VA_ARGS__), cerr << "}\n" 
#else
    #define dbg(...) void(0)
#endif
}using namespace my_std;

int C, Tn;
void init(int c, int t) {
    C = c, Tn = t;
    return;
}

namespace bl{
    const int _n = 100;
    int f[_n + 3][_n + 3];
    pair<int,int> g[_n + 3];
    vec<int> sol(int n){
        for (int l = 0; l < n; ++l) for (int r = l; r < n; ++r) f[l][r] = query(l, r);
        fill (g, g + n, pair<int,int>{-1, -1});
        vec<int> p(n, -1);
        for (int l = 0; l < n; ++l) for (int r = l; r + 1 < n; ++r) if (f[l][r] != f[l][r + 1]) p[r + 1] = f[l][r];
        for (int l = 1; l < n; ++l) for (int r = l; r < n; ++r) if (f[l][r] != f[l - 1][r]) p[l - 1] = f[l][r];
        // dbg(p);
        for (int l = 0; l < n; ++l) for (int r = l; r < n; ++r){
            int mex = f[l][r];
            for (int i = 0; i < mex; ++i){
                if (g[i] != pair<int,int>{-1, -1}){
                    // dbg(i, g[i], cp(l, r));
                    g[i] = pair<int,int>{ max(g[i].fi, l), min(g[i].se, r) };
                } else{
                    g[i] = pair<int,int>{l, r};   
                }
            }
        }
        // dbg(vec<pair<int,int>>(g, g + f[0][n - 1]));
        for (int i = 0; i <= f[0][n - 1] - 1; ++i){
            int is_find = 0, pos = -1;
            for (int j = max(g[i].fi, 0); j <= g[i].se; ++j){
                if (p[j] == i) is_find = 1;
                if (p[j] == -1) pos = j; 
            }
            if (!is_find) p[pos] = i;
        }
        // dbg(p);
        for (int j = 0; j < n; ++j){
            if (p[j] == -1){
                p[j] = f[0][n - 1] + 1;
            }
        }
        return p;
    }
}
namespace bl2{
    const int _n = 3e4;
    pair<int,int> g[_n + 3];
    vec<int> sol(int n){
        dbg(n);
        vector<int> p(n, -1);
        map<pair<int,int>,int> mp;
        auto Mp = [&](int l, int r){
            // dbg(l, r);
            if (!mp.count(cp(l, r))) mp[cp(l, r)] = query(l, r);
            return mp[cp(l, r)];
        };
        vec<pair<int,int>> sg;
        for (int i = 0; i < n; ++i) if (Mp(i, i) == 1){
            sg.pb(i, i);
            p[i] = 0;
        } 
        for (int v = 1; v < n; ++v){
            dbg(v, sg);
            vec<pair<int,int>> tmp;
            for (auto [ql, qr] : sg){
                int l = 0, r = ql + 1, mid;
                while (l < r){
                    mid = (l + r) >> 1;
                    if (Mp(mid, qr) > v) l = mid + 1;
                    else r = mid;
                }
                if (l - 1 >= 0){
                    tmp.pb(l - 1, qr);
                    if (l - 1 != ql){
                        dbg(l - 1, qr, v);
                        p[l - 1] = v;
                    }
                } 
                l = qr, r = n;
                while (l < r){
                    mid = (l + r) >> 1;
                    if (Mp(ql, mid) > v) r = mid;
                    else l = mid + 1;
                }
                if (r < n){
                    tmp.pb(ql, r);
                    if (r != qr){
                        dbg(ql, r, v);
                        p[r] = v;
                    }
                } 
            }
            sort(all(tmp), [&](pair<int,int> &x, pair<int,int> &y){
                return x.se != y.se ? x.se > y.se : x.fi > y.fi;
            });
            sg.clear();
            int j = -1;
            for (auto [l, r] : tmp){
                if (l > j){
                    j = l;
                    sg.pb(l, r);
                }
            }
            if (!sz(sg)) break;
        }
        dbg(p);
        fill (g, g + n, pair<int,int>{-1, -1});
        for (auto [ele, mex] : mp){
            auto [l, r] = ele;
            for (int i = 0; i < mex; ++i){
                if (g[i] != pair<int,int>{-1, -1}){
                    g[i] = pair<int,int>{ max(g[i].fi, l), min(g[i].se, r) };
                } else{
                    g[i] = pair<int,int>{l, r};   
                }
            }           
        }
        dbg(vec<pair<int,int>>(g, g + Mp(0, n - 1)));
        for (int i = 0; i <= Mp(0, n - 1) - 1; ++i){
            int is_find = 0, pos = -1;
            for (int j = max(g[i].fi, 0); j <= g[i].se; ++j){
                if (p[j] == i) is_find = 1;
                if (p[j] == -1) pos = j; 
            }
            if (!is_find) p[pos] = i;
        }
        dbg(p);
        for (int j = 0; j < n; ++j){
            if (p[j] == -1){
                p[j] = Mp(0, n - 1) + 1;
            }
        }
        return p;
    }
}

std::vector<int> perm(int n) {
    if (!C) return bl2::sol(n);
    if (1 <= C && C <= 3) return bl::sol(n);
    else bl2::sol(n);
    return {};
}
