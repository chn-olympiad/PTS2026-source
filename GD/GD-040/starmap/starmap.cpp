#include <bits/stdc++.h>
#include "starmap.h"
#define _rep(i, x, y) for(int i = x; i <= y; ++i)
#define _req(i, x, y) for(int i = x; i >= y; --i)
#define pb push_back
#define fi first
#define se second
#define mst(f, i) memset(f, i, sizeof f)
#define debug(...) fprintf(stderr, __VA_ARGS__), fflush(stderr)
using namespace std;
typedef long long ll;
typedef pair<int, int> PII;
namespace fastio{
    template<typename T> inline void read(T &t){
        T x = 0, f = 1;
        char c = getchar();
        while(!isdigit(c)){
            if(c == '-') f = -f;
            c = getchar();
        }
        while(isdigit(c)) x = x * 10 + c - '0', c = getchar();
        t = x * f;
    }
    template<typename T, typename ... Args> inline void read(T &t, Args &...args){
        read(t), read(args...);
    }
    void write(int x){printf("%d", x);}
    void writes(int x){printf("%d ", x);}
    void writeln(int x){printf("%d\n", x);}
    void write(ll x){printf("%lld", x);}
    void writes(ll x){printf("%lld ", x);}
    void writeln(ll x){printf("%lld\n", x);}
}
using namespace fastio;
#define multitest() int T; read(T); _rep(tCase, 1, T)
const int N = 505;
int n, m, k, p, tid;
struct edge{
    int u, v;
}e[N * N];
vector<int> G[N];
void init(int c, int t){
    tid = c;
}
namespace solution1{
    int c[N][N];
    void ins(int u, int v){c[u][v] ^= 1, c[v][u] ^= 1;}
    vector<vector<int> > ans;
    void work(int u, int v, int w){ins(u, v), ins(v, w), ins(u, w), ans.pb({u, v, w});}
    void solve(){
        _rep(i, 1, m) ins(e[i].u, e[i].v);
        _rep(i, 3, n){
            _rep(j, 1, i - 2){
                if(!c[i - 1][j]) work(i, i - 1, j);
            }
        }
        _rep(i, 1, n - 1) _rep(j, i + 1, n - 1) assert(c[i][j]);
        vector<int> vt; _rep(i, 1, n - 1) if(!c[n][i]) vt.pb(i);
        while(vt.size() > 1){
            int u, v; u = vt.back(), vt.pop_back(), v = vt.back(), vt.pop_back();
            work(n, u, v);
        }
        int res = 0;
        _rep(i, 1, n) _rep(j, i + 1, n) res += c[i][j];
        report(res);
        for(auto &i : ans){
            invert(i);
        }
        _rep(i, 0, n) _rep(j, 0, n) c[i][j] = 0;
        ans.clear();
    }
}
void starmap(int _n, int _m, int _k, int _p, vector<int> _u, vector<int> _v){
    n = _n, m = _m, k = _k, p = _p;
    _rep(i, 0, m - 1) e[i + 1] = {_u[i], _v[i]};
    if(tid >= 5 && tid <= 7){
        solution1::solve();
        return;
    }else{
        report(n * (n - 1) / 2);
    }
}