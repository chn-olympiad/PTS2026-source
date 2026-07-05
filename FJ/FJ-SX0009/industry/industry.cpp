#include <bits/stdc++.h>

using namespace std;

vector< vector<int> > G;
vector<int> fa, len1, len2, len3, f, g, h;

void getLen1(int x) {
    for (auto v : G[x]) {
        if (v != fa[x]) fa[v] = x, getLen1(v), len1[x] = max(len1[x], len1[v] + 1);
    }
    len3[x] = len1[x];
}

void getLen2(int x) {
    int mx = (~fa[x] ? len2[x] + 1 : 0), fr = -1, sec = 0;
    for (auto v : G[x]) {
        if (v != fa[x]) {
            if (len1[v] + 1 > mx) sec = mx, mx = len1[v] + 1, fr = v;
            else sec = max(sec, len1[v] + 1);
        }
    }
    for (auto v : G[x]) {
        if (v != fa[x]) {
            len2[v] = (v == fr ? sec : mx), len3[v] = max(len3[v], len2[v] + 1), getLen2(v);
        }
    }
}

int cnt;

void getFG(int n, vector< vector< pair<int, int> > > &dt) {
    f.resize(n), g.resize(n), h.resize(n);
    for (int i = 0; i < n; i++) {
        if (dt[i].empty()) continue;
        vector< pair< vector<int>, pair<int, int> > > ord(dt[i].size());
        int c = 0;
        for (auto [x, y] : dt[i]) {
            int cx = (y != 1 ? x : fa[x]), cy = (y == 0 ? fa[x] : (y == 1 ? x : -1));
            vector<int> w;
            for (auto v : G[cx]) {
                if (v != cy) w.push_back(v != fa[cx] ? f[v] : g[cx]);
            }
            sort(w.rbegin(), w.rend());
            ord[c++] = {w, {x, y}};
        }
        sort(ord.begin(), ord.end());
        for (int j = 0; j < ord.size(); j++) {
            if (j == 0 || ord[j].first != ord[j - 1].first) cnt++;
            int sa = ord[j].second.first, sb = ord[j].second.second;
            if (!sb) f[sa] = cnt - 1;
            else if (sb == 1) g[sa] = cnt - 1;
            else h[sa] = cnt - 1;
        }
    }
}

struct Node {
    Node *ls, *rs;
    int siz;
};

vector<Node*> rt;

Node* newNode() {
    Node *k = new Node;
    k->ls = k->rs = nullptr;
    k->siz = 0;
    return k;
}

void modify(Node *&k, int l, int r, int w, int c) {
    Node *t = newNode();
    if (k != nullptr) *t = *k;
    k = t, k->siz += c;
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (w <= mid) modify(k->ls, l, mid, w, c);
    else modify(k->rs, mid + 1, r, w, c);
}

int query(Node *k, int l, int r, int x, int y) {
    if (k == nullptr || l > y || r < x) return 0;
    if (l >= x && r <= y) return k->siz;
    int mid = (l + r) >> 1;
    return query(k->ls, l, mid, x, y) + query(k->rs, mid + 1, r, x, y);
}

void dfsRt(int x) {
    for (auto v : G[x]) {
        if (v != fa[x]) {
            rt[v] = rt[x];
            modify(rt[v], 0, cnt - 1, g[v], 1);
            modify(rt[v], 0, cnt - 1, h[v], 1);
            modify(rt[v], 0, cnt - 1, h[x], -1);
            modify(rt[v], 0, cnt - 1, f[v], -1);
            dfsRt(v);
        }
    }
}

void preCalc(int n) {
    rt.resize(n, nullptr);
    for (int i = 0; i < n; ++i) modify(rt[0], 0, cnt - 1, f[i], 1);
    dfsRt(0);
}

vector<int> dfn, siz, dep, son, top;
int dfn_c;

void predfs1(int x) {
    dfn[x] = dfn_c++, siz[x] = 1;
    for (auto v : G[x]) {
        if (v != fa[x]) {
            dep[v] = dep[x] + 1, predfs1(v);
            siz[x] += siz[v];
            if (son[x] == -1 || siz[v] > siz[son[x]]) son[x] = v;
        }
    }
}

void predfs2(int x) {
    for (auto v : G[x]) {
        if (v != fa[x]) top[v] = (v == son[x] ? top[x] : v), predfs2(v);
    }
}

vector<int> Fa[20];

void getTree(int n) {
    dfn.resize(n), siz.resize(n), dep.resize(n), son.resize(n, -1), top.resize(n);
    predfs1(0), predfs2(top[0] = 0);
    for (int i = 0; i < 20; ++i) Fa[i].resize(n);
    Fa[0] = fa;
    for (int i = 1; i < 20; ++i) {
        for (int j = 0; j < n; ++j) Fa[i][j] = (~Fa[i - 1][j] ? Fa[i - 1][Fa[i - 1][j]] : -1);
    }
}

int getLst(int x, int y) {
    while (x != -1) {
        if (fa[top[x]] == y) return top[x];
        x = fa[top[x]];
    }
    return son[y];
}

int getKey(int x, int y) {
    if (x == y) return h[y];
    if (dfn[x] >= dfn[y] && dfn[x] <= dfn[y] + siz[y] - 1) return g[getLst(x, y)];
    return f[y];
}

int LCA(int x, int y) {
    while (top[x] != top[y]) {
        if (dep[top[x]] < dep[top[y]]) swap(x, y);
        x = fa[top[x]];
    }
    return (dep[x] < dep[y] ? x : y);
}

int dis(int x, int y) {
    return dep[x] + dep[y] - 2 * dep[LCA(x, y)];
}

int kthFa(int x, int y) {
    for (int i = 0; (1 << i) <= y; ++i) {
        if ((y >> i) & 1) x = Fa[i][x];
    }
    return x;
}

int Middle(int x, int y) {
    int l = LCA(x, y), d = dep[x] + dep[y] - 2 * dep[l];
    if (dep[x] - dep[l] >= dep[y] - dep[l]) return kthFa(x, d / 2);
    return kthFa(y, d / 2);
}

int calc00(int s, int t, int r) {
    return query(rt[s], 0, cnt - 1, getKey(s, t) + 1, cnt - 1) <= r;
}

vector<long long> ans;

vector<int> getPath(int s, int t) {
    vector<int> res;
    while (s != t) {
        int &z = (dep[s] > dep[t] ? s : t);
        res.push_back(z), z = fa[z];
    }
    res.push_back(s);
    sort(res.begin(), res.end()), res.erase(unique(res.begin(), res.end()), res.end());
    return res;
}

signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int n; scanf("%*d%d", &n);
    G.resize(n);
    for (int i = 0, x, y; i < n - 1; i++) {
        scanf("%d%d", &x, &y), --x, --y;
        G[x].push_back(y), G[y].push_back(x);
    }
    fa.resize(n), len1.resize(n), len2.resize(n), len3.resize(n), fa[0] = -1, getLen1(0), getLen2(0);
    vector< vector< pair<int, int> > > dt(n);
    for (int i = 0; i < n; ++i) {
        dt[len1[i]].push_back({i, 0});
        if (i) dt[len2[i]].push_back({i, 1});
        dt[len3[i]].push_back({i, 2});
    }
    getFG(n, dt);
    int q; scanf("%d", &q), ans.resize(q);
    preCalc(n), getTree(n);
    for (int i = 0; i < q; ++i) {
        int s, t, ox, oy, r; scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
        s--, t--, r--;
        if (ox == 0 && oy == 0) {
            ans[i] = calc00(s, t, r);
        } else if (ox == 0 && oy == 1) {
            int L = s, R = t;
            while (dis(L, R) >= 2) {
                int mid = Middle(L, R);
                if (calc00(s, mid, r)) L = mid;
                else R = mid;
            }
            ans[i] = dis(s, L);
            vector<int> p = getPath(L, R);
            for (auto x : p) ans[i] += calc00(s, x, r);
        } else if (ox == 1 && oy == 0) {
            int L = s, R = t;
            while (dis(L, R) >= 2) {
                int mid = Middle(L, R);
                if (calc00(mid, t, r)) R = mid;
                else L = mid;
            }
            ans[i] = dis(t, R);
            vector<int> p = getPath(L, R);
            for (auto x : p) ans[i] += calc00(x, t, r);
        } else if (r == 0) {
            ans[i] = dis(s, t) + 1;
        } else {
            vector<int> p = getPath(s, t);
            for (auto va : p) {
                for (auto vb : p) ans[i] += calc00(va, vb, r);
            }
        }
    }
    for (int i = 0; i < q; ++i) {
        printf("%lld\n", ans[i]);
    }
    return 0;
}