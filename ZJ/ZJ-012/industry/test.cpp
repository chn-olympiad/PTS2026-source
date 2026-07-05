#include <bits/stdc++.h>
using namespace std;
bool f1;
const int N = 1e5 + 5;
int _, n, deg[N], dep[N], lg[N << 1], st[18][N << 1], Eu[N], eu, fa[N], m;
vector<int> G[N];
struct Query {
    int s, t, ox, oy, r;
}qq[N];
inline void dfs(int x, int ff) {
    fa[x] = ff, st[0][Eu[x] = ++eu] = x, dep[x] = dep[ff] + 1;
    for(int y : G[x]) if(y ^ ff) {
        if(st[0][eu] ^ x) st[0][++eu] = x;
        dfs(y, x);
    }
}
inline int Min(int x, int y) {
    return dep[x] < dep[y] ? x : y;
}
inline void rmq() {
    for(int i = 2; i <= eu; i++) lg[i] = lg[i >> 1] + 1;
    for(int j = 1; j <= lg[eu]; j++) {
        for(int i = 1; i + (1 << j) - 1 <= eu; i++) {
            st[j][i] = Min(st[j - 1][i], st[j - 1][i + (1 << j - 1)]);
        }
    }
}
inline int getlca(int x, int y) {
    x = Eu[x], y = Eu[y];
    if(x > y) swap(x, y);
    int tt = lg[y - x + 1];
    return Min(st[tt][x], st[tt][y - (1 << tt) + 1]);
}
inline int getdist(int x, int y) {
    return dep[x] + dep[y] - 2 * dep[getlca(x, y)];
}
namespace subtask1 {
inline void solve() {
    int rt = max_element(deg + 1, deg + n + 1) - deg;
    scanf("%d", &m);
    auto chain = [&](int x, int y) {
        vector<int> ret;
        while(x ^ y) {
            if(dep[x] < dep[y]) ret.emplace_back(y), y = fa[y];
            else ret.emplace_back(x), x = fa[x];
        }
        ret.emplace_back(x);
        return ret;
    };
    auto getdist = [&](int x, int y) {
        if(x == y) return 1;
        if(x == rt || y == rt) return 2;
        return 3;
    };  
    for(int i = 0, s, t, ox, oy, r; i < m; i++) {
        scanf("%d%d%d%d%d", &s, &t, &ox, &oy, &r);
        vector<int> X = {s}, Y = {t}, Z = chain(s, t);
        if(ox) X = Z; if(oy) Y = Z;
        int ans = 0;
        for(int x : X) for(int y : Y) if(getdist(x, y) <= r) ans++;
        printf("%d\n", ans);
    }
    exit(0);
}
}
namespace subtask2 {
inline bool check() {
    for(int i = 1; i <= m; i++) {
        if(qq[i].r != 1) {
            return false;
        }
    }
    return true;
}
inline void solve() {
    for(int i = 1, s, t, ox, oy, r; i <= m; i++) {
        s = qq[i].s, t = qq[i].t, ox = qq[i].ox, oy = qq[i].oy, r = qq[i].r;
        if(s == t) {
            puts("1");
        }
        else if(ox == 0 && oy == 0) {
            puts("0");
        }
        else if(ox == 1 && oy == 1) {
            printf("%d\n", getdist(s, t) + 1);
        }
        else puts("1");
    }
    exit(0);
}
}
struct Node {
    vector<int> vc;
    Node() {
        vc.clear();
    }
    Node(vector<int> v) {
        vc = v; sort(vc.begin(), vc.end());
    }
    inline int size() {
        return vc.size();
    }
    inline const int size() const {
        return vc.size();
    }
    inline int& operator [] (int i) {
        return vc[i];
    }
    inline const int& operator [] (int i) const {
        return vc[i];
    }
    inline void clear() {
        vc.clear();
    }
};
inline bool operator < (const Node &x, const Node &y) {
    int sx = x.size(), sy = y.size();
    for(int i = 0; i < sx && i < sy; i++) if(x[i] ^ y[i]) {
        return x[i] > y[i];
    }
    return sx < sy;
}
inline bool operator == (const Node &x, const Node &y) {
    int sx = x.size(), sy = y.size();
    if(sx ^ sy) return false;
    for(int i = 0; i < sx; i++) if(x[i] ^ y[i]) return false;
    return true;
}
namespace subtask3 {
bool f1;
int rk[2005][2005], qu[2005], he, tl, deg[N];
vector<int> sons[2005];
Node v[2005];
bool f2;
inline double getmem() {
    return (&f2 - &f1) / 1024.0 / 1024.0;
}
inline bool check() {
    if(n > 2000) return false;
    for(int i = 1, s, t, ox, oy, r; i <= m; i++) {
        s = qq[i].s, t = qq[i].t, ox = qq[i].ox, oy = qq[i].oy, r = qq[i].r;
        if(ox || oy) return false;
    }
    return true;
}
inline void dfs(int x, int ff) {
    sons[x] = G[x], fa[x] = ff;
    for(auto it = sons[x].begin(); it != sons[x].end(); it++) if((*it) == ff) {
        sons[x].erase(it); break ;
    }
    for(int y : sons[x]) dfs(y, x);
}
inline void solve() {
    for(int rt = 1; rt <= n; rt++) {
        he = 1, tl = 0;
        dfs(rt, 0);
        for(int j = 1; j <= n; j++) {
            v[j].clear();
            deg[j] = sons[j].size();
            if(sons[j].empty()) qu[++tl] = j;
        }
        while(he <= n) {
            for(int i = he, x; i <= tl; i++) {
                x = qu[i];
                vector<int> tmp; tmp.reserve(sons[x].size());
                for(int y : sons[x]) tmp.emplace_back(rk[rt][y]);
                v[x] = Node(tmp);
            }
            // if(rt == 13) {
            //     cerr << "new : ";for(int i = he; i <= tl; i++) cerr << qu[i] << ' ';cerr << '\n';
            //     if(qu[he] == 7) {
            //         cerr << v[7].size() << ' ' << v[17].size() << '\n';
            //         cerr << (v[7] < v[17] ? 1 : 0) << '\n', exit(0);
            //     }
            // }
            sort(qu + he, qu + tl + 1, [&](int x, int y) {
                return v[x] < v[y];
            });
            int lim = tl;
            for(int i = he, j; i <= lim; i = j + 1) {
                j = i;
                while(j < lim && v[qu[j + 1]] == v[qu[i]]) j++;
                for(int k = i, x; k <= j; k++) {
                    x = qu[k];
                    rk[rt][x] = n - j + 1;
                    // if(rt == 13) {
                    //     cerr << "rk " << x << ' ' << n - j + 1 << '\n';
                    // }
                    if(x ^ rt) {
                        deg[fa[x]]--;
                        if(!deg[fa[x]]) qu[++tl] = fa[x];    
                    }
                }
                he = lim + 1;
            }
        }
        // for(int i = 1; i <= n; i++) printf("%d ", rk[rt][i]);puts("");
    }
    for(int i = 1, s, t, ox, oy, r; i <= m; i++) {
        s = qq[i].s, t = qq[i].t, ox = qq[i].ox, oy = qq[i].oy, r = qq[i].r;
        puts(rk[s][t] <= r ? "1" : "0");
    }
    exit(0);
}
}
namespace subtask4 {
#define ull unsigned long long
ull seed = 202603081308ull, C = 202603081327ull;
inline ull shift(ull x) {
    x ^= seed;
    x ^= x << 13;
    x ^= x >> 7;
    x ^= x << 19;
    x ^= seed;
    return x;
}
int len[N], hs[N], selen[N], ans[N], fat[N];
vector<int> vc[N];
ull hsh[N];
bool ban[N];
inline bool check() {
    for(int i = 1; i <= m; i++) {
        if(qq[i].r ^ 2) return false;
        if(qq[i].ox || qq[i].oy) return false;
    }
    return true;
}
inline bool cmp(int x, int y) {
    if(ban[x] || ban[y]) return ban[x] < ban[y];
    // cerr << "cmp " << x << ' ' << y << '\n';
    int sx = G[x].size(), sy = G[y].size();
    int i = 0, j = 0;
    bool fl = false;
    while(i < sx && j < sy) {
        fl = true;
        if(fat[x] == G[x][i]) fl = false, i++;
        if(fat[y] == G[y][j]) fl = false, j++;
        if(!fl) continue ;
        // assert(i < G[x].size() && j < G[y].size());
        if(hsh[G[x][i]] != hsh[G[y][j]]) return cmp(G[x][i], G[y][j]);
        i++, j++;
    }
    while(i < sx && fat[x] == G[x][i]) i++;
    while(j < sy && fat[y] == G[y][j]) j++;
    // cerr << "test\n";
    return i == sx && j < sy;
}
int dep[N];
inline void dfs(int x, int ff) {
    // cerr << "dfs " << x << ' ' << ff << '\n';
    fat[x] = ff, hsh[x] = C, dep[x] = dep[ff] + 1;
    // printf("dep %d %d\n", x, dep[x]);
    for(int y : G[x]) if(y ^ ff) {
        dfs(y, x);
        if(len[y] + 1 > len[x]) {
            selen[x] = len[x], len[x] = len[y] + 1, hs[x] = y;
        }
        else if(len[y] + 1 > selen[x]) {
            selen[x] = len[y] + 1;
        }
        hsh[x] += shift(hsh[y]);
    }
    // if(x == 1) {
    //     cerr << cmp(2, 3) << ' ' << cmp(3, 2) << '\n';
    //  }
    // cerr << "sort " << x << '\n';
    ban[ff] = true;
    sort(G[x].begin(), G[x].end(), [&](int x, int y) {
        return !cmp(x, y);
    });
    ban[ff] = false;
    // cerr << "end sort " << x << '\n';
    // cerr << "ok " << x << '\n';
    // cerr << "sons " << x << " = ";for(int y : G[x]) if(y ^ ff) cerr << y << ' ';cerr << '\n';
}
inline void dfs2(int x, int ff, int l, ull h) {
    if(ff) {
        if(l + 1 > len[x]) {
            selen[x] = len[x], len[x] = l + 1, hs[x] = ff;
        }
        else if(l + 1 > selen[x]) {
            selen[x] = l + 1;
        }
        hsh[x] += h, fat[ff] = x, fat[x] = 0;
    }
    sort(G[x].begin(), G[x].end(), [&](int x, int y) {
        return !cmp(x, y);
    });
    // cerr << "x = " << x << " : ";for(int y : G[x]) cerr << y << ' ';cerr << '\n';
    // if(x == 2) {
    //     cerr << cmp(1, 3) << '\n', exit(0);
    // }
    for(int i : vc[x]) {
        int s = qq[i].s, t = qq[i].t, ox = qq[i].ox, oy = qq[i].oy, r = qq[i].r;
        ans[i] = (t == G[x][0] || !cmp(t, G[x][0])) ? 1 : 0;
    }
    for(int y : G[x]) if(y ^ ff) {
        hsh[x] -= shift(hsh[y]);
        dfs2(y, x, y == hs[x] ? selen[x] : len[x], hsh[x]);
        hsh[x] += shift(hsh[y]);
    }
    if(ff) {
        hsh[x] -= h, fat[ff] = 0, fat[x] = ff;
    }
}
inline void solve() {
    for(int i = 1, s, t, ox, oy, r; i <= m; i++) {
        s = qq[i].s, t = qq[i].t, ox = qq[i].ox, oy = qq[i].oy, r = qq[i].r;
        if(s == t) ans[i] = 1;
        else {
            if(fa[s] == t || fa[t] == s) vc[s].emplace_back(i);
            else ans[i] = 0;
        }
    }
    // cerr << "test\n";
    dfs(1, 0);
    // cerr << "test\n";
    dfs2(1, 0, 0, 0ull);
    for(int i = 1; i <= m; i++) printf("%d\n", ans[i]); exit(0);
}
}
bool f2;
int main() {
    // printf("%.2lfMB\n", (&f2 - &f1) / 1024.0 / 1024.0 + subtask3::getmem());
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    scanf("%d%d", &_, &n);
    for(int i = 1, u, v; i < n; i++) {
        scanf("%d%d", &u, &v);
        G[u].emplace_back(v), G[v].emplace_back(u);
        deg[u]++, deg[v]++;
    }
    dfs(1, 0), rmq();
    int mx = *max_element(deg + 1, deg + n + 1);
    if(mx == n - 1) {
        subtask1::solve();
    }
    scanf("%d", &m);
    for(int i = 1; i <= m; i++) {
        scanf("%d%d%d%d%d", &qq[i].s, &qq[i].t, &qq[i].ox, &qq[i].oy, &qq[i].r);
    }
    if(subtask2::check()) subtask2::solve();
    // if(subtask3::check()) subtask3::solve();
    if(subtask4::check()) subtask4::solve();
    subtask3::solve();
    return 0;
}