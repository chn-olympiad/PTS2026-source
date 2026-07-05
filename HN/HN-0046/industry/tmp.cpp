#include<bits/stdc++.h>
#define pii pair<int, int>
#define fi first
#define se second
#define mkp make_pair
using namespace std;
const int maxn = 100005;
const double eps = 1e-10;
int sid, n, m, rt;
int fa[maxn], dep[maxn];
vector<int> a[maxn], b[maxn];
int id[maxn];
int rk[105][105];
mt19937 rnd(time(0));
struct HeigeTree {
    int son[maxn][2], sz[maxn], cnt, s[maxn], rid[maxn];
    double vl[maxn], vr[maxn];
    vector<int> tmp;
    void clear() {for (int i = 0; i <= cnt; i++) rid[i] = son[i][0] = son[i][1] = sz[i] = s[i] = vl[i] = vr[i] = 0; cnt = rt = 0;}
    void pushup(int k) {sz[k] = sz[son[k][0]] + sz[son[k][1]] + s[k];}
    int cmp(int x, int y) {
        for (int i = 0; i < min(b[x].size(), b[y].size()); i++) {
            double s = vl[id[b[x][i]]] + vr[id[b[x][i]]] - vl[id[b[y][i]]] - vr[id[b[y][i]]];
            // if (x == 17 && y == 17) {
            //     cout << b[x][i] << ' ' << b[y][i] << ' ' << s << endl;
            //     cout << vl[id[b[x][i]]] + vr[id[b[x][i]]] << ' ' << vl[id[b[y][i]]] + vr[id[b[y][i]]] << endl;
            // }
            if (s > eps) return -1;
            if (s < -eps) return 1;
        }
        if (b[x].size() > b[y].size()) return 1;
        if (b[y].size() > b[x].size()) return -1;
        return 0;
    }
    void dfs(int k) {
        if (!k) return;
        // cerr << k << ' ' << son[k][0] << ' ' << son[k][1] << endl;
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
        if (!k) {sz[++cnt] = 1; s[cnt] = 1; vl[cnt] = l, vr[cnt] = r; rid[cnt] = x; return mkp(cnt, cnt);}
        int p = cmp(rid[k], x), dd = 0;
        // cout << rid[k] << ' ' << x << ' ' << p << endl;
        if (p == 0) s[k]++, dd = k;
        else if (p == -1) {
            pii tmp = ins(son[k][0], x, l, (l + r) / 2);
            son[k][0] = tmp.fi; dd = tmp.se;
        }
        else {
            pii tmp = ins(son[k][1], x, (l + r) / 2, r);
            son[k][1] = tmp.fi; dd = tmp.se;
        }
        pushup(k);
        if (rnd() % sz[k] == 0) k = rebuild(k, l, r);
        return mkp(k, dd);
    }
    int query(int k, int x) {
        if (!k) return 0;
        int p = cmp(rid[k], x);
        // cout << rid[k] << ' ' << x << ' ' << p << endl;
        if (p == 0) return sz[son[k][0]];
        if (p == -1) return query(son[k][0], x);
        if (p == 1) return sz[son[k][0]] + s[k] + query(son[k][1], x);
        assert(0);
        return 114514;
    }
} T;
bool cmp(int x, int y) {
    assert(id[x] && id[y]);
    return T.vl[id[x]] + T.vr[id[x]] < T.vl[id[y]] + T.vr[id[y]];
}
void dfs(int f, int x) {
    b[x].clear(); fa[x] = f; dep[x] = dep[f] + 1;
    for (auto y : a[x]) {
        if (y == f) continue;
        dfs(x, y); b[x].push_back(y);
    }
    sort(b[x].begin(), b[x].end(), cmp);
    pii tmp = T.ins(rt, x, -1e9, 1e9);
    rt = tmp.fi; id[x] = tmp.se;
    // cout << x << ' ' << rt << ' ' << id[x] << ' ' << T.vl[id[x]] + T.vr[id[x]] << endl;
}
vector<int> get(int x, int y, int p) {
    if (p == 0) return vector<int>{x};
    vector<int> res;
    if (dep[x] < dep[y]) swap(x, y);
    while (dep[x] > dep[y]) res.push_back(x), x = fa[x];
    while (x != y) res.push_back(x), res.push_back(y), x = fa[x], y = fa[y];
    res.push_back(x);
    return res;
}
int main() {
    freopen("industry12.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    cin >> sid >> n;
    for (int i = 1; i < n; i++) {
        int x, y; cin >> x >> y;
        a[x].push_back(y), a[y].push_back(x);
    }
    cin >> m;
    for (int i = 1; i <= m; i++) {
        int x, y, o1, o2, r; cin >> x >> y >> o1 >> o2 >> r;
        T.clear(); dfs(0, x);
        cout << (T.query(rt, y) + 1 <= r) << '\n';
    }
    return 0;
}