#include "starmap.h"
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
    c = C, Tn = t;
    return;
}

namespace bl{
    void sol(int &n, int &m, int &k, int &p, std::vector<int> &u,
    std::vector<int> &v){
        map<pair<int,int>,int> mp; int tot;
        rp (i, 1, n) rp(j, i + 1, n) mp[cp(i, j)] = tot++;
        int beg = 0;
        rp (t, 0, m - 1){
            int x = u[i], y = v[i];
            if (x > y) swap(x, y);
            int z = mp[x][y];
            beg |= (1 << z);
        } 
        vec<int> trs;
        rp (s, 0, (1 << n) - 1){
            int js = 0;
            rp (i, 1, n) js += s >> i - 1 & 1;
            if (js == k){
                int t = 0;
                rp (i, 1, n) if (s >> i - 1 & 1){
                    rp (j, i + 1, n) if (s >> j - 1 & 1){
                        t |= mp[i][j];
                    }
                }
                trs.pb(t);
            }
        }
        m = n * (n - 1) / 2;
        map<int,int> las;
        queue<int> q;
        las[beg] = -1, q.push(beg);
        while (!q.empty()){
            int u = q.top(); q.pop();
            if (){
                
            }
        }
    }   
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    if (!C) bl::sol(n, m, k, p, u, v);
    if (1 <= C && C <= 2) bl::sol(n, m, k, p, u, v);
/*
    report(6);
    invert(std::vector<int>{1, 3});
    invert(std::vector<int>{1, 4});
    invert(std::vector<int>{2, 4});
    invert(std::vector<int>{3, 4});
*/
}
