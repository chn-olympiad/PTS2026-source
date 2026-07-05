#include <cstdio>
#include <vector>
const int N = 505;
typedef long long ll;
const ll Q = 998244353;
std::vector < int > e[N], son[N];
ll qpow(ll p, ll q) {
    ll ans = 1;
    while(q) {
        if(q & 1) ans = ans * p % Q;
        p = p * p % Q;
        q >>= 1;
    }
    return ans;
}
ll sum[N];
int n;
int bro[N], broo[N];
int fa[N];
void dfs(int u, int p) {
    int last = 0;
    for(int v : e[u]) {
        if(v == p) continue;
        if(last) {
            bro[v] = last;
            broo[last] = v;
        }
        son[u].push_back(v);
        fa[v] = u;
        last = v;
        dfs(v, u);
    }
}
ll inv[N << 2];
ll f[N][N], h[N][N], g1[N][N], g2[N][N], a[N][N];
int vf[N][N], vh[N][N], vg1[N][N], vg2[N][N], va[N][N];
ll F(int, int);
ll H(int, int);
ll G1(int, int);
ll G2(int, int);
ll A(int, int);
ll F(int i, int j) {
    if(vf[i][j]) return f[i][j];
    bool fla = 0;
    for(int u : son[i]) {
        fla = 1;
        for(int x = 0; x <= n; x++) {
            f[i][j] = (f[i][j] + H(u, x) * F(u, j - 1) % Q * inv[x + j - 1] % Q * (j - 1) % Q) % Q;
        }
    }
    if(!fla) f[i][j] = (j == 1);
    vf[i][j] = 1;
    return f[i][j];
}
ll H(int i, int j) {
    if(vh[i][j]) return h[i][j];
    for(int x = 0; x <= j; x++) {
        h[i][j] = (h[i][j] + G1(bro[i], x) * G2(broo[i], j - x) % Q) % Q;
    }
    vh[i][j] = 1;
    return h[i][j];
}
ll G1(int i, int j) {
    if(!i) return (j == 0);
    if(vg1[i][j]) return g1[i][j];
    for(int x = 0; x <= j; x++) {
        g1[i][j] = (g1[i][j] + G1(bro[i], j - x) * F(i, x) % Q) % Q;
    }
    vg1[i][j] = 1;
    return g1[i][j];
}
ll G2(int i, int j) {
    if(!i) return (j == 0);
    if(vg2[i][j]) return g2[i][j];
    for(int x = 0; x <= j; x++) {
        g2[i][j] = (g2[i][j] + G2(broo[i], j - x) * F(i, x) % Q) % Q;
    }
    vg2[i][j] = 1;
    return g2[i][j];
}
ll t1[N], t2[N];
ll A(int i, int j) {
    if(i == 1) return (j == 0);
    if(j < 0) return 0;
    if(va[i][j]) return a[i][j];
    a[i][j] = (a[i][j] + t1[i] * A(fa[i], j) % Q + t2[i] * A(fa[i], j - 1) % Q) % Q;
    va[i][j] = 1;
    return a[i][j];
}
int main() {
    // xyy
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int T, tid;
    scanf("%d%d", &tid, &T);
    while(T--) {
        // fprintf(stderr, "asdf\n");
        scanf("%d", &n);
        bool check = 1;
        for(int i = 0; i <= (n << 1); i++) inv[i] = qpow(i, Q - 2);
        for(int i = 1; i <= n; i++) {
            e[i].clear();
            e[i].shrink_to_fit();
            son[i].clear();
            son[i].shrink_to_fit();
            bro[i] = broo[i] = 0;
        }
        for(int i = 0; i <= n; i++) {
            for(int j = 0; j <= n; j++) {
                f[i][j] = h[i][j] = g1[i][j] = g2[i][j] = a[i][j] = 0;
                vf[i][j] = vh[i][j] = vg1[i][j] = vg2[i][j] = va[i][j] = 0;
            }
        }
        for(int i = 1; i < n; i++) {
            int u, v;
            scanf("%d%d", &u, &v);
            e[u].push_back(v);
            e[v].push_back(u);
            if(u != i || v != i + 1) check = 0;
        }
        if(check) {
            puts("0");
            continue;
        }
        dfs(1, 0);
        for(int i = 1; i <= n; i++) {
            t1[i] = t2[i] = 0;
            for(int x = 0; x <= n; x++) {
                for(int y = 0; x + y <= n; y++) {
                    t1[i] = (t1[i] + H(i, x) * F(i, y) % Q * y % Q * inv[x + y] % Q);
                    t2[i] = (t2[i] + H(i, x) * F(i, y) % Q * x % Q * inv[x + y] % Q);
                }
            }
            // printf("%d : %lld\n", i, t1[i]);
        }
        ll ans = 0;
        for(int i = 1; i <= n; i++) {
            for(int j = 0; j <= n; j++) {
                ans = (ans + A(i, j) * j % Q) % Q;
            }
        }
        printf("%lld\n", (ans % Q + Q) % Q);
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}