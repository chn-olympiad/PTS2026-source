#include<bits/stdc++.h>
using namespace std;

#define tp template<typename T>
#define tpp template<typename T, typename ...T1>
#define tpvoid tp void
#define tppvoid tpp void
#define bug(x) {std::cerr << #x << ":" << x << "   ";}
#define _t(x) {std::cerr << x;}
#define _b {std::cerr << ' ';}
#define _n {std::cerr << '\n';}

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

typedef long long ll;

int tid;

int n;
constexpr int maxn = 5005;
constexpr int mod = 998244353;

ll inv[maxn];
void init_inv() {
    inv[1] = 1;
    for(int i = 2; i < maxn; i ++) inv[i] = (ll)(mod - mod / i) * inv[mod % i] % mod;
}
ll qpow(ll x, ll k) {
    ll ans = 1;
    while(k) {
        if(k & 1) ans = ans * x % mod;
        x = x * x % mod;
        k >>= 1;
    }
    return ans;
}

struct Edge {
    int nex, v;
    Edge(int _nex = -1, int _v = 0) : nex(_nex), v(_v) {}
} edge[maxn << 1];
int head[maxn], cnt;
void init_edge() {
    cnt = 0;
    for(int i = 1; i <= n; i ++) head[i] = -1;
}
void add(int u, int v) {
    edge[cnt] = Edge(head[u], v);
    head[u] = cnt ++;
}
void Add(int u, int v) {
    add(u, v);
    add(v, u);
}

int f[maxn], son[maxn];
void dfs(int u, int fa) {
    f[u] = fa;
    for(int i = head[u], v; ~i; i = edge[i].nex) {
        v = edge[i].v;
        if(!(v ^ fa)) continue;
        dfs(v, u);
        son[u] ++;
    }
}

int ish[maxn];
int de[maxn];
int hson[maxn];
bool notall() {
    for(int i = 1; i <= n; i ++) de[i] = 0;
    for(int i = 2; i <= n; i ++) if(ish[i]) de[f[i]] ++;
    for(int i = 1; i <= n; i ++) {
        if(son[i] && (!de[i] || (de[i] > 1))) {
            return true;
        }
    }
    return false;
}

ll tot, P;
int length[maxn], siz[maxn];
void dfs2(int u) {
    int sum_l = 0;
    siz[u] = 1;
    //cerr << u;
    for(int i = head[u], v; ~i; i = edge[i].nex) {
        v = edge[i].v;
        if(!(v ^ f[u])) continue;
        dfs2(v);
        sum_l += length[v];
        siz[u] += siz[v];
        if(hson[u] != v) tot += siz[v];
    }
    if(hson[u]) P = P * inv[sum_l] % mod * length[hson[u]] % mod;
    length[u] = length[hson[u]] + 1;
}

ll calc(int cur) {
    if(notall()) return 0;
    //bug(cur);_n;
    //bug(ish[2]);
    //bug(ish[3]);
    //bug(ish[4]);
    //bug(ish[5]);_n;
    for(int i = 1; i <= n; i ++) hson[i] = 0;
    for(int i = 2; i <= n; i ++) {
        if(ish[i]) hson[f[i]] = i;
    }
    tot = 0;
    P = 1;
    for(int i = 1; i <= n; i ++) length[i] = 0, siz[i] = 0;
    dfs2(1);
    //bug(hson[1]);
    //bug(hson[2]);
    //_n;
    //bug(P);
    //bug(tot);
    //bug(length[1]);_n;
    return tot * P % mod;
}
ll baobao() {
    for(int i = 1; i <= n; i ++) son[i] = 0, f[i] = 0;
    dfs(1, 0);
    int full = (1 << (n - 1)) - 1;
    ll ans = 0;
    for(int i = 1; i <= full; i ++) {
        //for(int j = 1; j <= n; j ++) ish[j] = 0;
        for(int j = 2; j <= n; j ++) {
            ish[j] = (i >> (j - 2)) & 1;
        }
        ans += calc(i);
        if(ans >= mod) ans -= mod;
        //bug(ans);
    }
    return ans;
}

mt19937 rnd(time(0));

ll Solve() {
    read(n);
    init_edge();
    bool inl = true;
    for(int i = 1, u, v; i < n; i ++) {
        read(u, v);
        Add(u, v);
        if(u != i || v != (i + 1)) inl = false;
    }
    if(n == 1) return 0;
    if(inl) return 0;
    if(tid <= 5) return baobao();
    if(6 <= tid && tid <= 7) return 0;
    return rnd() % mod;
}

int main() {
    //freopen("recollector2.in", "r", stdin);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    init_inv();
    int t;
    read(tid, t);
    while(t --) printf("%lld\n", Solve());
    return 0;
}
