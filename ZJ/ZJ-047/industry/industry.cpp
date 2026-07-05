#include<bits/stdc++.h>
using namespace std; 

namespace Main {

#define ld long double
#define all(x) begin(x), end(x) 
#define rep(i, l, r) for(int i(l), END##i(r); i <= END##i; ++ i) 
#define per(i, r, l) for(int i(r), END##i(l); i >= END##i; -- i) 

template<class T>
inline void cmin(T& x, const T& y) { x = min(x, y); } 
template<class T>
inline void cmax(T& x, const T& y) { x = max(x, y); } 

const int N = 1e5 + 10; 

int tstid; 
int n, Q;
int deg[N]; 
struct edge {
    int to, nex;
}e[N << 1]; int idx, head[N];
inline void add(int u, int v) {
    e[++ idx] = { v, head[u] }; 
    head[u] = idx; 
} 

namespace Sub1 {

void solve(int s, int t, int ox, int oy, int r) {
    if (deg[s] == 1 && deg[t] == 1) {
        if (ox + oy == 0) {
            printf ("%d\n", r >= 3); 
            return; 
        } 
        if (ox + oy == 1) {
            printf ("%d\n", min(r, 3)); 
            return; 
        } 
        if (ox + oy == 2) {
            int ans = 2 * min(r, 3); // leaf be root
            ans += 1 + 2 * (r >= 2); // root be root
            printf ("%d\n", ans); 
            return; 
        }
    } else {
        if (deg[s] > 1 && deg[t] > 1) {
            puts("1"); 
            return; 
        } else {
            if (ox + oy == 0) {
                printf ("%d\n", (r >= 2)); 
                return; 
            } 
            if (ox + oy == 1) {
                printf ("%d\n", min(r, 2)); 
                return; 
            } 
            if (ox + oy == 2) {
                printf ("%d\n", 2 * min(r, 2)); 
                return; 
            }
        }
    }
}

signed main() { 
    while (Q --) { 
        int s = 0, t = 0, ox = 0, oy = 0, r = 0; 
        scanf ("%d%d%d%d%d", &s, &t, &ox, &oy, &r); 
        solve(s, t, ox, oy, r); 
    } 
    return 0; 
} 

} // namespace Sub1; 



namespace Sub2 {

int dep[N]; 
int fa[N], lb[N]; 
void dfs(int u) {
    dep[u] = dep[fa[u]] + 1; 
    int p = fa[u]; 
    int q = lb[p], r = lb[q]; 
    if (dep[p] - dep[q] == dep[q] - dep[r]) 
        lb[u] = r; 
    else lb[u] = p; 
    for (int i = head[u], v; v = e[i].to, i; i = e[i].nex) {
        if (v == fa[u]) continue; 
        fa[v] = u; dfs(v); 
    }
} 
int Lca(int u, int v) {
    if (dep[u] < dep[v]) 
        swap(u, v); 
    while (dep[u] > dep[v]) 
        if (dep[lb[u]] >= dep[v]) 
            u = lb[u]; 
        else u = fa[u]; 
    while (u ^ v) 
        if (lb[u] ^ lb[v]) 
            u = lb[u], v = lb[v]; 
        else u = fa[u], v = fa[v]; 
    return u; 
} 
int Dis(int u, int v) {
    return dep[u] + dep[v] - 2 * dep[Lca(u, v)] + 1; 
}

void solve(int s, int t, int ox, int oy) {
    int ans = 0, d = Dis(s, t); 
    if (ox == 1 && oy == 1) 
        ans = d; 
    else if (ox == 1 || oy == 1) 
        ans = 1; 
    printf ("%d\n", ans); 
}

signed main() {
    dfs(1); 
    while (Q --) { 
        int s = 0, t = 0, ox = 0, oy = 0, r = 0; 
        scanf ("%d%d%d%d%d", &s, &t, &ox, &oy, &r); 
        solve(s, t, ox, oy); 
    } 
    return 0; 
} 

} // namespace Sub2; 

struct Node {
    vector<Node>vec; 
}f[N]; 
bool equa(const Node& lsh, const Node& rsh) {
    if (lsh.vec.size() != rsh.vec.size()) 
        return 0; 
    rep(i, 0, (int)(lsh.vec.size()) - 1) 
        if (!equa(lsh.vec[i], rsh.vec[i])) 
            return 0; 
    return 1; 
} 
bool cmp(const Node& lsh, const Node& rsh) {
    int pt = 0; 
    int szl = (int)(lsh.vec.size()) - 1; 
    int szr = (int)(rsh.vec.size()) - 1; 
    while (pt <= szl && pt <= szr) {
        if (cmp(lsh.vec[pt], rsh.vec[pt]))
            return 1;
        else if (!equa(lsh.vec[pt], rsh.vec[pt])) 
            return 0; 
        ++ pt; 
    } 
    return szl > szr; 
}

namespace Sub3 {

int timer, nde[N]; 
int dfn[N], lft[N]; 
void dfs1(int u, int fath) {
    nde[dfn[u] = ++ timer] = u; 
    for (int i = head[u], v; v = e[i].to, i; i = e[i].nex) {
        if (v == fath) continue; 
        dfs1(v, u); 
    } 
    lft[u] = timer; 
} 
void dfs2(int u, int fath) {
    for (int i = head[u], v; v = e[i].to, i; i = e[i].nex) {
        if (v == fath) continue; 
        dfs2(v, u); 
    }  
    rep(i, dfn[u] + 1, lft[u]) 
        f[u].vec.emplace_back(f[nde[i]]); 
    sort(all(f[u].vec), cmp); 
}
int m, rnk[N]; 
void set_rnk() {
    m = 0; 
    vector<pair<Node, int> >cand; 
    rep(i, 1, n) 
        cand.emplace_back(f[i], i); 
    sort(all(cand), [](const pair<Node, int>& lsh, const pair<Node, int>& rsh) -> bool {
        return cmp(lsh.first, rsh.first); 
    }); 
    rep(i, 0, n - 1) {
        if (i == 0 || !equa(cand[i].first, cand[i - 1].first)) 
            ++ m; 
        rnk[cand[i].second] = m; 
    }
}

signed main() {
    while (Q --) {
        int s = 0, t = 0, ox = 0, oy = 0, r = 0; 
        scanf ("%d%d%d%d%d", &s, &t, &ox, &oy, &r);  
        rep(i, 1, n) f[i].vec.clear(); 
        timer = 0; 
        dfs1(s, 0); 
        dfs2(s, 0); 
        set_rnk(); 
        printf ("%d\n", rnk[t] <= r); 
    }
    return 0; 
}

} // namespace Sub3; 

void ERoRain() { 
    scanf ("%d%d", &tstid, &n); 
    rep(i, 1, n - 1) { 
        int u = 0, v = 0; 
        scanf ("%d%d", &u, &v); 
        add(u, v); add(v, u); 
        ++ deg[u]; ++ deg[v]; 
    } 
    scanf ("%d", &Q); 
    if (tstid == 1) { 
        Sub1::main(); 
        return; 
    } 
    if (tstid == 2) { 
        Sub2::main(); 
        return; 
    } 
    Sub3::main(); 
    return; 
} 

signed main() {
    ld start_time = clock(); 
    int T = 1; 
    while (T --) ERoRain(); 
    fprintf (stderr, "Time : %Lfs\n", (clock() - start_time) / CLOCKS_PER_SEC); 
    return 0; 
}

} signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout); 
    Main::main(); 
    return 0; 
}