#include<iostream>
#include<cstdio>
#include<vector>
#include<queue>
#include<map>
#include<set>
#include<bitset>
#include<algorithm>
#include<cstring>
#include<random>
#include<time.h>
#define fopen(x) freopen(x".in", "r", stdin); freopen(x".out", "w", stdout);
#define fi first
#define se second
#define maxn 200005

using namespace std;

typedef pair<int, int> pii;

int cid, n, m, q, h[maxn], deg[maxn], en, hf[maxn], hg[maxn], ht[maxn * 2], dep[maxn], fa[21][maxn], fe[maxn * 2];

struct Edge {
    int u, v, next;
} e[maxn * 2];

void add(int u, int v) {
    e[en] = (Edge){ u, v, h[u] }; h[u] = en++;
}

void work1() {
    int r = 0;
    for(int i = 0; i < en; i += 2) deg[e[i].u]++, deg[e[i].v]++;
    for(int i = 1; i <= n; i++) if(deg[i] == n - 1) r = i;
    while(q--) {
        int s, t, ox, oy, k;
        cin >> s >> t >> ox >> oy >> k;
        vector<int> S = (ox ? vector<int>{s, t, r} : vector<int>{s}), T = (oy ? vector<int>{s, t, r} : vector<int> {t});
        sort(S.begin(), S.end()); S.resize(unique(S.begin(), S.end()) - S.begin());
        sort(T.begin(), T.end()); T.resize(unique(T.begin(), T.end()) - T.begin());
        int cnt = 0;
        for(int x : S) {
            for(int y : T) {
                if(x == y) cnt++;
                else if(x == r && y != r) cnt += (k >= 2);
                else if(x != r && y == r) cnt += (k >= 2);
                else cnt += (k >= 3);
            }
        }
        cout << cnt << '\n';
    }
}

void dfs0(int r, int ft = 0) {
    dep[r] = dep[ft] + 1;
    fa[0][r] = ft;
    hf[r] = 0;
    for(int j = h[r]; ~j; j = e[j].next) {
        int v = e[j].v;
        if(v == ft) continue;
        dfs0(v, r);
        hf[r] = max(hf[r], hf[v]);
        ht[j] = hf[v];
    }
    hf[r]++;
}

void dfs1(int r, int ft = 0) {
    int mx1 = 0, mx2 = 0;
    for(int j = h[r]; ~j; j = e[j].next) {
        int v = e[j].v;
        if(v == ft) continue;
        if(hf[v] > mx1) mx2 = mx1, mx1 = hf[v];
        else if(hf[v] > mx2) mx2 = hf[v];
    }
    for(int j = h[r]; ~j; j = e[j].next) {
        int v = e[j].v;
        if(v == ft) {
            ht[j] = hg[r];
            continue;
        }
        if(hf[v] == mx1) hg[v] = max(hg[r], mx2) + 1;
        else hg[v] = max(hg[r], mx1) + 1;
        // if(r == 1 && v == 5) cout << hf[5] << '#' << mx1 << ' ' << mx2 << endl;
        dfs1(v, r);
    }
}

void init() {
    for(int j = 1; j <= 19; j++) {
        for(int i = 1; i <= n; i++) fa[j][i] = fa[j - 1][fa[j - 1][i]];
    }
}

inline int lca(int u, int v) {
    if(dep[u] < dep[v]) swap(u, v);
    for(int j = 19; j >= 0; j--) if(dep[fa[j][u]] >= dep[v]) u = fa[j][u];
    if(u == v) return u;
    for(int j = 19; j >= 0; j--) if(fa[j][u] != fa[j][v]) u = fa[j][u], v = fa[j][v];
    return fa[0][u];
}

inline int dis(int u, int v) {
    return dep[u] + dep[v] - dep[lca(u, v)] * 2;
}

void work2() {
    dfs0(1);
    init();
    while(q--) {
        int s, t, ox, oy, k;
        cin >> s >> t >> ox >> oy >> k;
        if(ox == 0 && oy == 0) cout << (s == t) << '\n';
        else if(ox + oy == 1) cout << "1\n";
        else cout << dis(s, t) + 1 << '\n';
    }
}

vector<int> eld[maxn * 2], es[maxn * 2], vs[maxn * 2];

int ans[maxn], rk[maxn * 2], c[maxn * 2], ei[maxn];

vector<pair<pii, int> > qu[maxn];

int b[maxn * 2], an;
pair<int, pii> a[maxn];

bool cmp(pair<int, pii> x, pair<int, pii> y) {
    return x.se < y.se;
}

inline int lowbit(int x) { return ( x & -x); }

inline void ax(int x, int v) {
    // cout << "+ " << x << ' ' << v << endl;
    for(int i = x; i <= n * 2; i += lowbit(i)) c[i] += v;
}
inline int query(int x) {
    int sum = 0;
    for(int i = x; i; i ^= lowbit(i)) sum += c[i];
    return sum;
}

inline int qrk(int x) {
    // cout << "? " << x << endl;
    return query(n * 2) - query(x) + 2;
}

void dfs2(int r, int fa = 0) {
    for(pair<pii, int> qx : qu[r]) {
        int u = qx.fi.fi, k = qx.fi.se, ai = qx.se;
        ans[ai] = (u == r || qrk(rk[ei[u]]) <= k);
    }
    for(int j = h[r]; ~j; j = e[j].next) {
        int v = e[j].v;
        if(v == fa) continue;
        ei[r] = j ^ 1;
        ax(rk[j ^ 1], 1);
        ax(rk[j], -1);
        ei[v] = 0;
        dfs2(v, r);
        ax(rk[j ^ 1], -1);
        ax(rk[j], 1);
        ei[v] = j;
        ei[r] = 0;
    }
}

void work3() {
    int R = 1;
    dfs0(R);
    dfs1(R);
    // for(int i = 0; i < en; i++) cout << e[i].u << ' ' << e[i].v << ' ' << ht[i] << '\n';
    // cout << '\n';

    // cout << hg[1] << endl;

    for(int i = 1; i <= q; i++) {
        int s, t, ox, oy, k;
        cin >> s >> t >> ox >> oy >> k;
        qu[s].push_back(make_pair(make_pair(t, k), i));
    }

    m = en;
    for(int i = 0; i < m; i++) {
        for(int j = h[e[i].v]; ~j; j = e[j].next) {
            if((i ^ j) == 1) continue;
            fe[j] = i;
            es[i].push_back(j);
        }
        eld[ht[i]].push_back(i);
    }
    int Rn = 0;
    for(int h = 1; h <= n; h++) {
        an = 0;
        int xl = 0;
        for(int i : eld[h]) {
            for(int j : es[i]) {
                vs[i].push_back(rk[j]);
            }
            sort(vs[i].begin(), vs[i].end());
            reverse(vs[i].begin(), vs[i].end());
            a[++an] = make_pair(i, make_pair(vs[i].size(), 0));
            xl = max(xl, (int)vs[i].size());
        }
        sort(a + 1, a + an + 1, cmp);
        reverse(a + 1, a + an + 1);
        for(int i = 1; i <= an; i++) b[i] = 0;
        for(int i = 1; i <= an; i++) a[i].se = make_pair(0, 0);
        for(int l = xl - 1; l >= 0; l--) {
            int bn = 0;
            while(bn < an && vs[a[bn + 1].fi].size() > l) bn++;
            for(int i = 1; i <= bn; i++) a[i].se = make_pair(vs[a[i].fi][l], b[a[i].fi]);
            sort(a + 1, a + bn + 1, cmp);
            int rn = 0;
            a[0].se = {-1, -1};
            for(int i = 1; i <= bn; i++) {
                if(a[i].se != a[i - 1].se) rn++;
                b[a[i].fi] = rn;
            }
        // if(h == 3) cout << l << "#" << bn << "  " << a[1].fi << ' ' << a[1].se.fi << ' ' << a[1].se.se << "  " << a[2].fi << ' ' << a[2].se.fi << ' ' << a[2].se.se << endl;
        }
        int nr = 114514, xr = -1;
        for(int i = 1; i <= an; i++) xr = max(xr, b[a[i].fi]), nr = min(nr, b[a[i].fi]);
        for(int i = 1; i <= an; i++) rk[a[i].fi] = b[a[i].fi] - nr + 1 + Rn;
        if(nr <= xr) Rn += (xr - nr + 1);
        // cout << h << ' ' << nr << ' ' << xr << ' ' << Rn << endl;
    }

    // for(int i = 0; i < m; i++) if(dep[e[i].v] > dep[e[i].u]) cout << e[i].v << '#' << rk[i] << ' ' << endl;
    
    for(int i = 0; i < m; i++) {
        if(dep[e[i].u] < dep[e[i].v]) ax(rk[i], 1), ei[e[i].v] = i; //, cout << "# " << i << ' ' << e[i].u << ' ' << e[i].v << endl;
    }
    // cout << ei[2] << "#" << endl;
    
    dfs2(R);

    for(int i = 1; i <= q; i++) cout << ans[i] << '\n';
}

void work() {
    memset(h, 0xff, sizeof(h));
    cin >> cid >> n;
    for(int i = 1; i < n; i++) {
        int u, v; cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    cin >> q;
    if(cid == 1) {
        work1();
        return ;
    }
    else if(cid == 2) {
        work2();
        return ;
    }
    else {
        work3();
        return;
    }
}

signed main() {
    fopen("industry")
    ios::sync_with_stdio(false); cin.tie(0);
    int _ = 1; while(_--) work();
}