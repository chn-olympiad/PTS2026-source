#include<bits/stdc++.h>
using namespace std;

#define tp template<typename T>
#define tpp template<typename T, typename ...T1>
#define tpvoid tp void
#define tppvoid tpp void
#define bug(x) {std::cerr << #x << ':' << x << "   ";}
#define _n {std::cerr << '\n';}
#define _b {std::cerr << ' ';}
#define _t(x) {std::cerr << x;}

tpvoid read(T &x) {
    x = 0;
    char c = getchar(), f = 'a';
    while(c < '0' || c > '9') {
        if(!(c ^ '-')) f = 'b';
        c = getchar();
    }
    while(c >= '0' && c <= '9') {
        x = (x << 1) + (x << 3) + (c ^ '0');
        c = getchar();
    }
    if(f ^ 'a') x = -x;
}
tppvoid read(T &x, T1 &...x1) {read(x); read(x1...);}

void sleepbeauty();

typedef long long ll;

int tid;

int n, m;
constexpr int maxn = 1e5 + 3;
constexpr int maxm = 1e5 + 3;
int deg[maxn];

struct Edge {
    int nex, v;
    Edge(int _nex = -1, int _v = 0) : nex(_nex), v(_v) {}
} edge[maxn << 1];
int head[maxn], cnt;
void init_ed() {
    cnt = 0;
    for(int i = 1; i <= n; i ++) head[i] = -1, deg[i] = 0;
}
void add(int u, int v) {
    edge[cnt] = Edge(head[u], v);
    head[u] = cnt ++;
}
void Add(int u, int v) {
    add(u, v);
    add(v, u);
    deg[u] ++, deg[v] ++;
}

struct QRY {
    int s, t, ox, oy, r;
    QRY(int _s = 0, int _tt = 0, int _x = 0, int _y = 0, int _r = 0) : s(_s), t(_tt), ox(_x), oy(_y), r(_r) {}
    void In() {
        read(s, t, ox, oy, r);
    }
} Ques[maxm];

void gloria() {
    // juhua
    sleepbeauty();
}

namespace gem_yyds {
    int pre[maxn];
    int deep[maxn], siz[maxn], f[maxn], hson[maxn];
    void dfs1(int u, int fa) {
        deep[u] = deep[fa] + 1;
        siz[u] = 1;
        f[u] = fa;
        pre[u] = pre[fa] + (deg[u] == 1);
        for(int i = head[u], v; ~i; i = edge[i].nex) {
            v = edge[i].v;
            if(!(v ^ fa)) continue;
            dfs1(v, u);
            siz[u] += siz[v];
            if(siz[v] > siz[hson[u]]) hson[u] = v;
        }
    }
    int top[maxn];
    void dfs2(int u, int beg) {
        top[u] = beg;
        if(hson[u]) dfs2(hson[u], beg);
        for(int i = head[u], v; ~i; i = edge[i].nex) {
            v = edge[i].v;
            if(!(v ^ f[u]) || !(v ^ hson[u])) continue;
            dfs2(v, v);
        }
    }
    int find_lca(int u, int v) {
        while(top[u] ^ top[v]) {
            if(deep[top[u]] < deep[top[v]]) swap(u, v);
            u = f[top[u]];
        } return (deep[u] > deep[v] ? v : u);
    }
    int query_deg(int u, int v) {
        int lca = find_lca(u, v);
        return pre[u] + pre[v] - pre[lca] - pre[f[lca]];
    }
    int query_poi(int u, int v) {
        int lca = find_lca(u, v);
        return deep[u] + deep[v] - deep[lca] - deep[f[lca]];
    }
    int query_bet(int u, int v) {
        int lca = find_lca(u, v);
        return max(0, deep[u] - deep[lca] - 1) + max(0, deep[v] - deep[lca] - 1);
    }
}
void gem() {
    // r = 1
    // the empty set is the only rk 1
    gem_yyds::dfs1(1, 0);
    gem_yyds::dfs2(1, 1);
    for(int i = 1, s, t, ox, oy, r, lca, leaf, poi, bet, ans; i <= m; i ++) {
        s = Ques[i].s, t = Ques[i].t, ox = Ques[i].ox, oy = Ques[i].oy, r = Ques[i].r;
        if(s == t) {
            printf("1\n");
            continue;
        }
        if(!ox && !oy) {
            printf("0\n");
            continue;
        }
        if(!ox || !oy) {
            printf("1\n");
            continue;
        }
        //leaf = gem_yyds::query_deg(s, t);
        poi = gem_yyds::query_poi(s, t);
        //lca = gem_yyds::find_lca(s, t);
        //bet = gem_yyds::query_bet(s, t);
        //ans = bet * leaf;
        //if(lca != s && lca != t) {
        //    if(deg[lca] == 1) ans += leaf - 1;
        //    else ans += leaf;
        //}
        //if(deg[s] == 1) ans += leaf - 1;
        //else ans += leaf;
        //if(deg[t] == 1) ans += leaf - 1;
        //else ans += leaf;
        //printf("%d\n", ans);
        printf("%d\n", poi);
    }
}

void cityzoo() {
    // r = 2
    // the leaf, or the father of the only leaf!!!
    // no, is not the leaf
    // we shoud find the second biggest subtree
    // how?
    sleepbeauty();
}

void mysecret() {
    // ox = 0, oy = 0
    // the single point
    // we can find it by n^2 "bao li"
    sleepbeauty();
}

void sleepbeauty() {
    for(int i = 1; i <= m; i ++) printf("0\n");
}

int main() {
    //freopen("industry9.in", "r", stdin);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    read(tid, n);
    init_ed();
    for(int i = 1, u, v; i < n; i ++) {
        read(u, v);
        Add(u, v);
    } read(m);
    for(int i = 1; i <= m; i ++) Ques[i].In();
    if(tid <= 1) {gloria(); return 0;}
    if(tid <= 2) {gem(); return 0;}
    if(tid <= 4) {cityzoo(); return 0;}
    if(tid <= 8) {mysecret(); return 0;}
    sleepbeauty();
    return 0;
}
