#include<bits/stdc++.h>
#define pii pair<int, int>
#define fi first
#define se second
#define mkp make_pair
using namespace std;
const int maxn = 300005;
const double eps = 1e-10;
int sid, n, m, rt;
int fa[maxn], dep[maxn], st[maxn];
vector<int> a[maxn], b[maxn];
int id[maxn];
mt19937 rnd(time(0));
struct qry {int y, r, id;};
vector<qry> q[maxn];
int ans[maxn];
struct HeigeTree {
    int son[maxn][2], sz[maxn], cnt, s[maxn], rid[maxn];
    int dd[maxn];
    double vl[maxn], vr[maxn];
    vector<int> tmp;
    void clear() {for (int i = 0; i <= cnt; i++) rid[i] = son[i][0] = son[i][1] = dd[i] = sz[i] = s[i] = vl[i] = vr[i] = 0; cnt = rt = 0;}
    void pushup(int k) {sz[k] = sz[son[k][0]] + sz[son[k][1]] + s[k]; dd[k] = dd[son[k][0]] + dd[son[k][1]] + 1;}
    int cmp(int x, int y) {
        for (int i = 0; i < min(b[x].size(), b[y].size()); i++) {
            double s = vl[id[b[x][i]]] + vr[id[b[x][i]]] - vl[id[b[y][i]]] - vr[id[b[y][i]]];
            if (s > eps) return -1;
            if (s < -eps) return 1;
        }
        if (b[x].size() > b[y].size()) return 1;
        if (b[y].size() > b[x].size()) return -1;
        return 0;
    }
    void dfs(int k) {
        if (!k) return;
        dfs(son[k][0]);
        tmp.push_back(k);
        dfs(son[k][1]);
    }
    int build(int l, int r, double ll, double rr) {
        if (l > r) return 0;
        int mid = l + r >> 1; int k = tmp[mid];
        vl[k] = ll, vr[k] = rr;
        son[k][0] = build(l, mid - 1, ll, (ll + rr) / 2); son[k][1] = build(mid + 1, r, (ll + rr) / 2, rr);
        pushup(k);
        return k;
    }
    int rebuild(int k, double l, double r) {
        tmp.clear(); dfs(k);
        return build(0, (int)tmp.size() - 1, l, r);
    }
    pii ins(int k, int x, double l, double r) {
        if (!k) {sz[++cnt] = 1; dd[cnt] = 1; s[cnt] = 1; vl[cnt] = l, vr[cnt] = r; rid[cnt] = x; return mkp(cnt, cnt);}
        int p = cmp(rid[k], x), hg = 0;
        if (p == 0) s[k]++, hg = k;
        else if (p == -1) {
            pii tmp = ins(son[k][0], x, l, (l + r) / 2);
            son[k][0] = tmp.fi; hg = tmp.se;
        }
        else {
            pii tmp = ins(son[k][1], x, (l + r) / 2, r);
            son[k][1] = tmp.fi; hg = tmp.se;
        }
        pushup(k);
        if (dd[k] && rnd() % dd[k] == 0) k = rebuild(k, l, r);
        return mkp(k, hg);
    }
    int del(int k, int x, double l, double r) {
        int p = cmp(rid[k], x);
        if (p == 0) s[k]--;
        else if (p == -1) son[k][0] = del(son[k][0], x, l, (l + r) / 2);
        else son[k][1] = del(son[k][1], x, (l + r) / 2, r);
        pushup(k);
        if (dd[k] && rnd() % dd[k] == 0) k = rebuild(k, l, r);
        return k;
    }
    int query(int k, int x) {
        if (!k) return 0;
        int p = cmp(rid[k], x);
        if (p == 0) return sz[son[k][0]];
        if (p == -1) return query(son[k][0], x);
        if (p == 1) return sz[son[k][0]] + s[k] + query(son[k][1], x);
        return 114514;
    }
} T;
bool cmp(int x, int y) {return T.vl[id[x]] + T.vr[id[x]] < T.vl[id[y]] + T.vr[id[y]];}
void ins(int x) {
    pii tmp = T.ins(rt, x, -1e9, 1e9);
    rt = tmp.fi; id[x] = tmp.se;
}
void del(int x) {rt = T.del(rt, x, -1e9, 1e9);}
void dfs(int f, int x) {
    b[x].clear();
    for (auto y : a[x]) {
        if (y == f) continue;
        dfs(x, y); b[x].push_back(y);
    }
    sort(b[x].begin(), b[x].end(), cmp);
    ins(x);
}
void dfs2(int fa, int x) {
    for (auto y : a[x]) {
        if (y == fa) continue;
        for (auto z : b[x + 2 * n])
            if (z != y) b[y + n].push_back(z);
        ins(y + n);
        b[y + 2 * n] = b[y]; b[y + 2 * n].push_back(y + n);
        sort(b[y + 2 * n].begin(), b[y + 2 * n].end(), cmp);
        ins(y + 2 * n);
        dfs2(x, y);
    }
}
void dfs3(int fa, int x) {
    dep[x] = dep[fa] + 1; st[dep[x]] = x;
    for (auto k : q[x])
        if (k.y == x) ans[k.id] = (k.r >= 1);
        else if (!dep[k.y]) ans[k.id] = (T.query(rt, k.y) + 1 <= k.r);
        else ans[k.id] = (T.query(rt, st[dep[k.y] + 1] + n) + 1 <= k.r);
    for (auto y : a[x]) {
        if (y == fa) continue;
        del(x + 2 * n); del(y);
        ins(y + n); ins(y + 2 * n);
        dfs3(x, y);
        del(y + n); del(y + 2 * n);
        ins(x + 2 * n); ins(y);
    }
    st[dep[x]] = 0; dep[x] = 0;
}
int vis[maxn];
void hghg() {
    cin >> m;
    for (int i = 1; i <= m; i++) {
        int x, y, o1, o2, r; cin >> x >> y >> o1 >> o2 >> r;
        T.clear(); dfs(0, x);
        cout << (T.query(rt, y) + 1 <= r) << '\n';
    }
}
void hgdfs(int f, int x) {
    fa[x] = f; dep[x] = dep[f] + 1;
    for (auto y : a[x]) {
        if (y == f) continue;
        hgdfs(x, y);
    }
}
vector<int> get(int x, int y, int p) {
    vector<int> res;
    if (p == 0) {res.push_back(x); return res;}
    if (dep[x] < dep[y]) swap(x, y);
    while (dep[x] > dep[y]) res.push_back(x), x = fa[x];
    while (x != y) res.push_back(x), res.push_back(y), x = fa[x], y = fa[y];
    res.push_back(x);
    return res;
}
void work1() {
    hgdfs(0, 1);
    cin >> m;
    for (int i = 1; i <= m; i++) {
        int x, y, o1, o2, r; cin >> x >> y >> o1 >> o2 >> r;
        vector<int> p1 = get(x, y, o1), p2 = get(y, x, o2);
        for (auto k : p1) vis[k]++;
        int res = 0;
        for (auto k : p2) res += vis[k];
        for (auto k : p1) vis[k]--;
        cout << res << '\n';
    }
}
int calc(int x, int y) {
    if (x == y) return 1;
    if (x == rt) return 2;
    if (y == rt) return 2;
    return 3;
}
void work0() {
    for (int i = 1; i <= n; i++)
        if (a[i].size() == n - 1) {rt = i; break;}
    hgdfs(0, 1);
    cin >> m;
    for (int i = 1; i <= m; i++) {
        int x, y, o1, o2, r; cin >> x >> y >> o1 >> o2 >> r;
        vector<int> p1 = get(x, y, o1), p2 = get(y, x, o2);
        int res = 0;
        for (auto x : p1)
            for (auto y : p2)
                res += (calc(x, y) <= r);
        cout << res << '\n';
    }
}
int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> sid >> n;
    for (int i = 1; i < n; i++) {
        int x, y; cin >> x >> y;
        a[x].push_back(y), a[y].push_back(x);
    }
    if (sid == 1) {work0(); return 0;}
    if (sid == 2) {work1(); return 0;}
    if (sid >= 5 && sid <= 8) {hghg(); return 0;}
    dfs(0, 1);
    cerr << clock() * 1. / CLOCKS_PER_SEC << '\n';
    b[2 * n + 1] = b[1]; id[2 * n + 1] = id[1]; ins(2 * n + 1);
    dfs2(0, 1);
    for (int i = n + 1; i <= 3 * n; i++)
        if (id[i]) del(i);
    cerr << clock() * 1. / CLOCKS_PER_SEC << '\n';
    cin >> m;
    for (int i = 1; i <= m; i++) {
        int x, y, o1, o2, r; cin >> x >> y >> o1 >> o2 >> r;
        q[x].push_back((qry){y, r, i});
    }
    for (int i = 1; i <= n; i++) dep[i] = 0;
    dfs3(0, 1);
    for (int i = 1; i <= m; i++) cout << ans[i] << '\n';
    cerr << clock() * 1. / CLOCKS_PER_SEC << '\n';
    return 0;
}