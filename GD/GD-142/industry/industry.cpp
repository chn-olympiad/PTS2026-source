#include <algorithm>
#include <iostream>

const int N = 1e5 + 7;
#define rep(i,a,b) for(int i(a);i<=(b);++i)

int n, m, c, root;
std::basic_string<int> g[N];

int fa[N], at[N], dep[N];
void dfs(int u) {
    dep[u] = dep[fa[u]] + 1;
    int q = fa[u], p = at[q], r = at[p];
    if(dep[q] - dep[p] == dep[p] - dep[r]) at[u] = r;
    else at[u] = q; 
    for(int& v: g[u]) {
        if(v != fa[u]) {
            fa[v] = u, dfs(v);
        }
    }
}

inline int lca(int x, int y) {
    if(dep[x] < dep[y]) std::swap(x, y);
    while(dep[x] > dep[y]) 
        if(dep[at[x]] > dep[y]) x = at[x];
        else x = fa[x];
    while(x != y)
        if(at[x] == at[y]) x = fa[x], y = fa[y];
        else x = at[x], y = at[y];
    return x;
}

typedef std::basic_string<int> vector;
vector mem[N];

int xd[N], xf[N];
void dfs2(int u) {
    xd[u] = 0;
    for(int& v: g[u]) if(v != xf[u]) 
        xf[v] = u, dfs2(v), xd[u] = std::max(xd[u], xd[v] + 1);
    mem[xd[u]] += u;
}

inline int compare(const vector& a, const vector& b) {
    // check if a<b
    int l = std::min(a.size(), b.size());
    for(int i = 0; i < l; ++i)
        if(a[i] < b[i]) return 1;
    return a.size() < b.size();
}

int rk[N], nex[N];
vector prud[N];
int work(int x, int y) {
    rep(i, 0, n) mem[i].clear(), nex[i] = 0;
    xf[x] = 0, dfs2(x);
    int top = 0;
    rep(i, 0, n) {
        if(mem[i].empty()) break;
        for(int& j: mem[i]) {
            prud[j].clear();
            for(int& v: g[j]) {
                if(v == xf[j]) continue;
                prud[j] += rk[v];
            }
            std::sort(prud[j].begin(), prud[j].end(), std::greater<int>());
        }
        std::sort(mem[i].begin(), mem[i].end(), [](int x, int y) {
            return compare(prud[x], prud[y]);
        });
        int las = 0;
        for(int& j: mem[i]) {
            ++top;
            if(las && prud[j] == prud[las]) rk[j] = rk[las];
            else nex[rk[las]] = rk[j] = top, las = j;
        }
        nex[rk[las]] = top;
    }
   //     if(x == 13 && y == 20) {
   //         std::cerr << "rk" << rk[y] << ' ' << nex[rk[y]] << "\n";
   //     }
    // std::cerr<< y << ' ' << rk[y] << "\n";
    return n - nex[rk[y]] + 1;
}

inline int solve(int x, int y, int u, int v, int r) {
    if(c == 1) {
        if(x == y) return 1;
        if(y == root) std::swap(x, y), std::swap(u, v);
        auto calc = [](int u, int v, int r) {
            if(u) return r >= 2;
            if(v) return r >= 2;
            return r >= 3;
        };
        vector path;
        if(x == root) path = {1, 0};
        else path = {0, 1, 0};
        vector px = u ? path : vector{x == root};
        vector py = v ? path : vector{y == root};
        int res = 0;
        for(int& a: px) for(int& b: py) res += calc(a, b, r);
        return res;
    } else if(c == 2) {
        // r == 1
        if(!u && !v) return x == y;
        if(u && v) return dep[x] + dep[y] - 2 * dep[lca(x, y)] + 1;
        return 1;
    }
    if(u == 0 && v == 0) {
        return work(x, y) <= r;
    }
    return 1;
}

int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    std::ios::sync_with_stdio(0), std::cin.tie(0), std::cout.tie(0);
    std::cin >> c >> n;
    for(int t = n, x, y; --t; ) {
        std::cin >> x >> y;
        g[x] += y, g[y] += x;
    }
    dfs(1);
    if(c == 1) root = g[1].size() == 1 ? g[1][0] : 1;
    std::cin >> m;
    while(m--) {
        int x, y, u, v, r;
        std::cin >> x >> y >> u >> v >> r;
        std::cout << solve(x, y, u, v, r) << "\n";
    }
}
