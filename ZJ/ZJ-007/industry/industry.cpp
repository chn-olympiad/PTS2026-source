#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pr pair<int, int>
#define pb push_back
#define mid (l + r) / 2

inline int read() {
    int x = 0, m = 1;
    char ch = getchar();
    while (!isdigit(ch)) {
        if (ch == '-') m = -1;
        ch = getchar();
    }
    while (isdigit(ch)) {
        x = x * 10 + ch - 48;
        ch = getchar();
    }
    return x * m;
}

inline void write(int x) {
    if (x < 0) {
        putchar('-');
        write(-x);
        return;
    }
    if (x >= 10) write(x / 10);
    putchar(x % 10 + '0');
}

namespace leaf {
    const int N = 1e5 + 5;
    vector<int> v[N];
    int f[N][20], dep[N];
    void dfs(int ro, int fa) {
        dep[ro] = dep[fa] + 1;
        f[ro][0] = fa;
        for (int i = 1; i < 20; i++) f[ro][i] = f[f[ro][i - 1]][i - 1];
        for (auto u : v[ro]) {
            if (u == fa) continue;
            dfs(u, ro);
        }
    }
    int lca(int x, int y) {
        if (dep[x] < dep[y]) swap(x, y);
        for (int i = 19; i >= 0; i--) if (dep[f[x][i]] >= dep[y]) x = f[x][i];
        if (x == y) return x;
        for (int i = 19; i >= 0; i--) if (f[x][i] != f[y][i]) x = f[x][i], y = f[y][i];
        return f[x][0];
    }
    int dis(int x, int y) {
        return dep[x] + dep[y] - 2 * dep[lca(x, y)] + 1;
    }
    void solve() {
        int n = read();
        for (int i = 1; i < n; i++) {
            int x = read(), y = read();
            v[x].pb(y);
            v[y].pb(x);
        }
        dfs(1, 0);
        int q = read();
        while (q--) {
            int s = read(), t = read(), ox = read(), oy = read(), r = read(), ans = 0;
            if (!ox) {
                if (!oy) ans = (s == t);
                else ans = 1;
            }
            else {
                if (!oy) ans = 1;
                else ans = dis(s, t);
            }
            write(ans);
            putchar('\n');
        }
    }
}

namespace ox0 {
    #define ll __int128
    const int N = 1e5 + 5, M = 120 * N;
    const int mod = 11451419198171ll, Base = 1313131;
    int add(int x, int y) {
        return ((x += y) >= mod) ? (x - mod) : x;
    }
    void Add(int &x, int y) {
        x += y;
        if (x >= mod) x -= mod;
    }
    mt19937_64 rnd(chrono :: system_clock().now().time_since_epoch().count());
    struct Tree {
        int ls, rs;
        int val, sum, lzy;
        int siz;
    } tr[M];
    vector<int> v[N];
    int f[N][20], dep[N];
    unordered_map<int, int> d[N];
    int gen(int l, int r) {
        return rnd() % (r - l + 1) + l;
    }
    int Pow[N], sp[N];
    int total;
    int create(int w) {
        int ro = ++total;
        tr[ro].ls = tr[ro].rs = 0;
        tr[ro].val = tr[ro].sum = w;
        tr[ro].siz = 1;
        return ro;
    }
    int copy(int x) {
        int ro = ++total;
        tr[ro] = tr[x];
        return ro;
    }
    void update(int ro) {
        int ls = tr[ro].ls, rs = tr[ro].rs;
        tr[ro].siz = tr[ls].siz + tr[rs].siz + 1;
        tr[ro].sum = add((ll)add((ll)tr[ls].sum * Base % mod, tr[ro].val) * Pow[tr[rs].siz] % mod, tr[rs].sum);
    }
    void modify(int &ro, int w) {
        if (!ro) return;
        ro = copy(ro);
        tr[ro].val += w;
        Add(tr[ro].sum, (ll)sp[tr[ro].siz - 1] * w % mod);
        tr[ro].lzy += w;
    }
    void pushdown(int ro) {
        if (!tr[ro].lzy) return;
        modify(tr[ro].ls, tr[ro].lzy);
        modify(tr[ro].rs, tr[ro].lzy);
        tr[ro].lzy = 0;
    }
    int merge(int x, int y) {
        if (!x || !y) return x ^ y;
        pushdown(x), pushdown(y);
        int ro;
        if (gen(1, tr[x].siz + tr[y].siz) <= tr[x].siz) {
            ro = copy(x);
            tr[ro].rs = merge(tr[ro].rs, y);
        }
        else {
            ro = copy(y);
            tr[ro].ls = merge(x, tr[ro].ls);
        }
        update(ro);
        return ro;
    }
    int calc(int ro, int siz) {
        if (!ro || !siz) return 0;
        if (siz >= tr[ro].siz) return tr[ro].sum;
        pushdown(ro);
        int w = calc(tr[ro].ls, min(siz, tr[tr[ro].ls].siz));
        if (tr[tr[ro].ls].siz < siz) {
            w = add((ll)w * Base % mod, tr[ro].val);
            int L = siz - tr[tr[ro].ls].siz - 1;
            if (L) w = add((ll)w * Pow[L] % mod, calc(tr[ro].rs, L));
        }
        return w;
    }
    int ask(int ro, int siz) {
        pushdown(ro);
        if (siz <= tr[tr[ro].ls].siz) return ask(tr[ro].ls, siz);
        siz -= tr[tr[ro].ls].siz;
        if (siz == 1) return tr[ro].val;
        return ask(tr[ro].rs, siz - 1);
    }
    int chk(int x, int y) {
        int l = 1, r = min(tr[x].siz, tr[y].siz), ans = 0;
        while (l <= r) {
            if (calc(x, mid) == calc(y, mid)) {
                ans = mid;
                l = mid + 1;
            }
            else r = mid - 1;
        }
        if (ans == min(tr[x].siz, tr[y].siz)) return (tr[x].siz < tr[y].siz) ? -1 : ((tr[x].siz == tr[y].siz) ? 0 : 1);
        return (ask(x, ans + 1) < ask(y, ans + 1)) ? -1 : 1;
    }
    int getd(int ro, int fa) {
        if (d[ro].count(fa)) return d[ro][fa];
        vector<int> num;
        for (auto u : v[ro]) {
            if (u == fa) continue;
            num.pb(getd(u, ro));
        }
        sort(num.begin(), num.end(), [&](int x, int y) { return chk(x, y) == 1; });
        for (auto &u : num) modify(u, 1);
        num.pb(create(0));
        int x = num[0];
        for (int i = 1; i < num.size(); i++) x = merge(x, num[i]);
        return d[ro][fa] = x;
    }
    int num;
    int tot;
    int dfn[N], siz[N];
    vector<int> son[N];
    unordered_map<int, int> rk;
    struct node {
        int x, p, r, id;
        node(int x = 0, int p = 0, int r = 0, int id = 0) : x(x), p(p), r(r), id(id) {}
    };
    int Tr[N << 3];
    #define ls num << 1
    #define rs num << 1 | 1
    void Update(int num) {
        Tr[num] = Tr[ls] + Tr[rs];
    }
    void update(int l, int r, int x, int k, int num) {
        if (l == r) {
            Tr[num] += k;
            return;
        }
        (x <= mid) ? update(l, mid, x, k, ls) : update(mid + 1, r, x, k, rs);
        Update(num);
    }
    int ask(int l, int r, int x, int num) {
        if (x < l) return 0;
        if (r <= x) return Tr[num];
        return (x <= mid) ? ask(l, mid, x, ls) : (Tr[ls] + ask(mid + 1, r, x, rs));
    }
    int getrk(int x) {
        return ask(1, tot, x - 1, 1) + 2;
    }
    #undef ls
    #undef rs
    vector<node> que[N];
    set<pr> dududu;
    void dfs(int ro, int fa) {
        dfn[ro] = ++num;
        siz[ro] = 1;
        dep[ro] = dep[fa] + 1;
        f[ro][0] = fa;
        for (int i = 1; i < 20; i++) f[ro][i] = f[f[ro][i - 1]][i - 1];
        for (auto u : v[ro]) {
            if (u == fa) continue;
            son[ro].pb(u);
            // cerr << " Link " << ro << ' ' << u << endl;
            dfs(u, ro);
            siz[ro] += siz[u];
            update(1, tot, rk[d[u][ro]], 1, 1);
            // dududu.insert({u, ro});
        }
        sort(son[ro].begin(), son[ro].end(), [&](int x, int y) { return dfn[x] < dfn[y]; });
    }
    int getfa(int ro, int x) {
        if (dfn[x] < dfn[ro] || dfn[x] >= dfn[ro] + siz[ro]) return f[ro][0];
        int l = 0, r = son[ro].size() - 1, ans = 0;
        while (l <= r) {
            if (dfn[x] >= dfn[son[ro][mid]]) {
                ans = mid;
                l = mid + 1;
            }
            else r = mid - 1;
        }
        return son[ro][ans];
    }
    int lca(int x, int y) {
        if (dep[x] < dep[y]) swap(x, y);
        for (int i = 19; i >= 0; i--) if (dep[f[x][i]] >= dep[y]) x = f[x][i];
        if (x == y) return x;
        for (int i = 19; i >= 0; i--) if (f[x][i] != f[y][i]) x = f[x][i], y = f[y][i];
        return f[x][0];
    }
    int dis(int x, int y) {
        return dep[x] + dep[y] - 2 * dep[lca(x, y)] + 1;
    }
    int getk(int x, int k) {
        while (k) {
            int y = __lg(k);
            x = f[x][y];
            k -= 1 << y;
        }
        return x;
    }
    int getk(int x, int y, int d) {
        int z = lca(x, y);
        if (dep[x] - dep[z] + 1 >= d) return getk(x, d - 1);
        return getk(y, dep[x] + dep[y] - 2 * dep[z] + 1 - d);
    }
    int Ans[N];
    void get(int ro, int fa) {
        // cerr << 1 << endl;
        for (auto u : que[ro]) {
            if (!u.p) {
                if (u.x == ro) Ans[u.id] = 1;
                else {
                    int w = getrk(rk[d[u.x][getfa(u.x, ro)]]);
                    Ans[u.id] = (w <= u.r);
                }
            }
            else {
                // if (u.id == 3) {
                //     cerr << " ?? " << ro << ' ' << u.x << ' ' << u.r << endl;
                //     int L = dis(ro, u.x);
                //     for (int i = 2; i <= L; i++) {
                //         int Ro = getk(ro, u.x, i);
                //         cerr << " ? " << Ro << ' ' << getfa(Ro, ro) << ' ' << getrk(rk[d[Ro][getfa(Ro, ro)]]) << endl;
                //     }
                //     for (auto u : dududu) cerr << " !! " << u.first << ' ' << u.second << ' ' << d[u.first][u.second] << endl;
                // }
                int l = 1, r = dis(ro, u.x), ans = 0;
                while (l <= r) {
                    int Ro = getk(ro, u.x, mid), w = (Ro == ro) ? 1 : (getrk(rk[d[Ro][getfa(Ro, ro)]]));
                    if (w <= u.r) {
                        ans = mid;
                        l = mid + 1;
                    }
                    else r = mid - 1;
                }
                Ans[u.id] = ans;
            }
        }
        // cerr << 2 << endl;
        for (auto u : v[ro]) {
            if (u == fa) continue;
            // dududu.erase({u, ro});
            // dududu.insert({ro, u});
            update(1, tot, rk[d[u][ro]], -1, 1);
            update(1, tot, rk[d[ro][u]], 1, 1);
            get(u, ro);
            // dududu.erase({ro, u});
            // dududu.insert({u, ro});
            update(1, tot, rk[d[u][ro]], 1, 1);
            update(1, tot, rk[d[ro][u]], -1, 1);
        }
    }
    void solve() {
        total = 0;
        int n = read();
        Pow[0] = 1;
        for (int i = 1; i <= n; i++) Pow[i] = (ll)Pow[i - 1] * Base % mod;
        sp[0] = Pow[0];
        for (int i = 1; i <= n; i++) sp[i] = add(sp[i - 1], Pow[i]);
        for (int i = 1; i < n; i++) {
            int x = read(), y = read();
            v[x].pb(y);
            v[y].pb(x);
        }
        vector<int> num;
        // cerr << 1 << endl;
        for (int i = 1; i <= n; i++) for (auto u : v[i]) num.pb(getd(i, u));
        // cerr << 1 << endl;
        sort(num.begin(), num.end(), [&](int x, int y) { return chk(x, y) == 1; });
        tot = 1;
        for (int i = 0; i < num.size(); i++) {
            if (i && chk(num[i - 1], num[i]) == 1) tot++;
            rk[num[i]] = tot;
        }
        // cerr << 1 << endl;
        // for (int i = 1; i <= n; i++) for (auto u : v[i]) cerr << " ! " << i << ' ' << u << ' ' << rk[d[i][u]] << '\n';
        int q = read();
        for (int i = 1; i <= q; i++) {
            int s = read(), t = read(), ox = read(), oy = read(), r = read();
            que[s].pb(node(t, oy, r, i));
        }
        dfs(1, 0);
        // cerr << 1 << endl;
        get(1, 0);
        for (int i = 1; i <= q; i++) write(Ans[i]), putchar('\n');
    }
}

namespace r2 {
    const int N = 1e5 + 5;
    int d[N];
    void solve() {
        int n = read();
        for (int i = 1; i < n; i++) {
            int x = read(), y = read();
            d[x]++, d[y]++;
        }
        int root = 0;
        for (int i = 1; i <= n; i++) if (d[i] == n - 1) root = i;
        int q = read();
        while (q--) {
            int s = read(), t = read(), ox = read(), oy = read(), r = read();
            vector<int> X, Y;
            if (ox) {
                if (s == t) X.pb(s);
                else {
                    X.pb(root);
                    if (s != root) X.pb(s);
                    if (t != root) X.pb(t);
                }
            }
            else X.pb(s);
            if (oy) {
                if (s == t) Y.pb(t);
                else {
                    Y.pb(root);
                    if (s != root) Y.pb(s);
                    if (t != root) Y.pb(t);
                }
            }
            else Y.pb(t);
            int ans = 0;
            for (auto x : X) for (auto y : Y) {
                int w;
                if (x == root) {
                    if (y == root) w = 1;
                    else w = 2;
                }
                else {
                    if (y == x) w = 1;
                    else if (y == root) w = 2;
                    else w = 3;
                }
                ans += (w <= r);
            }
            write(ans);
            putchar('\n');
        }
    }
}

signed main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int type = read();
    if (type == 2) {
        leaf :: solve();
        return 0;
    }
    if (type == 1) {
        r2 :: solve();
        return 0;
    }
    if (type > 4 && type < 15) {
        ox0 :: solve();
        return 0;
    }
}