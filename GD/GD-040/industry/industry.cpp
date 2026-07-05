#include <bits/stdc++.h>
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
const int N = 1e5 + 5;
int tid, n, m;
vector<int> G[N];
namespace solution0{
    int id, dfn[N], f[N][25], dep[N], pre[N];
    void dfs(int u, int fa){
        f[dfn[u] = ++id][0] = fa, dep[u] = dep[fa] + 1, pre[u] = fa;
        for(auto &v : G[u]) if(v != fa) dfs(v, u);
    }
    int mindfn(int x, int y){return dfn[x] < dfn[y] ? x : y;}
    void buildst(){_rep(i, 1, 20) _rep(j, 1, n - (1 << i) + 1) f[j][i] = mindfn(f[j][i - 1], f[j + (1 << i - 1)][i - 1]);}
    int lca(int x, int y){if(x == y) return x; x = dfn[x], y = dfn[y]; if(x > y) swap(x, y); x++; int k = __lg(y - x + 1); return mindfn(f[x][k], f[y - (1 << k) + 1][k]);}
    int dis(int x, int y){return dep[x] + dep[y] - 2 * dep[lca(x, y)];}
    void solve2(){
        dfs(1, 0), buildst();
        _rep(i, 1, m){
            int x, y, ox, oy, r; read(x, y, ox, oy, r);
            if(r == 1){
                ll ans = 0;
                if(!ox){
                    if(!oy) ans = x == y;
                    else ans = 1;
                }else{
                    if(!oy) ans = 1;
                    else ans = dis(x, y) + 1;
                }
                writeln(ans);
            }
        }
    }
    vector<int> getvt(int x, int y){
        vector<int> vt;
        int t = lca(x, y); vt.pb(t);
        for(int i = x; i != t; i = pre[i]) vt.pb(i);
        for(int i = y; i != t; i = pre[i]) vt.pb(i);
        return vt;
    }
    void solve1(){
        int rt = 0; _rep(i, 1, n) if(G[i].size() == n - 1) rt = i;
        dfs(rt, 0), buildst();
        _rep(i, 1, m){
            int x, y, ox, oy, r; read(x, y, ox, oy, r);
            int t = lca(x, y);
            vector<int> vl = !ox ? getvt(x, x) : getvt(x, y), vr = !oy ? getvt(y, y) : getvt(x, y);
            int ans = 0;
            for(auto &u : vl) for(auto &v : vr){
                int cur = 0;
                if(u == rt) cur = v == rt ? 1 : 2;
                else cur = v == u ? 1 : (v == rt ? 2 : 3);
                ans += cur <= r;
            }
            writeln(ans);
        }
    }
    void work(){
        if(tid == 1) solve1();
        if(tid == 2) solve2();
    }
}
namespace solution1{
    int pos;
    int rk[N], in[N], pre[N], p[N], f[N], pid[N];
    void dfs(int u, int fa){
        pre[u] = fa;
        for(auto &v : G[u]) if(v != fa) in[u]++, dfs(v, u);
    }
    vector<int> vt[N];
    vector<int> q;
    int c[N];
    void solve(int l, int r){
        _rep(i, l, r) c[q[i]] = vt[q[i]].size() ? vt[q[i]].back() : 0;
        sort(q.begin() + l, q.begin() + r + 1, [](int x, int y){return c[x] < c[y];});
        _rep(i, l, r){
            int j = i; while(j < r && c[q[j + 1]] == c[q[j]]) j++;
            if(!c[q[i]]){
                pos++; 
                _rep(k, i, j) rk[q[k]] = pos;
            }else{
                _rep(k, i, j) vt[q[k]].pop_back();
                solve(i, j);
            }
            i = j;
        }
    }
    void work(int rt){
        _rep(i, 1, n) in[i] = rk[i] = pre[i] = p[i] = f[i] = 0, vt[i].clear();
        dfs(rt, 0);
        q.clear();
        vector<int> cur;
        _rep(i, 1, n) if(!in[i]){
            rk[i] = 1, cur.pb(i);
            if(pre[i]) vt[pre[i]].pb(rk[i]);
        }
        for(auto &i : cur) if(!--in[pre[i]]) q.pb(pre[i]);
        cur.clear();
        pos = 1;
        while(q.size()){
            int len = q.size(); solve(0, len - 1);
            vector<int> cur;
            for(auto &i : q){
                vt[pre[i]].pb(rk[i]);
                if(!--in[pre[i]]) cur.pb(pre[i]), sort(vt[pre[i]].begin(), vt[pre[i]].end());
            }
            swap(q, cur);
        }
        _rep(i, 1, n) vt[i].clear();
        _rep(i, 1, n){
            for(auto &j : G[i]) if(j != pre[i]) vt[i].pb(rk[j]);
            sort(vt[i].begin(), vt[i].end(), greater<int>());
        }
        _rep(i, 1, n) p[i] = i; sort(p + 1, p + 1 + n, [](int x, int y){return rk[x] > rk[y];});
        // _req(i, n - 1, 1) cmp(p[i + 1], p[i]);
        _rep(i, 1, n) f[p[i]] = (i == 1 || rk[p[i - 1]] > rk[p[i]]) ? i : f[p[i - 1]];
    }
    struct Query{
        int x, y, ox, oy, r, id;
    };
    vector<Query> h[N];
    ll ans[N];
    void solve(){
        _rep(i, 1, m){
            int x, y, ox, oy, r; read(x, y, ox, oy, r);
            h[x].pb({x, y, ox, oy, r, i});
        }
        _rep(i, 1, n){
            work(i);
            for(auto &[x, y, ox, oy, r, id] : h[i]){
                if(f[y] <= r){
                    ans[id]++;
                }
            }
        }
        _rep(i, 1, m) writeln(ans[i]);
    }
    int son[N];
    int comp(int x, int u, int v){//-1 < | 0 = | 1 >
        if(!u) return 1;
        vector<int> vl, vr;
        for(auto &i : G[x]) if(i != pre[x]) vl.pb(i); 
        for(auto &i : G[u]){
            if(vr.size() == vl.size()) break;
            if(i != pre[u] && i != v) vr.pb(i); 
        }
        int t = min(vl.size(), vr.size());
        _rep(i, 0, t - 1){
            int cl = vl[i], cr = vr[i];
            if(rk[cl] > rk[cr]) return comp(cl, pre[u], u);
            if(rk[cl] == rk[cr]) continue;
            return -1;
        }
        if(t == (int)vl.size()){
            if(vl.size() < vr.size()) return -1;
            if(!pre[u]) return 0;
            return -1;
        }
        return comp(vl[t], pre[u], u);
    }
    int g[N];
    bool vis[N];
    void solve2(){
        work(1);
        _rep(i, 1, m){
            int x, y, ox, oy, r; read(x, y, ox, oy, r);
            h[x].pb({x, y, ox, oy, r, i});
        }
        _rep(i, 1, n) sort(G[i].begin(), G[i].end(), [](int x, int y){return rk[x] > rk[y];});
        _rep(i, 1, n){
            for(auto &j : G[i]) if(j != pre[i]){son[i] = j; break;}
            if(son[i]) g[i] = comp(son[i], pre[i], i);
        }
        _rep(i, 1, n){
            for(auto &j : G[i]) vis[j] = 1;
            for(auto &[x, y, ox, oy, r, id] : h[i]){
                if(!vis[y]) continue;
                if(y == x) ans[id] = 1;
                else if(y == pre[x]){
                    if(!son[x] || g[x] <= 0) ans[id] = 1;
                }else{
                    if(rk[y] == rk[son[x]] && g[x] >= 0) ans[id] = 1;
                }
            }
            for(auto &j : G[i]) vis[j] = 0;
        }
        _rep(i, 1, m) writeln(ans[i]);
    }
}
int main(){
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    read(tid, n);
    _rep(i, 2, n){
        int u, v; read(u, v);
        G[u].pb(v), G[v].pb(u);
    }    
    read(m);
    if(tid <= 2) return solution0::work(), 0;
    if(tid <= 4) return solution1::solve2(), 0;
    solution1::solve();
    return 0;
}
/*
5
10
8 9
4 5
2 9
10 3
7 6
4 9
4 3
1 6
10 7
1
4 9 0 0 2
*/