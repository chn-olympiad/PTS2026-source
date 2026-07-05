#include <bits/stdc++.h>

using namespace std;

typedef long long ll; 
#define pbk push_back
#define mkp make_pair
#define pii pair<int, int>
#define fst first
#define sec second 

namespace IO
{
    template<typename T> inline void read(T& x)
    {
        x = 0; char ch = getchar(); bool w = 1; 
        while (!isdigit(ch)) { if (ch == 0x2d) { w = 0; } ch = getchar(); }
        while (isdigit(ch)) { x = x * 0xa + (ch - 0x30); ch = getchar(); }
        x = w ? x : -x; 
    }
    template<typename T, typename... Args> 
    inline void read(T& x, Args&... args) { read(x); read(args...); }
    template<typename T> inline void write(T x)
    {
        if (x < 0) { putchar(0x2d); x = -x; }
        if (x > 9) { write(x / 0xa); } putchar(x % 0xa + 0x30);
    }
} using namespace IO;

const int maxn = 1e5 + 5; 
int C, n, m;
vector<int> e[maxn]; 

int dep[maxn], siz[maxn], son[maxn], fa[maxn];
inline void dfs1(int u, int ff)
{
    dep[u] = dep[(fa[u] = ff)] + 1; siz[u] = 1; 
    for (int v : e[u]) if (v != ff) { dfs1(v, u); siz[u]+= siz[v]; if (siz[v] > siz[son[u]]) son[u] = v; }
}
int top[maxn], pos[maxn], dfn[maxn], tim; 
inline void dfs2(int u, int fff)
{
    top[u] = fff; pos[(dfn[u] = ++tim)] = u;
    if (son[u]) { dfs2(son[u], fff); }
    for (int v : e[u]) if (v != fa[u] && v != son[u]) { dfs2(v, v); }
}
inline int lca(int x, int y)
{
    while (top[x] != top[y]) { if (dep[top[x]] < dep[top[y]]) swap(x, y); x = fa[top[x]]; }
    return dep[x] < dep[y] ? x : y;
}
inline int dis(int x, int y) { return dep[x] + dep[y] - 2 * dep[lca(x, y)]; }

namespace Case1 // 4pts
{
    int rt;
    inline int _f(int u, int v)
    {
        if (u == rt) { return v == rt ? 1 : 2; }
        if (v == rt) { return 2; } // a_u={x,x,...,x}, a_v=x,x,...,x, x<{x,x,...,x}
        if (u == v) { return 1; } 
        return 3; // 1+[a_u>a_v]+[a_rt>a_v]
    } 
    void work()
    {
        for (int i = 1; i <= n; ++i) { if (e[i].size() > 1) { rt = i; break; } }
        read(m); vector<int> S, X, Y;
        for (int i = 1, s, t, ox, oy, r, res; i <= m; ++i) 
        { 
            read(s, t, ox, oy, r); res = 0;
            S.clear(); X.clear(); Y.clear();
            if (s == t) { S.pbk(s); }
            else if (s != rt && t != rt) { S.pbk(s); S.pbk(rt); S.pbk(t); }
            else { S.pbk(rt); S.pbk(s + t - rt); }
            if (ox == 0) { X.pbk(s); } else { X = S; }
            if (oy == 0) { Y.pbk(t); } else { Y = S; }
            for (int x : X) for (int y : Y) { res+= _f(x, y) <= r ? 1 : 0; }
            write(res); putchar(0xa);
        }
    }
}
namespace Case2 // r=1; 4pts
{
    inline void work()
    {
        read(m); 
        for (int i = 1, s, t, ox, oy, r, res; i <= m; ++i)
        {
            read(s, t, ox, oy, r); res = 0; 
            if (ox == 0 && oy == 0) { write((s == t ? 1 : 0)); putchar(0xa); continue; }
            if (ox + oy == 1) { write(1); putchar(0xa); continue; }
            // ox = oy = 1
            res = dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1; write(res); putchar(0xa); 
        }
    }
}
namespace Case3 // r=2 && ox=oy=0 && B; 8pts
{
    int _dep[maxn], _s, _t, D; 
    inline void _dfs(int u, int ff) { _dep[u] = _dep[ff] + 1; for (int v : e[u]) if (ff != v) { _dfs(v, u); } }
    inline int _findMiddleNode(int u) 
    { 
        if (_dep[u] == _dep[_t] >> 1) return u; 
        for (int v : e[u]) if (_dep[v] < _dep[u]) { return _findMiddleNode(v); } 
    }

    int is_on_d[maxn];
    inline void _mark(int u) { is_on_d[u] = 1; for (int v : e[u]) if (_dep[v] < _dep[u]) { _mark(v); return; } }
    int dis_to_D[maxn];
    inline void _get(int u, int ff)
    {
        if (is_on_d[u]) { dis_to_D[u] = 0; } else { dis_to_D[u] = dis_to_D[ff] + 1; }
        for (int v : e[u]) if (v != ff) { _get(v, u); }
    }

    // int Tdep[maxn], Tfa[maxn];
    // inline void Tdfs(int u, int ff) { Tdep[u] = Tdep[(Tfa[u] = ff)] + 1; for (int v : e[u]) if (v != ff) { Tdfs(v, u); } }

    inline void work()
    {
        // maybe need the tree's D
        _dep[0] = 0;
        _dfs(1, 0);
        for (int i = 1; i <= n; ++i) if (_dep[_s] < _dep[i]) { _s = i; }
        _dfs(_s, 0); 
        for (int i = 1; i <= n; ++i) if (_dep[_t] < _dep[i]) { _t = i; }
        D = _dep[_t]; 
        int p = _findMiddleNode(_t);

        for (int i = 1; i <= n; ++i) is_on_d[i] = 0; 
        _mark(_t); _get(p, 0);

        // // a new tree(supposed p is its root)
        // Tdfs(p, 0);

        read(m);
        for (int i = 1, s, t, ox, oy, r; i <= m; ++i)
        {
            read(s, t, ox, oy, r);
            if (dis(s, t) != 1) { write(0); putchar(0xa); continue; }
            if (e[s].size() == 1) { write(1); putchar(0xa); continue; } // s is a leaf node
            // if (Tfa[t] == s) { write(1); putchar(0xa); continue; }
            if (is_on_d[s] && !is_on_d[t]) { write(1); putchar(0xa); continue; }
            if (is_on_d[s] && is_on_d[t] && abs(_dep[s] - _dep[p]) < abs(_dep[t] - _dep[p])) { write(1); putchar(0xa); continue; }
            if (!is_on_d[s] && is_on_d[t]) { write(0); putchar(0xa); continue; }
            if (!is_on_d[s] && !is_on_d[t] && dis_to_D[s] < dis_to_D[t]) { write(1); putchar(0xa); continue; }
            write(0); putchar(0xa); continue;
        }
    }
}
namespace Case4 // n<=10 && ox=oy=0 && B; 8pts
{
    ll _g[13][13]; // _g[x][y]:root x, y's value
    int _f[13][13], rt; 
    inline void dfs(int u, int ff)
    {
        if (e[u].size() == 1 && u != rt) { _g[rt][u] = 1; return; }
        for (int v : e[u]) if (v != ff) { dfs(v, u); _g[rt][u]+= _g[rt][v] * 11; }
    }
    inline void work()
    {
        for (int i = 1; i <= n; ++i) { rt = i; dfs(i, 0); }
        for (int x = 1; x <= n; ++x) for (int y = 1; y <= n; ++y)
        {
            _f[x][y] = 1; 
            for (int z = 1; z <= n; ++z) { if (_g[x][z] > _g[x][y]) { ++_f[x][y]; } }
        }
        read(m);
        for (int i = 1, s, t, ox, oy, r; i <= m; ++i)
        {
            read(s, t, ox, oy, r); 
            if (_f[s][t] <= r) { write(1); putchar(0xa); }
            else { write(0); putchar(0xa); }
        }
    }
}

int main() // suppose 1 is the root
{ 
    freopen("industry.in", "r", stdin); 
    freopen("industry.out", "w", stdout);
    read(C, n);
    for (int i = 1, u, v; i < n; ++i) { read(u, v); e[u].pbk(v); e[v].pbk(u); }
    dfs1(1, 0); dfs2(1, 1);

    if (C >= 1 && C <= 1) { Case1::work(); return 0; }
    if (C >= 2 && C <= 2) { Case2::work(); return 0; }
    if (C >= 3 && C <= 4) { Case3::work(); return 0; }
    if (C >= 5 && C <= 6) { Case4::work(); return 0; }

    return 0;
}
/*
Rule: 
x < x,x,...,x
x < {x,x,...,x}
*/