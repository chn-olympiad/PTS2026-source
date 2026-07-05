#include <bits/stdc++.h>
const int N = 1e5 + 10;
int a[N], n, cid, T, d[N], m;
std::vector <int> e[N], son[N];
int dep[N], fa[N][30];
void dfs (int u, int from) {
    for (int v : e[u]) {
        if (v == from) continue;
        dep[v] = dep[u] + 1;
        dfs (v, u);
        fa[v][0] = u;
    }
}
int lca (int u, int v) {
    if (dep[u] < dep[v]) std::swap (u, v);
    for (int i = 20; i >= 0; i--)
        if (dep[fa[u][i]] >= dep[v])
            u = fa[u][i];
    for (int i = 20; i >= 0; i--)
        if (fa[u][i] != fa[v][i])
            u = fa[u][i], v = fa[v][i];
    if (u == v) return u;
    return fa[u][0];
}
int dis (int u, int v) { return dep[u] + dep[v] - 2 * dep[lca (u, v)] + 1; }
namespace P1 {
    int rt;
    int f (int x, int y) {
        if (x == rt) return y == rt ? 1 : 2;
        if (y == x) return 1;
        if (y == rt) return 2;
        return 3;
    }    
    void work (int x, int y, int s, int t, int r) {
        int X[4], Y[4], t1 = 0, t2 = 0;
        if (x == y) X[++t1] = x;
        else if (x == rt || y == rt) X[++t1] = x, X[++t1] = y;
        else X[++t1] = x, X[++t1] = y, X[++t1] = rt;
        if (s == t) Y[++t2] = s;
        else if (s == rt || t == rt) Y[++t2] = s, Y[++t2] = t;
        else Y[++t2] = s, Y[++t2] = t, Y[++t2] = rt;
        int ans = 0;
        for (int i = 1; i <= t1; i++)
            for (int j = 1; j <= t2; j++)
                ans += f (X[i], Y[j]) <= r;
        printf ("%d\n", ans);
    }
    void main () {
        for (int i = 1; i <= n; i++)
            if (d[i] == n - 1)
                rt = i;
        scanf ("%d", &m);
        for (int i = 1; i <= m; i++) {
            int s, t, ox, oy, r;
            scanf ("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            if (ox && oy) work (s, t, s, t, r);
            else if (ox) work (s, t, t, t, r);
            else if (oy) work (s, s, s, t, r);
            else work (s, s, t, t, r);
        }
    }
}
namespace P2 {
    void main () {
        scanf ("%d", &m);
        for (int i = 1; i <= m; i++) {
            int s, t, ox, oy, r;
            scanf ("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            if (ox && oy) printf ("%d\n", dis (s, t));
            else if (ox) printf ("1\n");
            else if (oy) printf ("1\n");
            else printf ("%d\n", s == t);
        }
    }
}
namespace P3 {
    struct Node {
        int id; std::string x;
        bool operator < (const Node &rhs) const { return x < rhs.x; }
    }a[N];
    std::vector <std::string> stk;
    void dfs (int u, int from) {
        a[u].x = "0";
        for (int v : e[u]) {
            if (v == from) continue;
            dfs (v, u);
        }
        stk.clear ();
        for (int v : e[u])
            if (v != from)
                stk.push_back (a[v].x);
        std::sort (stk.begin (), stk.end ());
        for (std::string &x : stk) a[u].x += x;
        a[u].x += "1";
        a[u].id = u;
    }
    void main () {
        scanf ("%d", &m);
        for (int i = 1; i <= m; i++) {
            int s, t, ox, oy, r;
            scanf ("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
            dfs (s, 0);
            std::sort (a + 1, a + n + 1);
            int ans = 0;
            for (int l = 1; l <= n; ) {
                int r = l;
                while (a[r + 1].x == a[l].x) r++;
                for (int i = l; i <= r; i++)
                    if (a[i].id == t)
                        ans = l;
                l = r + 1;
            }
            printf ("%d\n", ans <= r);
        }
    }
}
int main () {
    freopen ("industry.in", "r", stdin);
    freopen ("industry.out", "w", stdout);
    scanf ("%d", &cid);
    scanf ("%d", &n);
    for (int i = 1; i <= n; i++) d[i] = 0;
    for (int i = 1; i < n; i++) {
        int u, v;
        scanf ("%d%d", &u, &v);
        e[u].push_back (v);
        e[v].push_back (u);
        d[u]++, d[v]++;
    }
    dep[1] = 1;
    dfs (1, 0);
    for (int j = 1; j <= 20; j++)
        for (int i = 1; i <= n; i++)
            fa[i][j] = fa[fa[i][j - 1]][j - 1];
    if (cid == 1) P1::main ();
    else if (cid == 2) P2::main ();
    else P3::main ();
    fclose (stdin);
    fclose (stdout);
    return 0;
}