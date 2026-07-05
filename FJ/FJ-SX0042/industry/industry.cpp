#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5, M = N << 1;

int cid, n, m, deg[N];
int h[N], e[M], ne[M], idx;
inline void add(int a, int b) { e[idx] = b, ne[idx] = h[a], h[a] = idx++; }

int x[N], cx, y[N], cy;
void sub1() {
    int rt = 0;
    for (int i = 1; i <= n; i++) if (deg[i] == n - 1) { rt = i; break; }
    while (m--) {
        int u, v, ox, oy, r; scanf("%d%d%d%d%d", &u, &v, &ox, &oy, &r);
        if (u == v) { puts("1"); continue; }
        cx = cy = 0;
        // 1: root, 0: not root
        if (ox == 0) x[++cx] = u;
        else {  // path
            if (u == rt || v == rt) x[++cx] = u, x[++cx] = v;
            else x[++cx] = rt, x[++cx] = u, x[++cx] = v;
        }

        if (oy == 0) y[++cy] = v;
        else {
            if (u == rt || v == rt) y[++cy] = u, y[++cy] = v;
            else y[++cy] = rt, y[++cy] = u, y[++cy] = v;
        }
        
        int ans = 0;
        for (int i = 1; i <= cx; i++)
            for (int j = 1; j <= cy; j++) {
                // F(i, j) <= r?
                if (x[i] == y[j]) { ans++; continue; }
                if (x[i] != rt && y[j] != rt) ans += (r >= 3);
                if (x[i] != rt && y[j] == rt) ans += (r >= 2);
                if (x[i] == rt && y[j] != rt) ans += (r >= 2);
            }
        printf("%d\n", ans);
    }
}

int dep[N], sz[N], son[N], fa[N];
void dfs(int u, int father) {
    fa[u] = father, dep[u] = dep[father] + 1, sz[u] = 1;
    for (int i = h[u]; ~i; i = ne[i]) {
        int v = e[i]; if (v == father) continue;
        dfs(v, u), sz[u] += sz[v];
        if (!son[u] || (sz[son[u]] < sz[v])) son[u] = v;
    }
}
int top[N];
void dfs2(int u, int t) {
    top[u] = t;
    if (son[u]) dfs2(son[u], t);
    for (int i = h[u]; ~i; i = ne[i]) {
        int v = e[i]; if (v == fa[u] || v == son[u]) continue;
        dfs2(v, v);
    }
}

inline int lca(int u, int v) {
    while (top[u] ^ top[v]) {
        if (dep[top[u]] < dep[top[v]]) swap(u, v);
        u = fa[top[u]];
    }
    if (dep[u] > dep[v]) swap(u, v);
    return u;
}

inline int dis(int u, int v) { return dep[u] + dep[v] - 2 * dep[lca(u, v)] + 1; }
void sub2() {
    dfs(1, 0), dfs2(1, 1);
    while (m--) {
        int u, v, ox, oy, r; scanf("%d%d%d%d%d", &u, &v, &ox, &oy, &r);
        if (!ox && !oy) puts((u == v) ? "1" : "0");
        else if (!ox && oy) puts("1");
        else if (ox && !oy) puts("1");
        else printf("%d\n", dis(u, v));
    }
}
//--------------------------


int mxdep[N];
void dfs3(int u, int father) {
    mxdep[u] = 0, fa[u] = father;
    for (int i = h[u]; ~i; i = ne[i]) {
        int v = e[i]; if (v == father) continue;
        dfs3(v, u), mxdep[u] = max(mxdep[u], mxdep[v]);
    }
    mxdep[u]++;
}
vector<int> vec[N];
int rk[105][105], num[15], cnum;
long long R[N];
bool cmp(int a, int b) {    // a > b?
    while (a && b) {
        int x = a % 10, y = b % 10;
        if (x ^ y) return x > y;
        a /= 10, b /= 10;
    }
    return a > 0;
}

long long arr[105];
int car, cost[105];
inline void getrk(int rt) {
    dfs3(rt, 0);
    for (int i = 1; i <= n; i++) vec[i].clear();
    for (int i = 1; i <= n; i++) vec[mxdep[i]].push_back(i);
    int Max = 0;
    for (int i = 1; i <= n; i++) Max = max(Max, mxdep[i]);
    for (int i = 1; i <= Max; i++) {
        for (int u : vec[i]) {
            cnum = 0;
            for (int i = h[u]; ~i; i = ne[i]) {
                int v = e[i]; if (v == fa[u]) continue;
                num[++cnum] = R[v];
            }
            sort(num + 1, num + 1 + cnum);
            long long x = 0; for (int p = 1; p <= cnum; p++) x = x * 10ll + num[p];
            R[u] = x;
        }
        car = 0;
        for (int u : vec[i]) arr[++car] = R[u];
        sort(arr + 1, arr + 1 + car, cmp), car = unique(arr + 1, arr + 1 + car) - arr - 1;
        for (int u : vec[i]) R[u] = lower_bound(arr + 1, arr + 1 + car, R[u]) - arr;
    }
    // if (rt == 1) {
    //     for (int i = 1; i <= Max; i++, puts("")) {
    //         cout << '\t';
    //         for (int j : vec[i]) cout << j << ' ';
    //     }
    // }
    int now = n;
    for (int i = 1; i <= Max; i++) {
        car = 0;
        for (int u : vec[i]) arr[++car] = R[u];
        sort(arr + 1, arr + 1 + car, cmp);
        for (int j = 1; j <= car; j++) cost[j] = now--;
        for (int j = car - 1; j >= 1; j--) if (arr[j] == arr[j + 1]) cost[j] = cost[j + 1];
        // if (rt == 1) cout << '\t' << i << ' ' << now << endl;
        for (int u : vec[i]) {
            for (int j = 1; j <= car; j++) if (R[u] == arr[j]) { rk[rt][u] = cost[j]; break; }
        }
    }
}
void sub3() {
    for (int i = 1; i <= n; i++) getrk(i);
    // for (int i = 1; i <= n; i++, puts(""))
    //     for (int j = 1; j <= n; j++) cout << rk[i][j] << ' ';
    // puts("");

    dfs(1, 0), dfs2(1, 1);
    while (m--) {
        int u, v, ox, oy, r; scanf("%d%d%d%d%d", &u, &v, &ox, &oy, &r);
        puts((rk[u][v] <= r) ? "1" : "0");
    }
}

// I! Have! No! Idea!
// use base10? to compare?
// n<=10??
// aaaaaaaaaaaaaaaaaaaaaaaaaaa

int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    scanf("%d", &cid);
    scanf("%d", &n), idx = 0;
    for (int i = 1; i <= n; i++) h[i] = -1;
    for (int i = 1, a, b; i < n; i++) scanf("%d%d", &a, &b), add(a, b), add(b, a), ++deg[a], ++deg[b];
    scanf("%d", &m);
    if (cid == 1) return sub1(), 0;
    if (cid == 2) return sub2(), 0;
    sub3();
    return 0;
}