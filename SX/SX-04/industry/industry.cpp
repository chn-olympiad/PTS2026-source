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

namespace A{
    const int _n = 1e5;
    int n; vec<int> G[_n + 3];
    void sol(){
        cin >> n;
        for (int i = 1; i < n; ++i){
            int u, v; cin >> u >> v;
            G[u].pb(v), G[v].pb(u);
        }
        if (n == 2){
            int m; cin >> m;
            rp (c, 1, m){
                int s, t, o1, o2, r; cin >> s >> t >> o1 >> o2 >> r;
                if (s == t){
                    cout << (r >= 1) << '\n';
                    continue;
                }    
                if (s != t){
                    if (!o1 && !o2){
                        cout << (r >= 2) << '\n';
                    }
                    if (o1 ^ o2){
                        cout << (r >= 2) + (r >= 1) << '\n';
                    }
                    if (o1 && o2){
                        cout << (r >= 2) + (r >= 2) + (r >= 1) + (r >= 1) << '\n';
                    }
                    continue;
                }
            }
            return;
        }
        int x = 0;
        rp (i, 1, n) if (sz(G[i]) == n - 1) x = i;
        int m; cin >> m;
        rp (c, 1, m){
            int s, t, o1, o2, r; cin >> s >> t >> o1 >> o2 >> r;
            if (c == 1){
                dbg(s, t, o1, o2, r);
            }
            if (s == t){
                cout << (r >= 1) << '\n';
                continue;
            }
            if (s != x && t != x){
                if (!o1 && !o2){
                    cout << (r >= 3) << '\n';
                }
                if (o1 && !o2){
                    cout << (r >= 3) + (r >= 2) + (r >= 1) << '\n';
                }
                if (!o1 && o2){
                    if (c == 1){
                        dbg((r >= 1) + (r >= 2) + (r >= 3));
                    }
                    cout << (r >= 1) + (r >= 2) + (r >= 3) << '\n';
                }
                if (o1 && o2){
                    cout << ((r >= 1) + (r >= 2) + (r >= 3)) * 2 + (r >= 1) + (r >= 2) + (r >= 2) << '\n';
                }
                continue;
            }
            if (s != x && t == x){
                if (!o1 && !o2){
                    cout << (r >= 2) << '\n';
                }
                if (o1 && !o2){
                    cout << (r >= 2) + (r >= 1) << '\n';
                }
                if (!o1 && o2){
                    cout << (r >= 2) + (r >= 1) << '\n';
                }
                if (o1 && o2){
                    cout << (r >= 2) + (r >= 2) + (r >= 1) + (r >= 1) << '\n';
                }
                continue;
            }
            if (s == x && t != x){
                if (!o1 && !o2){
                    cout << (r >= 2) << '\n';
                }
                if (o1 && !o2){
                    cout << (r >= 2) + (r >= 1) << '\n';
                }
                if (!o1 && o2){
                    cout << (r >= 2) + (r >= 1) << '\n';
                }
                if (o1 && o2){
                    cout << (r >= 2) + (r >= 2) + (r >= 1) + (r >= 1) << '\n';
                }
                continue;
            }
        }
    }
}
namespace sub2{
    const int _n = 1e5;
    int n;
    vec<int> G[_n + 3];
    int dep[_n + 3], dfn[_n + 3], tot, st[23][_n + 3];
    int cmp2(int u, int v){ return dfn[u] < dfn[v] ? u : v; }
    void dfs(int u, int fa){
        st[0][dfn[u] = ++tot] = fa;
        for (int v : G[u]) if (v ^ fa){
            dep[v] = dep[u] + 1;
            dfs(v, u);
        }
    }
    int lca(int u, int v){
        if (u == v) return u;
        if ((u = dfn[u]) > (v = dfn[v])) swap(u, v);
        int k = __lg(v - u++);
        return cmp2(st[k][u], st[k][v - (1 << k) + 1]);
    }
    int dis(int u, int v){
        int lc = lca(u, v);
        return dep[u] + dep[v] - dep[lc] * 2 + 1;
    }
    void sol(){
        cin >> n;
        rp (i, 1, n - 1){
            int u, v; cin >> u >> v;
            G[u].pb(v), G[v].pb(u);
        }
        dfs(1, 0);
        rp (k, 1, __lg(n) + 1){
            for (int i = 1; i + (1 << k - 1) <= n; ++i){
                int j = i + (1 << k - 1);
                st[k][i] = cmp2(st[k - 1][i], st[k - 1][j]);
            }
        }
        int m; cin >> m;
        rp (c, 1, m){
            int s, t, o1, o2, r; cin >> s >> t >> o1 >> o2 >> r;
            if (!o1 && !o2){
                cout << (s == t) << '\n';
            }
            if (o1 ^ o2){
                cout << 1 << '\n';            
            }
            if (o1 && o2){
                cout << dis(s, t) << '\n';
            }
        }
    }
}

signed main(){
    Ios(), Fro("industry");
    int C; cin >> C;
    if (!C) sub2::sol();
    if (C == 1) A::sol();
    if (C == 2) sub2::sol();
}