#include <bits/stdc++.h>
#define ll long long
#define ull unsigned long long
using namespace std;
inline ll Read() {
    int sig = 1; ll x = 0; char c = getchar();
    while(!isdigit(c)) { if(c == '-') sig = -1; c = getchar(); }
    while(isdigit(c)) x = (x << 3) + (x << 1) + (c ^ '0'), c = getchar();
    return x * sig;
}
void Write(ll x) {
    if(x < 0) putchar('-'), x = -x;
    if(x > 9) Write(x / 10);
    putchar(x % 10 + 48);
}
const int N = 100005;
int C, n, fa[N], deptree[N], depfa[N];
vector<int> e[N];
ull f[N], g[N], sum[N];
inline ull Shift(ull x) {
    x ^= x << 54;
    x ^= x >> 5;
    x ^= x << 10;
    return x;
}
void Dfs(int u, int _fa) {
    int i; f[u] = 1, sum[u] = 0, fa[u] = _fa;
    deptree[u] = 1;
    for(auto v : e[u]) if(v != _fa) {
        Dfs(v, u), f[u] += Shift(f[v]), sum[u] += Shift(f[v]);
        deptree[u] = max(deptree[u], deptree[v] + 1);
    }
}
void Dfs2(int u, int _fa) {
    if(_fa) sum[u] += Shift(g[u]);
    vector<int> pre(e[u].size()), suf(e[u].size());
    int i, siz = e[u].size();
    for(i = 0; i < siz; i++) {
        if(e[u][i] == _fa) pre[i] = depfa[u];
        else pre[i] = deptree[e[u][i]] + 1;
        if(i) pre[i] = max(pre[i], pre[i - 1]);
    }
    for(i = siz - 1; i >= 0; i--) {
        if(e[u][i] == _fa) suf[i] = depfa[u];
        else suf[i] = deptree[e[u][i]] + 1;
        if(i < siz - 1) suf[i] = max(suf[i], suf[i + 1]);
    }
    for(i = 0; i < siz; i++) {
        int v = e[u][i];
        if(v != _fa) {
            int d = 1;
            if(i) d = max(d, pre[i - 1]);
            if(i < siz - 1) d = max(d, suf[i + 1]);
            depfa[v] = d + 1, g[v] = sum[u] - Shift(f[v]) + 1, Dfs2(v, u);
        }
    }
}
inline ull GetHash(int u, int v) {
    if(v == fa[u]) return f[u];
    if(v == 0) return sum[u] + 1;
    return sum[u] - Shift(f[v]) + 1;
}
inline int GetDep(int u, int v) {
    if(v == fa[u]) return deptree[u];
    if(v == 0) return max(deptree[u], depfa[u]);
    return depfa[v] - 1;
}
struct Tree { int u, v; }a[N << 2];
int tot, idf[N], rk[N << 2];
vector<int> vec[N], id[N], _id[N];
inline int Comp(Tree x, Tree y) { // -1 : < | 0 : = | 1 : >
    // cerr << "Comp " << x.u << ' ' << x.v << " | " << y.u << ' ' << y.v << endl;
    int du = GetDep(x.u, x.v), dv = GetDep(y.u, y.v);
    if(du != dv) return du > dv ? 1 : -1;
    // cerr << "QwQ" << endl;
    vector<int> vecx, vecy;
    int i, sizx = e[x.u].size(), sizy = e[y.u].size();
    for(i = 0; i < sizx; i++) if(e[x.u][i] != x.v) vecx.emplace_back(rk[_id[x.u][i]]);
    for(i = 0; i < sizy; i++) if(e[y.u][i] != y.v) vecy.emplace_back(rk[_id[y.u][i]]);
    sizx -= x.v > 0, sizy -= y.v > 0;
    sort(vecx.begin(), vecx.end()), reverse(vecx.begin(), vecx.end());
    sort(vecy.begin(), vecy.end()), reverse(vecy.begin(), vecy.end());
    // if(sizx && sizy) cerr << vecx[0] << ' ' << vecy[0] << endl;
    for(i = 0; i < min(sizx, sizy); i++) if(vecx[i] != vecy[i]) return vecx[i] > vecy[i] ? 1 : -1;
    return sizx > sizy ? 1 : (sizx == sizy ? 0 : -1);
}
bool cmp(int x, int y) { return Comp(a[x], a[y]) == -1; }
int GetRk(int u, int fa, int t) {
    if(u == t) {
        if(fa == 0) return idf[t];
        int i, siz = e[u].size();
        for(i = 0; i < siz; i++) if(e[u][i] == fa) return id[u][i];
    }
    for(auto v : e[u]) if(v != fa) {
        int res = GetRk(v, u, t);
        if(res) return res;
    }
    return 0;
}
void Calc(int &res, int u, int fa, int _rk) {
    if(fa == 0) res += rk[idf[u]] > _rk;
    int i, siz = e[u].size();
    for(i = 0; i < siz; i++) if(e[u][i] != fa) Calc(res, e[u][i], u, _rk);
    else res += rk[id[u][i]] > _rk;
}
bool GetChain(vector<int> &chain, int u, int fa, int t) {
    if(u == t) { chain.emplace_back(u); return true; }
    for(auto v : e[u]) if(v != fa) {
        if(GetChain(chain, v, u, t)) {
            chain.emplace_back(u); return true;
        }
    }
    return false;
}
int SolveSingle(int s, int t, int r) {
    int id = GetRk(s, 0, t), res = 0;
    // cerr << id << endl;
    Calc(res, s, 0, rk[id]);
    // cerr << res << endl;
    return res < r;
}
void Solve_bf() {
    int s = Read(), t = Read(), ox = Read(), oy = Read(), r = Read();
    vector<int> cx, cy; ll res = 0;
    if(ox) GetChain(cx, s, 0, t);
    else cx.emplace_back(s);
    if(oy) GetChain(cy, s, 0, t);
    else cy.emplace_back(t);
    for(auto x : cx) for(auto y : cy) res += SolveSingle(x, y, r);
    Write(res), putchar('\n');
}
namespace Sub1 {
    int anc[19][N], dep[N];
    void _Dfs(int u, int fa) {
        int i; anc[0][u] = fa, dep[u] = dep[fa] + 1;
        for(i = 1; i < 19; i++) anc[i][u] = anc[i - 1][anc[i - 1][u]];
        for(auto v : e[u]) if(v != fa) _Dfs(v, u);
    }
    int Dis(int u, int v) {
        int i, res = dep[u] + dep[v];
        if(dep[u] > dep[v]) swap(u, v);
        for(i = 18; i >= 0; i--) if(((dep[v] - dep[u]) >> i) & 1) v = anc[i][v];
        if(u == v) {
            res -= dep[anc[0][u]] * 2 + 1;
            return res;
        }
        for(i = 18; i >= 0; i--) if(anc[i][u] != anc[i][v]) u = anc[i][u], v = anc[i][v];
        res -= dep[anc[1][u]] * 2 + 1;
        return res;
    }
    void Solve() {
        int i, T; _Dfs(1, 0), T = Read();
        while(T--) {
            int s = Read(), t = Read(), ox = Read(), oy = Read(), r = Read();
            if(!ox && !oy) Write(s == t), putchar('\n');
            else if(!ox || !oy) printf("1\n");
            else Write(Dis(s, t)), putchar('\n');
        }
    }
}
namespace Sub2 {
    int nxt[N];
    void Solve() {
        int i, j, T = Read();
        for(i = 1; i <= n; i++) {
            int siz = e[i].size(); nxt[i] = 0;
            for(j = 0; j < siz; j++) nxt[i] = max(nxt[i], rk[_id[i][j]]);
        }
        while(T--) {
            int s = Read(), t = Read(), ox = Read(), oy = Read(), r = Read();
            int siz = e[t].size(), res = 0;
            for(i = 0; i < siz; i++) if(e[t][i] == s) res = rk[id[t][i]] == nxt[s];
            Write(res), putchar('\n');
        }
    }
}
namespace Sub3 {
    int rt, cnt[5];
    void Init(int u) {
        if(u == rt) cnt[3] = 0, cnt[2] = 1, cnt[1] = n - 1;
        else cnt[3] = 1, cnt[2] = 1, cnt[1] = n - 2;
    }
    int Get(int x, int y) {
        if(x == rt) return y == rt ? 2 : 1;
        else return y == x ? 3 : (y == rt ? 2 : 1);
    }
    vector<int> GetChain(int x, int y) {
        if(x == y) return {x};
        if(x == rt || y == rt) return {x, y};
        return {x, y, rt};
    }
    int Calc(int x, int y, int r) {
        int i, _rk = Get(x, y), t = 0; Init(x);
        for(i = _rk + 1; i <= 3; i++) t += cnt[i];
        return t < r;
    }
    void Solve() {
        int i, T = Read(); rt = 0;
        for(i = 1; i <= n; i++) if(e[i].size() > e[rt].size()) rt = i;
        while(T--) {
            int s = Read(), t = Read(), ox = Read(), oy = Read(), r = Read(), res = 0;
            vector<int> vecx, vecy;
            if(ox) vecx = GetChain(s, t);
            else vecx.emplace_back(s);
            if(oy) vecy = GetChain(s, t);
            else vecy.emplace_back(t);
            for(auto x : vecx) for(auto y : vecy) res += Calc(x, y, r);
            Write(res), putchar('\n');
        }
    }
}
int main() {
    freopen("industry.in", "r", stdin), freopen("industry.out", "w", stdout);
    // freopen("err.txt", "w", stderr);
    int i, j; C = Read(), n = Read();
    for(i = 1; i < n; i++) {
        int u = Read(), v = Read();
        e[u].emplace_back(v), e[v].emplace_back(u);
    }
    if(C == 1) {
        Sub3::Solve();
        return 0;
    }
    if(C == 2) {
        Sub1::Solve();
        return 0;
    }
    Dfs(1, 0), depfa[1] = 1, Dfs2(1, 0);
    for(i = 1; i <= n; i++) {
        int siz = e[i].size(); id[i].resize(siz), _id[i].resize(siz);
        a[++tot] = {i, 0}, idf[i] = tot, vec[GetDep(i, 0)].emplace_back(tot);
        for(j = 0; j < siz; j++) {
            int v = e[i][j]; id[i][j] = ++tot;
            a[tot] = {i, v}, vec[GetDep(i, v)].emplace_back(tot);
        }
    }
    for(i = 1; i <= n; i++) {
        int siz = e[i].size(), k;
        for(j = 0; j < siz; j++) {
            int v = e[i][j], _siz = e[v].size();
            for(k = 0; k < _siz; k++) if(e[v][k] == i) _id[v][k] = id[i][j];
        }
    }
    int cur = 0;
    for(i = 1; i <= n; i++) if(!vec[i].empty()) {
        int siz = vec[i].size();
        cur++, sort(vec[i].begin(), vec[i].end(), cmp);
        for(j = 0; j < siz; j++) {
            if(j && Comp(a[vec[i][j]], a[vec[i][j - 1]])) cur++;
            rk[vec[i][j]] = cur;
            // cerr << "RK " << vec[i][j] << ' ' << cur << endl;
        } 
    }
    if(C >= 3 && C <= 4) {
        Sub2::Solve();
        return 0;
    }
    // if(C >= 5 && C <= 8) {
    int T = Read();
    while(T--) Solve_bf();
    // }
    // for(i = 1; i <= n; i++) {
    //     for(auto v : vec[i]) {
    //         cerr << v << " : " << a[v].u << ' ' << a[v].v << ' ' << rk[v] << endl;
    //     }
    // }
    // cerr << endl;
    // for(i = 1; i <= n; i++) cerr << depfa[i] << ' ' << deptree[i] << endl;
    // for(i = 1; i <= n; i++) {
    //     cerr << i << " : " << GetDep(i, 0) << " | ";
    //     for(auto v : e[i]) cerr << v << ' ' << GetDep(i, v) << " | ";
    //     cerr << endl;
    // }
}