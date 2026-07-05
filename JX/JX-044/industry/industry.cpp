#include <cstdio>
#include <vector>
#include <map>
#include <algorithm>
#include <functional>
using namespace std;
struct BIT {
    int n, t[500010];
    void init(int _n) {
        n = _n;
        for (int i = 1; i <= n; i++) {
            t[i] = 0;
        }
    }
    void modify(int k, int x) {
        for (int i = k; i >= 1; i -= i & (-i)) {
            t[i] += x;
        }
    }
    int query(int k) {
        int res = 0;
        for (int i = k; i <= n; i += i & (-i)) {
            res += t[i];
        }
        return res;
    }
} bit, bitf, bitg;
struct Trie {
    map<int, int> ch[500010];
    vector<pair<int, int> > nodes[500010];
    int tot;
    int new_node() {
        ++tot;
        ch[tot].clear();
        nodes[tot].clear();
        return tot;
    }
    int init() {
        tot = 0;
        return new_node();
    }
    int insert(int last, int x) {
        if (!ch[last].count(x)) {
            ch[last][x] = new_node();
        }
        return ch[last][x];
    }
} trie;
int c, n, m, u, v, ox, oy, r;
vector<int> G[100010], son[100010];
vector<pair<int, int> > ds[100010];
int ffa[20][100010], dep[100010];
int fmaxdep[100010], gmaxdep[100010], hmaxdep[100010];
int frank[100010], grank[100010], hrank[100010], rtot;
void dfs(int u, int fa) {
    ffa[0][u] = fa;
    fmaxdep[u] = 1;
    for (int v : G[u]) {
        if (v != fa) {
            son[u].push_back(v);
            dep[v] = dep[u] + 1;
            dfs(v, u);
            fmaxdep[u] = max(fmaxdep[v] + 1, fmaxdep[u]);
        }
    }
}
void dfsg(int u, int fa) {
    int maxdep1 = gmaxdep[u], maxdep2 = 0;
    for (int v : G[u]) {
        if (v != fa) {
            if (fmaxdep[v] > maxdep1) {
                maxdep2 = maxdep1;
                maxdep1 = fmaxdep[v];
            } else if (fmaxdep[v] > maxdep2) {
                maxdep2 = fmaxdep[v];
            }
        }
    }
    for (int v : G[u]) {
        if (v != fa) {
            if (fmaxdep[v] == maxdep1) {
                gmaxdep[v] = maxdep2 + 1;
            } else {
                gmaxdep[v] = maxdep1 + 1;
            }
        }
    }
    hmaxdep[u] = max(fmaxdep[u], gmaxdep[u] + 1);
    for (int v : G[u]) {
        if (v != fa) {
            dfsg(v, u);
        }
    }
}
void initffa() {
    for (int i = 1; i < 20; i++) {
        for (int j = 1; j <= n; j++) {
            ffa[i][j] = ffa[i - 1][ffa[i - 1][j]];
        }
    }
}
int lca(int u, int v) {
    if (dep[u] > dep[v]) {
        swap(u, v);
    }
    for (int i = 19; i >= 0; i--) {
        if (dep[ffa[i][v]] >= dep[u]) {
            v = ffa[i][v];
        }
    }
    if (u == v) {
        return u;
    }
    for (int i = 19; i >= 0; i--) {
        if (ffa[i][u] != ffa[i][v]) {
            u = ffa[i][u];
            v = ffa[i][v];
        }
    }
    return ffa[0][u];
}
vector<int> get(int u, int v, int x) {
    if (u == x && v == x) {
        return {x};
    } else if (u == x) {
        return {x, v};
    } else if (v == x) {
        return {u, x};
    } else if (u == v) {
        return {u};
    } else {
        return {u, x, v};
    }
}
int check(int u, int v, int x) {
    if (u == x && v == x) {
        return 1;
    } else if (u == x) {
        return 2;
    } else if (v == x) {
        return 2;
    } else if (u == v) {
        return 1;
    } else {
        return 3;
    }
}
void dfstrie(int u) {
    if (trie.nodes[u].size()) {
        ++rtot;
        for (auto [type, i] : trie.nodes[u]) {
            if (type == 0) {
                frank[i] = rtot;
            } else if (type == 1) {
                grank[i] = rtot;
            } else {
                hrank[i] = rtot;
            }
        }
    }
    for (auto [s, v] : trie.ch[u]) {
        dfstrie(v);
    }
}
int vis[100010];
int getrank(int u, int v) {
    for (int i = 1; i <= n; i++) {
        vis[i] = -1;
    }
    int tmp = u;
    while (tmp) {
        vis[ffa[0][tmp]] = tmp;
        tmp = ffa[0][tmp];
    }
    int vrank;
    if (u == v) {
        vrank = hrank[v];
    } else if (vis[v] != -1) {
        vrank = grank[vis[v]];
    } else {
        vrank = frank[v];
    }
    int ans = 1;
    for (int i = 1; i <= n; i++) {
        if (i == u) {
            ans += (hrank[i] > vrank);
        } else if (vis[i] != -1) {
            ans += (grank[vis[i]] > vrank);
        } else {
            ans += (frank[i] > vrank);
        }
    }
    return ans;
}
int uq[100010], vq[100010], oq[100010], rq[100010], ansq[100010];
int nrank[100010];
vector<pair<int, int> > queries[100010];
vector<pair<int, int> > quef[100010], queg[100010];
void initrank() {
    bit.init(rtot);
    for (int i = 2; i <= n; i++) {
        nrank[i] = frank[i];
        bit.modify(frank[i], 1);
    }
}
void dfsrank(int u, int fa) {
    nrank[u] = hrank[u];
    bit.modify(hrank[u], 1);
    for (auto [v, id] : queries[u]) {
        if (oq[id] == 0) {
            if (bit.query(nrank[v] + 1) + 1 <= rq[id]) {
                ansq[id]++;
            }
        } else {
            int l = 1, r = rtot, res = rtot;
            while (l <= r) {
                int mid = (l + r) >> 1;
                if (bit.query(mid + 1) + 1 <= rq[id]) {
                    res = mid;
                    r = mid - 1;
                } else {
                    l = mid + 1;
                }
            }
            if (hrank[uq[id]] >= res) {
                ansq[id]++;
            }
            if (u == uq[id]) {
                l = lca(uq[id], vq[id]);
                if (uq[id] != l) {
                    queg[l].push_back({-id, res});
                    queg[uq[id]].push_back({id, res});
                }
                if (vq[id] != l) {
                    quef[l].push_back({-id, res});
                    quef[vq[id]].push_back({id, res});
                }
            } else {
                l = lca(uq[id], u);
                if (u != l) {
                    queg[l].push_back({-id, res});
                    queg[u].push_back({id, res});
                }
                if (uq[id] != l) {
                    quef[l].push_back({-id, res});
                    quef[uq[id]].push_back({id, res});
                }
                l = lca(u, vq[id]);
                if (u != l) {
                    queg[l].push_back({-id, res});
                    queg[u].push_back({id, res});
                }
                if (vq[id] != l) {
                    quef[l].push_back({-id, res});
                    quef[vq[id]].push_back({id, res});
                }
            }
        }
    }
    bit.modify(hrank[u], -1);
    for (int v : son[u]) {
        nrank[u] = grank[v];
        bit.modify(grank[v], 1);
        bit.modify(frank[v], -1);
        dfsrank(v, u);
        bit.modify(frank[v], 1);
        bit.modify(grank[v], -1);
    }
    nrank[u] = frank[u];
}
void dfsfg(int u, int fa) {
    bitf.modify(frank[u], 1);
    if (u != 1) {
        bitg.modify(grank[u], 1);
    }
    for (auto [id, x] : quef[u]) {
        if (id < 0) {
            ansq[-id] -= bitf.query(x);
        } else {
            ansq[id] += bitf.query(x);
        }
    }
    for (auto [id, x] : queg[u]) {
        if (id < 0) {
            ansq[-id] -= bitg.query(x);
        } else {
            ansq[id] += bitg.query(x);
        }
    }
    for (int v : son[u]) {
        dfsfg(v, u);
    }
    bitf.modify(frank[u], -1);
    if (u != 1) {
        bitg.modify(grank[u], -1);
    }
}
int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    scanf("%d%d", &c, &n);
    for (int i = 1; i < n; i++) {
        scanf("%d%d", &u, &v);
        G[u].push_back(v);
        G[v].push_back(u);
    }
    if (c == 1) {
        int x = 0;
        for (int i = 1; i <= n; i++) {
            if (G[i].size() == n - 1) {
                x = i;
            }
        }
        scanf("%d", &m);
        for (int i = 1; i <= m; i++) {
            scanf("%d%d%d%d%d", &u, &v, &ox, &oy, &r);
            vector<int> xs, ys;
            if (ox == 0) {
                xs = {u};
            } else {
                xs = get(u, v, x);
            }
            if (oy == 0) {
                ys = {v};
            } else {
                ys = get(u, v, x);
            }
            int ans = 0;
            for (int a : xs) {
                for (int b : ys) {
                    if (check(a, b, x) <= r) {
                        ++ans;
                    }
                }
            }
            printf("%d\n", ans);
        }
    } else if (c == 2) {
        dep[1] = 1;
        dfs(1, 0);
        initffa();
        scanf("%d", &m);
        for (int i = 1; i <= m; i++) {
            scanf("%d%d%d%d%d", &u, &v, &ox, &oy, &r);
            if (ox == 0 && oy == 0) {
                printf("%d\n", u == v);
            } else if (ox == 0) {
                printf("1\n");
            } else if (oy == 0) {
                printf("1\n");
            } else {
                printf("%d\n", dep[u] + dep[v] - 2 * dep[lca(u, v)] + 1);
            }
        }
    } else {
        dep[1] = 1;
        dfs(1, 0);
        dfsg(1, 0);
        initffa();
        for (int i = 1; i <= n; i++) {
            ds[fmaxdep[i]].push_back({0, i});
            ds[gmaxdep[i]].push_back({1, i});
            ds[hmaxdep[i]].push_back({2, i});
        }
        grank[1] = 0;
        for (int i = 1; i <= n; i++) {
            if (i == 1) {
                if (ds[i].size()) {
                    ++rtot;
                    for (auto [type, j] : ds[i]) {
                        if (type == 0) {
                            frank[j] = rtot;
                        } else if (type == 1) {
                            grank[j] = rtot;
                        } else {
                            hrank[j] = rtot;
                        }
                    }
                }
            } else {
                int root = trie.init();
                for (auto [type, j] : ds[i]) {
                    vector<int> v;
                    if (type == 0) {
                        for (auto s : son[j]) {
                            v.push_back(frank[s]);
                        }
                    } else if (type == 1) {
                        for (auto s : son[ffa[0][j]]) {
                            if (s != j) {
                                v.push_back(frank[s]);
                            } else {
                                if (ffa[0][j] != 1) {
                                    v.push_back(grank[ffa[0][j]]);
                                }
                            }
                        }
                    } else {
                        for (auto s : G[j]) {
                            if (s == ffa[0][j]) {
                                v.push_back(grank[j]);
                            } else {
                                v.push_back(frank[s]);
                            }
                        }
                    }
                    sort(v.begin(), v.end(), greater<int>());
                    int now = root;
                    for (auto s : v) {
                        now = trie.insert(now, s);
                    }
                    trie.nodes[now].push_back({type, j});
                }
                dfstrie(root);
            }
        }
        // for (int i = 1; i <= n; i++) {
        //     printf("%d : %d %d %d\n", i, frank[i], grank[i], hrank[i]);
        // }
        scanf("%d", &m);
        for (int i = 1; i <= m; i++) {
            scanf("%d%d%d%d%d", &u, &v, &ox, &oy, &r);
            rq[i] = r;
            oq[i] = oy;
            uq[i] = u;
            vq[i] = v;
            if (ox == 0) {
                queries[u].push_back({v, i});
            } else {
                int l = lca(u, v);
                while (u != l) {
                    queries[u].push_back({v, i});
                    u = ffa[0][u];
                }
                while (v != l) {
                    queries[v].push_back({v, i});
                    v = ffa[0][v];
                }
                queries[l].push_back({v, i});
            }
        }
        initrank();
        dfsrank(1, 0);
        bitf.init(rtot);
        bitg.init(rtot);
        dfsfg(1, 0);
        for (int i = 1; i <= m; i++) {
            printf("%d\n", ansq[i]);
        }
    }
    return 0;
}
