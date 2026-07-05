#include<iostream>
#include<vector>
#include<algorithm>
#include<cassert>
using namespace std;
typedef unsigned long long ull;
const int N = 1e5 + 10;
const int B = 1e9 + 9;
const int LOGN = 17;
const int LOGV = 51;
const ull V = 1ull << 50;

struct Edge {
    int v, next;
} pool[2 * N];
int ne = 1, head[N];
inline void addEdge(int u, int v) {
    pool[++ne] = {v, head[u]};
    head[u] = ne;
}

int c, n, m;

namespace baoli {
    namespace SegT1 {
        int rt[N];
        struct Node {
            int lc, rc, sz;
        } tr[2 * N * LOGV]; int nn;
        int insert(int p, ull l, ull r, ull q, int v) {
            int cur = ++nn; tr[cur] = tr[p];
            tr[cur].sz += v;
            if(l == r) return cur;
            ull mid = (l + r) >> 1;
            if(q <= mid) tr[cur].lc = insert(tr[cur].lc, l, mid, q, v);
            else tr[cur].rc = insert(tr[cur].rc, mid + 1, r, q, v);
            return cur;
        }
        int query(int p1, int p2, ull l, ull r, ull q) {
            if(p2 == 0 || l == r) return 0;
            ull mid = (l + r) >> 1;
            if(q <= mid) return query(tr[p1].lc, tr[p2].lc, l, mid, q) + tr[tr[p2].rc].sz - tr[tr[p1].rc].sz;
            else return query(tr[p1].rc, tr[p2].rc, mid + 1, r, q);
        }
    }
    namespace SegT2 {
        int rt[N];
        struct Node {
            int lc, rc, sz;
        } tr[N * LOGV]; int nn;
        int insert(int p, ull l, ull r, ull q, int v) {
            int cur = ++nn; tr[cur] = tr[p];
            tr[cur].sz += v;
            if(l == r) return cur;
            ull mid = (l + r) >> 1;
            if(q <= mid) tr[cur].lc = insert(tr[cur].lc, l, mid, q, v);
            else tr[cur].rc = insert(tr[cur].rc, mid + 1, r, q, v);
            return cur;
        }
        int query(int p1, int p2, ull l, ull r, ull q) {
            if(p2 == 0 || l == r) return 0;
            ull mid = (l + r) >> 1;
            if(q <= mid) return query(tr[p1].lc, tr[p2].lc, l, mid, q) + tr[tr[p2].rc].sz - tr[tr[p1].rc].sz;
            else return query(tr[p1].rc, tr[p2].rc, mid + 1, r, q);
        }
    }
    struct Op {
        int x, v;
        inline bool operator<(const Op &b) const {
            return v < b.v;
        }
    };
    struct my_string {
        int id;
        vector<ull> a, hsh;
        inline bool operator<(const my_string &b) const {
            int l = 0, r = min(a.size(), b.a.size());
            while(l < r) {
                int mid = (l + r + 1) >> 1;
                if(hsh[mid - 1] == b.hsh[mid - 1]) l = mid;
                else r = mid - 1;
            }
            if(l == min(a.size(), b.a.size())) return a.size() < b.a.size();
            return a[l] < b.a[l];
        }
        inline bool operator!=(const my_string &b) const {
            if(a.size() != b.a.size()) return true;
            if(a.size() == 0) return false;
            return hsh[a.size() - 1] != b.hsh[a.size() - 1];
        }
    };
    int dep[2 * N], rk[2 * N];
    int ffe[N], anc[N][LOGN], d[N], sz[N], dfn[N], id[N], dt;
    void dfs1(int u, int fe) {
        ffe[u] = fe ^ 1;
        dfn[u] = ++dt; id[dt] = u;
        anc[u][0] = pool[fe].v;
        for(int i = 1; i < LOGN; i++) anc[u][i] = anc[anc[u][i - 1]][i - 1];
        d[u] = d[pool[fe].v] + 1;
        sz[u] = 1;
        for(int e = head[u]; e; e = pool[e].next) {
            if(e == fe) continue;
            int v = pool[e].v;
            dfs1(v, e ^ 1);
            sz[u] += sz[v];
            dep[fe ^ 1] = max(dep[fe ^ 1], dep[e] + 1);
        }
    }
    void dfs2(int u, int fe) {
        int mxd = 0, m2d = 0;
        if(fe) mxd = dep[fe] + 1;
        for(int e = head[u]; e; e = pool[e].next) {
            if(e == fe) continue;
            if(dep[e] + 1 > mxd) m2d = mxd, mxd = dep[e] + 1;
            else if(dep[e] + 1 > m2d) m2d = dep[e] + 1;
        }
        for(int e = head[u]; e; e = pool[e].next) {
            if(e == fe) continue;
            int v = pool[e].v;
            if(dep[e] + 1 == mxd) dep[e ^ 1] = m2d;
            else dep[e ^ 1] = mxd;
            dfs2(v, e ^ 1);
        }
    }
    int lca(int x, int y) {
        if(d[x] < d[y]) swap(x, y);
        for(int i = LOGN - 1; i >= 0; i--) {
            if(d[anc[x][i]] >= d[y]) x = anc[x][i];
        }
        if(x == y) return x;
        for(int i = LOGN - 1; i >= 0; i--) {
            if(anc[x][i] != anc[y][i]) x = anc[x][i], y = anc[y][i];
        }
        return anc[x][0];
    }
    int get_son(int x, int y) {
        for(int i = LOGN - 1; i >= 0; i--) {
            if(d[anc[x][i]] > d[y]) x = anc[x][i];
        }
        return x;
    }
    void dfs3(int u, int fa) {
        for(int e = head[u]; e; e = pool[e].next) {
            int v = pool[e].v;
            if(v == fa) continue;
            SegT1::rt[v] = SegT1::insert(SegT1::rt[u], 1, V, (ull)dep[e] << 32 | (n - rk[e]), -1);
            SegT1::rt[v] = SegT1::insert(SegT1::rt[v], 1, V, (ull)dep[e ^ 1] << 32 | (n - rk[e ^ 1]), 1);
            dfs3(v, u);
        }
    }
    int dis(int x, int y) {
        return d[x] + d[y] - 2 * d[lca(x, y)] + 1;
    }
    // void get_tar(int u, int fa, int tar, int &res) {
    //     for(int e = head[u]; e; e = pool[e].next) {
    //         int v = pool[e].v;
    //         if(v == fa) continue;
    //         if(v == tar) return res = e, void();
    //         get_tar(v, u, tar, res);
    //         if(~res) return;
    //     }
    // }
    // int calc(int u, int fa, ull val) {
    //     int res = 0;
    //     for(int e = head[u]; e; e = pool[e].next) {
    //         int v = pool[e].v;
    //         if(v == fa) continue;
    //         if(((ull)dep[e] << 32 | (n - rk[e])) > val) ++res;
    //         res += calc(v, u, val);
    //     }
    //     return res;
    // }
    
    int query(int x, int y) {
        if(x == y) return 0;
        if(dfn[x] <= dfn[y] && dfn[y] <= dfn[x] + sz[x] - 1) {
            int e = ffe[y];
            ull val = (ull)dep[e] << 32 | (n - rk[e]);
            return 1 + SegT1::query(SegT1::rt[0], SegT1::rt[x], 1, V, val) + SegT2::query(SegT2::rt[0], SegT2::rt[n], 1, V, val) - SegT2::query(SegT2::rt[dfn[y] - 1], SegT2::rt[dfn[y] + sz[y] - 1], 1, V, val);
        } else if(dfn[y] <= dfn[x] && dfn[x] <= dfn[y] + sz[y] - 1) {
            int pt = get_son(x, y), e = ffe[pt] ^ 1;
            ull val = (ull)dep[e] << 32 | (n - rk[e]);
            return 1 + SegT1::query(SegT1::rt[pt], SegT1::rt[x], 1, V, val) + SegT2::query(SegT2::rt[dfn[pt] - 1], SegT2::rt[dfn[pt] + sz[pt] - 1], 1, V, val);
        } else {
            int e = ffe[y];
            ull val = (ull)dep[e] << 32 | (n - rk[e]);
            return 1 + SegT1::query(SegT1::rt[0], SegT1::rt[x], 1, V, val) + SegT2::query(SegT2::rt[0], SegT2::rt[n], 1, V, val) - SegT2::query(SegT2::rt[dfn[y] - 1], SegT2::rt[dfn[y] + sz[y] - 1], 1, V, val);
        }
        // if(x == y) return 0;
        // int t = -1; get_tar(x, 0, y, t);
        // return calc(x, 0, (ull)dep[t] << 32 | (n - rk[t])) + 1;
    }
    vector<Op> op;
    void work() {
        dfs1(1, 0); dep[0] = 0;
        dfs2(1, 0);
        for(int i = 2; i <= ne; i++)
            op.push_back({i, dep[i]});
        sort(op.begin(), op.end());
        for(int i = 0, j = 0; i <= n - 1; i++) {
            vector<my_string> p;
            while(j < op.size() && op[j].v == i) {
                my_string cur;
                for(int e = head[pool[op[j].x].v]; e; e = pool[e].next) {
                    if(e == (op[j].x ^ 1)) continue;
                    cur.a.push_back((ull)dep[e] << 32 | (n - rk[e]));
                }
                sort(cur.a.begin(), cur.a.end(), [](ull a, ull b){ return a > b; });
                ull h = 0;
                for(int i = 0; i < cur.a.size(); i++) {
                    h = h * B + (cur.a[i] % B);
                    cur.hsh.push_back(h);
                }
                cur.id = op[j].x;
                p.push_back(cur);
                j++;
            }
            sort(p.begin(), p.end(), [](const my_string &a, const my_string &b){ return b < a; });
            for(int i = 0, j = 0; i < p.size(); i++) {
                if(i == 0 || p[i] != p[i - 1]) ++j;
                rk[p[i].id] = j;
            }
        }
        dfs3(1, 0);
        for(int i = 1; i <= n; i++) {
            SegT2::rt[i] = SegT2::rt[i - 1];
            for(int e = head[id[i]]; e; e = pool[e].next) {
                int v = pool[e].v;
                if(dfn[v] < dfn[id[i]]) continue;
                // cout << ((ull)dep[e] << 32 | (n - rk[e])) << endl;
                SegT2::rt[i] = SegT2::insert(SegT2::rt[i], 1, V, (ull)dep[e] << 32 | (n - rk[e]), 1);
            }
        }
        cin >> m;
        for(int i = 1; i <= m; i++) {
            int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
            if(r == 1) {
                if(ox == 1 && oy == 1) cout << dis(s, t) << '\n';
                else if(s == t || ox || oy) cout << 1 << '\n';
                else cout << 0 << '\n';
                continue;
            }
            cout << (query(s, t) + 1 <= r) << '\n';
        }
    }
}

int main() {

    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> c >> n;
    for(int i = 1; i <= n - 1; i++) {
        int u, v; cin >> u >> v;
        addEdge(u, v), addEdge(v, u);
    }
    baoli::work();

    return 0;
}