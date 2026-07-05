#include <bits/stdc++.h>
#define debug(...) fprintf(stderr, __VA_ARGS__)
using namespace std;
typedef long long ll;
namespace Sub1 {
int n;
const int M = 100005;
vector<int> g[M];
int fa[M];
void dfs1(int u, int f) {
    fa[u] = f;
    if (f) g[u].erase(find(g[u].begin(), g[u].end(), f));
    for (auto v : g[u]) {
        dfs1(v, u);
    }
}
int deg[M];
void solve() {
    scanf("%d", &n);
    for (int i = 1; i < n; i++) {
        int u, v;
        scanf("%d%d", &u, &v);
        g[u].push_back(v);
        g[v].push_back(u);
        deg[u]++, deg[v]++;
    }
    dfs1(1, 0);
    int cent = 1;
    for (int i = 1; i <= n; i++) if (deg[i] > 1) cent = i;
    int q;
    scanf("%d", &q);
    while (q--) {
        int s, t, ox, oy, r;
        scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
        int ans = 0;
        auto work = [&] (int x, int y) {
            if (x == cent) return (y == cent ? 1 : 2);
            return (y == x ? 1 : (y == cent ? 2 : 3));
        };
        set<int> S, T;
        S.insert(s);
        T.insert(t);
        if (ox && s != t) S.insert(cent), S.insert(t);
        if (oy && s != t) T.insert(s), T.insert(cent);
        for (auto f : S) for (auto F : T) ans += (work(f, F) <= r);
        printf("%d\n", ans);
    }
}
}
namespace Sub2 {

int n;
const int M = 100005;
vector<int> g[M];
int fa[M], dep[M], sz[M], son[M];
void dfs1(int u, int f) {
    fa[u] = f;
    dep[u] = dep[f] + 1;
    sz[u] = 1;
    if (f) g[u].erase(find(g[u].begin(), g[u].end(), f));
    for (auto v : g[u]) {
        dfs1(v, u);
        if (sz[v] > sz[son[u]]) {
            son[u] = v;
        }
        sz[u] += sz[v];
    }
}
int top[M], dfn[M], dfo, L[M], R[M], rk[M];
void dfs2(int u, int tp) {
    top[u] = tp;
    rk[dfn[u] = L[u] = ++dfo] = u;
    if (son[u]) dfs2(son[u], tp);
    for (auto v : g[u]) if (v != son[u]) {
        dfs2(v, v);
    }
    R[u] = dfo;
}
int LCA(int x, int y) {
    while (top[x] != top[y]) {
        if (dep[top[x]] < dep[top[y]]) swap(x, y);
        x = fa[top[x]];
    }
    return dep[x] < dep[y] ? x : y;
}

void solve() {
    scanf("%d", &n);
    for (int i = 1; i < n; i++) {
        int u, v;
        scanf("%d%d", &u, &v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs1(1, 0);
    dfs2(1, 1);
    int q;
    scanf("%d", &q);
    while (q--) {
        int s, t, ox, oy, r;
        scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
        if (!ox && !oy) {
            printf("%d\n", s == t ? 1 : 0);
        }
        else if (!ox || !oy) {
            printf("1\n");
        }
        else {
            printf("%d\n", dep[s] + dep[t] - dep[LCA(s, t)] * 2 + 1);
        }
    }
}
}
namespace Sub3 {
const int M = 2005;
const int bs = 233, P = 998244853;
struct Node {
    vector<int> vec;
    vector<ll> hsh;
    Node(){}
    void calc() {
        hsh.resize(vec.size());
        for (int i = 0; i < vec.size(); i++) {
            if (i == 0) hsh[i] = vec[i];
            else hsh[i] = (hsh[i - 1] * bs + vec[i]) % P;
        }
    }
    friend bool operator < (Node a, Node b) {
        int n = min(a.vec.size(), b.vec.size());
        int L = 1, R = n;
        while (L <= R) {
            int mid = (L + R) >> 1;
            if (a.hsh[mid] == b.hsh[mid]) L = mid + 1;
            else R = mid - 1;
        }
        if (R < n) return a.vec[R] < b.vec[R];
        else return a.vec.size() < b.vec.size();
    }
    friend bool operator == (Node a, Node b) {
        if (a.vec.size() != b.vec.size()) return false;
        int n = min(a.vec.size(), b.vec.size());
        int L = 1, R = n;
        while (L <= R) {
            int mid = (L + R) >> 1;
            if (a.hsh[mid] == b.hsh[mid]) L = mid + 1;
            else R = mid - 1;
        }
        if (R < n) return false;
        else return true;
    }
    // friend Node operator + (Node a, Node b) {
    //     a.vec.insert(a.vec.end(), b.vec.begin(), b.vec.end());
    //     a.calc();
    //     return a;
    // }
    void push_back(int v) {
        vec.push_back(v);
        calc();
    }
} dn[M << 1];
int n;
vector<int> g[M];
int fa[M], dep[M], sz[M], son[M];
void dfs1(int u, int f) {
    fa[u] = f;
    dep[u] = dep[f] + 1;
    sz[u] = 1;
    if (f) g[u].erase(find(g[u].begin(), g[u].end(), f));
    for (auto v : g[u]) {
        dfs1(v, u);
        if (sz[v] > sz[son[u]]) {
            son[u] = v;
        }
        sz[u] += sz[v];
    }
}
int top[M], dfn[M], dfo, L[M], R[M], rk[M];
void dfs2(int u, int tp) {
    top[u] = tp;
    rk[dfn[u] = L[u] = ++dfo] = u;
    if (son[u]) dfs2(son[u], tp);
    for (auto v : g[u]) if (v != son[u]) {
        dfs2(v, v);
    }
    R[u] = dfo;
}
int LCA(int x, int y) {
    while (top[x] != top[y]) {
        if (dep[top[x]] < dep[top[y]]) swap(x, y);
        x = fa[top[x]];
    }
    return dep[x] < dep[y] ? x : y;
}
inline void ad(Node &a, Node b, int off) {
    for (auto v : b.vec) a.push_back(v + off);
    a.calc();
}
inline bool smal(Node &a, Node b, int off) {
    for (auto &v : b.vec) v += off;
    b.calc();
    return a < b;
}
void dfs3(int u) {
    for (auto v : g[u]) {
        dfs3(v);
    }
    sort(g[u].begin(), g[u].end(), [&](int a, int b) {
        return dn[b] < dn[a];
    });
    for (auto v : g[u]) {
        // dn[u] = dn[u] + dn[v];
        ad(dn[u], dn[v], 1);
    }
    dn[u].push_back(1);
}
void dfs4(int u, Node up) {
    dn[u + n] = up;
    int pos = -1;
    for (int i = 0; i < g[u].size(); i++) {
        int v = g[u][i];
        if (smal(up, dn[v], -dep[u])) pos = i;
    }
    for (int i = 0; i < g[u].size(); i++) {
        int v = g[u][i];
        Node tmp;
        for (int j = 0; j < pos; j++) {
            if (j == i) continue;
            // tmp = tmp + dn[g[u][j]];
            ad(tmp, dn[g[u][j]], -dep[u] + 1);
        }
        ad(tmp, up, 1);
        // tmp = tmp + up;
        for (int j = pos; j < g[u].size(); j++) {
            if (j == i) continue;
            // tmp = tmp + dn[g[u][j]];
            ad(tmp, dn[g[u][j]], -dep[u] + 1);
        }
        tmp.push_back(1);
        dfs4(v, tmp);
    }
}
int KTH(int u, int step) {
    while (step) {
        if (dfn[u] - dfn[top[u]] >= step) return rk[dfn[u] - step];
        step -= dfn[u] - dfn[top[u]] + 1;
        u = fa[top[u]];
    }
    return u;
}
int ord[M << 1], RK[M << 1];
void solve() {
    scanf("%d", &n);
    for (int i = 1; i < n; i++) {
        int u, v;
        scanf("%d%d", &u, &v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs1(1, 0);
    dfs2(1, 1);
    dfs3(1);
    dfs4(1, Node());
    // exit(0);
    for (int i = 1; i <= n * 2; i++) ord[i] = i;
    sort(ord + 1, ord + n * 2, [&](int a, int b) {
        return dn[b] < dn[a];
    });
    for (int i = 1; i <= n * 2; i++) {
        if (i == 1) RK[ord[i]] = 1;
        else if (dn[ord[i]] == dn[ord[i - 1]]) RK[ord[i]] = RK[ord[i - 1]];
        else RK[ord[i]] = i;
    }
    // for (auto v : dn[2].vec) printf("%d ", v);
    // puts("");
    int q;
    scanf("%d", &q);
    while (q--) {
        int s, t, ox, oy, r;
        scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
        auto get = [&](int rt, int v) {
            if (!(L[v] <= L[rt] && R[v] >= R[rt])) return v;
            return n + KTH(rt, dep[rt] - dep[v] - 1);
        };
        if (s == t) {
            printf("1\n");
            continue;
        }
        int cur = RK[get(s, t)], ans = 1;
        // if (q == 0) debug("cur %d %d\n", cur, RK[get(s, 2)]);
        for (int j = 1; j <= n; j++) {
            int R = 0;
            if (j == s) R = 0;
            else R = RK[get(s, j)];
            // if (q == 2) debug("%d %d\n", j, R);
            ans += (R < cur);
            // if (R < cur && q == 0) debug("go:%d\n", j);
        }
        if (ans <= r) printf("1\n");
        else printf("0\n");
    }
}
}
signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int ct;
    scanf("%d", &ct);
    // ct = 5;
    if (ct == 1) Sub1::solve();
    if (ct == 2) Sub2::solve();
    Sub3::solve();
    return 0;
}