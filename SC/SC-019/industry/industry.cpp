// Go in my style.
// Not afraid to dark.

#include <bits/stdc++.h>
using namespace std;

#define ll long long

namespace io {
    int pos;
    inline int read(int &p = pos) {
        static int v; static char c;
        p = 0, v = 1, c = getchar();
        while (!isdigit(c)) {
            if (c == '-') v = -1;
            c = getchar();
        }
        while (isdigit(c)) {
            p = (p << 1) + (p << 3) + (c - 48);
            c = getchar();
        }
        return p = (v == 1 ? p : -p);
    }
    inline void write(ll x) {
        static int sta[65], top;
        top = 0;
        do {
            sta[++top] = x % 10;
            x /= 10;
        } while (x);
        while (top) putchar(sta[top--] + 48);
    }
}

const int N = 1e5;
int sub, n;
vector<int> to[N + 5];

namespace sol1 {
    inline void sol() {
        int root = 1;
        for (int i = 2; i <= n; ++i)
            if ((int)to[i].size() > 1) root = i;
        int CT = 0;
        for (int Q = io::read(), s, t, ox, oy, r; Q--; ) {
            io::read(s), io::read(t), io::read(ox), io::read(oy), io::read(r);
            ++CT;
            // if (CT == 2) printf("%d %d %d %d %d %d <<\n", root, s, t, ox, oy, r);
            vector<int> rs, rss, rst;
            if (s != root) rs.emplace_back(s);
            if (t != root && t != s) rs.emplace_back(t);
            if (s == root || t == root || s != t) rs.emplace_back(root);
            if (ox) rss = rs; else rss.emplace_back(s);
            if (oy) rst = rs; else rst.emplace_back(t);
            int ans = 0;
            for (int x : rss) for (int y : rst)
                if (x == root) {
                    if (r == 1) ans += (y == root);
                    else ++ans;
                } else {
                    if (r == 1) ans += (y == x);
                    else
                    if (r == 2) ans += (y == root) + (y == x);
                    else ++ans;
                }
            io::write(ans), putchar('\n');
        }
    }
}

namespace sol2 {
    int fa[N + 5], dep[N + 5], bk[N + 5], fv[N + 5];

    vector<pair<int, int>> te[N + 5];
    vector<int> cod[N * 3 + 5], odu[N + 5];

    int rk[N * 3 + 5], rt[N * 3 + 5], fb[N * 3 + 5], cnt;
    map<pair<int, int>, int> idx;
    int deg[N * 3 + 5], du[N * 3 + 5], ton[N * 3 + 5];

    void init1(int u, int father) {
        fa[u] = father;
        dep[u] = dep[father] + 1;
        ++cnt; rt[cnt] = u, fb[cnt] = 0;
        fv[u] = cnt;
        for (int v : to[u]) {
            ++cnt; rt[cnt] = u, fb[cnt] = v;
            te[v].emplace_back(u, cnt);
            if (v != father) {
                bk[v] = cnt;
                init1(v, u);
            } else
                fv[u] = cnt;
        }
    }

    inline int LCA(int u, int v) {
        if (dep[u] < dep[v]) swap(u, v);
        while (dep[u] > dep[v]) u = fa[u];
        while (u != v) u = fa[u], v = fa[v];
        return u;
    }

    inline int Query(int x, int y, int r) {
        if (x == y) return 1;
        int lca = LCA(x, y), fd, i;
        
        if (lca == y) {
            int u = x;
            while (fa[u] != y) u = fa[u];
            fd = u;
        } else
            fd = fa[y];
        i = idx[make_pair(y, fd)];
        int res = ton[rk[i] - 1] + 1;
        // printf("<%d %d %d %d %d>\n", res, rk[i], rt[i], fb[i], du[i]);
        auto Del = [&](const int o) {
            // printf("del %d %d %d rk=%d\n", rt[o], fb[o], du[o], rk[o]);
            if (rk[o] < rk[i]) --res;
        };
        auto Add = [&](const int o) {
            // printf("add %d %d %d rk=%d\n", rt[o], fb[o], du[o], rk[o]);
            if (rk[o] < rk[i]) ++res;
        };
        for (int j = idx[make_pair(x, 0)]; j; j = bk[rt[j]]) {
            // printf("[%d %d]\n", rt[j], fa[rt[j]]);
            Del(fv[rt[j]]);
            Add(j);
        }
        // printf("%d %d %d %d\n", x, y, r, res);
        return res <= r;
    }

    void Output(int u, int father) {
        int i = idx[make_pair(u, father)];
        printf("%d : %d\n", u, rk[i]);
        for (int v : to[u])
            if (v != father)
                Output(v, u);
    }

    inline void sol() {
        init1(1, 0);
        int rcnt = 0;
        // printf("%d\n", cnt);
        // return ;
        for (int i = 1; i <= cnt; ++i) {
            int u = rt[i];
            // puts("in");
            idx[make_pair(rt[i], fb[i])] = i;
            // puts("out");
            for (auto e: te[u]) {
                // puts("here edge");
                int v, j; tie(v, j) = e;
                // printf("%d %d\n", v, j);
                if (v != fb[i])
                    cod[j].emplace_back(i), ++deg[i], ++rcnt;
                // printf("%d\n", rcnt);
            }
            // puts("out2");
        }
        // return ;
        int mn = 0x3f3f3f3f;
        {
            queue<int> Q;
            for (int i = 1; i <= cnt; ++i)
                if (!deg[i]) Q.emplace(i), du[i] = 1;
            while (!Q.empty()) {
                int u = Q.front(); Q.pop();
                for (int v : cod[u]) {
                    --deg[v];
                    du[v] = max(du[v], du[u] + 1);
                    if (deg[v] == 0) Q.emplace(v);
                }
            }
            for (int i = 1; i <= cnt; ++i) {
                odu[du[i]].emplace_back(i);
                if (fb[i] == 0)
                    mn = min(mn, du[i]);
            }
        }
        // printf("%d <<\n", mn);
        {
            for (int d = 1, ot = cnt + 1; d <= n; ++d) {
                vector<vector<int>> st;
                vector<int> id; int cnt = 0;
                for (int i : odu[d]) {
                    int u = rt[i];
                    id.emplace_back(cnt++);
                    st.emplace_back(vector<int>());
                    for (auto e : te[u]) {
                        int v, j; tie(v, j) = e;
                        if (v != fb[i])
                            st.back().emplace_back(rk[j]);
                    }
                    sort(st.back().begin(), st.back().end(), [](const int x, const int y) {
                        return x < y;
                    });
                }
                sort(id.begin(), id.end(), [&](const int x, const int y) {
                    int mn = (int)min(st[x].size(), st[y].size());
                    for (int i = 0; i < mn; ++i)
                        if (st[x][i] != st[y][i])
                            return st[x][i] > st[y][i];
                    return st[x].size() < st[y].size();
                });
                int las = -1;
                for (int x : id) {
                    if (las == -1 || st[las] != st[x]) ot--;
                    rk[odu[d][x]] = ot;
                    // printf("[%d %d] %d\n", rt[odu[d][x]], fb[odu[d][x]], ot);
                    // for (int y : st[x]) printf("%d ", y); puts("");
                    las = x;
                }
            }
        }
        // puts("Here");
        // for (int i = 1; i <= cnt; ++i)
        //     printf("<%d %d %d> %d\n", rt[i], fb[i], du[i], rk[i]);
        for (int i = 1; i <= cnt; ++i)
            if (fb[i] == fa[rt[i]]) ton[rk[i]]++;
        for (int i = 1; i <= cnt; ++i) ton[i] += ton[i - 1];

        // Output(22, 0);

        for (int i = 1, s, t, ox, oy, r, Q = io::read(); i <= Q; ++i) {
            io::read(s), io::read(t), io::read(ox), io::read(oy), io::read(r);
            // if (i == 1) printf("%d %d %d %d %d <<\n", s, t, ox, oy, r);
            vector<int> rs, rss, rst;
            int lca = 0;
            {
                int u = s, v = t;
                if (dep[u] < dep[v]) swap(u, v);
                while (dep[u] > dep[v]) {
                    rs.emplace_back(u);
                    u = fa[u];
                }
                while (u != v) {
                    rs.emplace_back(u), rs.emplace_back(v);
                    u = fa[u], v = fa[v];
                }
                rs.emplace_back(lca = u);
            }
            if (r == 1) {
                if (ox && oy) io::write((ll)rs.size());
                else
                if (!ox && !oy) io::write(0);
                else
                    io::write(1);
                putchar('\n');
            }
            else {
                if (ox) rss = rs; else rss.emplace_back(s);
                if (oy) rst = rs; else rst.emplace_back(t);
                ll ans = 0;
                for (int x : rss)
                    for (int y : rst)
                        ans += Query(x, y, r);
                // printf("(%d %d)\n", (int)rss.size(), (int)rst.size());
                io::write(ans), putchar('\n');
            }
        }

    }
}

signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);

    io::read(sub), io::read(n);
    for (int i = 1, u, v; i < n; ++i) {
        io::read(u), io::read(v);
        to[u].emplace_back(v);
        to[v].emplace_back(u);
    }
    if (sub == 1) sol1::sol();
    else
    if ((sub >= 2 && sub <= 11) || (sub >= 18 && sub <= 19))
        sol2::sol();
    return 0;
}
/*

0
23
13 12
18 8
17 15
4 7
17 9
1 11
23 14
23 16
7 21
11 22
19 7
13 20
15 6
5 14
1 23
7 5
10 19
17 8
13 22
20 6
9 3
4 2
1
22 5 0 0 9

*/