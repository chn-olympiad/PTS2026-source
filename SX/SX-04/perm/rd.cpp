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

mt19937 rng(114514);
int rd(int l, int r){ return rng() % (r - l + 1) + l; }

signed main(){
    Ios();
    int C = 0, T = 1;
    cout << C << ' ' << T << '\n';
    rp (t, 1, T){
        int n = 5;
        vec<int> p;
        p.pb(0);
        for (int i = 1; i < n; ++i){
            p.pb(i);
        } 
        shuffle(begin(p) + 1, end(p), rng);
        cout << n << '\n';
        for (int inr : p) cout << inr << ' '; cout << '\n';
    }
}