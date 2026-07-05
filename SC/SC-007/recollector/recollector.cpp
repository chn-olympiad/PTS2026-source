#include<bits/stdc++.h>
#define fup(i, bg, ed) for(int i = (bg); i <= (ed); i++)
#define fdn(i, bg, ed) for(int i = (bg); i >= (ed); i--)
#define mms(f, x) memset(f, x, sizeof f)
typedef long long lld;
typedef unsigned long long u64;
typedef double f64;
using namespace std;

struct AutoIO {
    AutoIO() {
        freopen("recollector.in", "r", stdin);
        freopen("recollector.out", "w", stdout);
        ios::sync_with_stdio(false);
        cin.tie(nullptr), cout.tie(nullptr);
    }
    ~AutoIO() {
        cout.flush();
        #ifdef Local
        cerr << clock() * 1000. / CLOCKS_PER_SEC << "ms" << "\n";
        #endif
    }
}__cdl_auto_io;

const int N = 5010;
const int P = 998244353;
int qpow(lld x, int p = P - 2) {
    lld res = 1;
    for(; p; p>>=1,x=x*x%P) if(p&1) res=res*x%P;
    return res;
}
int cid, T;
int n;
vector<int> e[N];
// struct Ex {
//     int p, e;
// };
// Ex operator + (Ex l, int r) {
//     return { l.p, (l.e + 1ll * l.p * r) % P  };
// }
// Ex operator + (Ex l, Ex r) {
//     return { (l.p + r.p) % P, (l.e + r.e) % P };
// }
// Ex operator * (Ex l, Ex r) {
//     return { 1ll * l.p * r.p % P, (1ll * l.p * r.e + 1ll * l.e * r.p) % P };
// }
// Ex f[N][N];
// Ex g[N][N], h[2][N], tmp[N];
int f[N][N], pp[N][N];
lld h[2][N], tmp[N];
int dep[N], mxdep[N], lson[N], siz[N], son[N];
lld ans;
int inv[N];
// clock_t clk;
// int tot;

void pre(int u, int fa) {
    siz[u] = 1;
    mxdep[u] = dep[u] = dep[fa] + 1;
    for(int v : e[u]) if(v != fa) {
        pre(v, u);
        siz[u] += siz[v];
        mxdep[u] = max(mxdep[u], mxdep[v]);
        if(mxdep[v] > mxdep[lson[u]]) lson[u] = v;
    }
}
void dfs(int u, int fa) {
    // cerr << u << " " << fa << "\n";
    int cmxdep = dep[u], s = 0;
    for(int v : e[u]) if(v != fa && v != lson[u]) dfs(v, u), cmxdep = max(cmxdep, mxdep[v]), s += mxdep[v] - dep[u]; 
    if(lson[u]) {
        dfs(lson[u], u);
        s += mxdep[u] - dep[u];
    } else {
        f[u][1] = 1;
        return ;
    }
    mms(h, 0);
    mms(tmp, 0);
    int ss = 0, cur = 0;
    h[!cur][0] = 1;
    for(int v : e[u]) if(v != fa && v != lson[u]) {
        mms(h[cur], 0);
        fup(j, 1, mxdep[v] - dep[u]) fup(s, 0, ss) {
            (h[cur][j+s] += 1ll * h[!cur][s] * f[v][j] % P) %= P;
        }
        ss += mxdep[v] - dep[u];
        cur ^= 1;
    }
    // fup(j, 1, mxdep[u] - dep[u]) fup(s, 0, ss) {
    //     int p = 1ll * f[lson[u]][j] * h[!cur][s] % P * j % P * inv[s+j] % P;
    //     // if(p) cerr << p << " " << lson[u] << " " << j << " " << s << " " << h[!cur][s] << "\n";
    //     (tmp[j+1] += p) %= P;
    //     (ans += 1ll * p * (siz[u] - siz[lson[u]] - 1) % P) %= P;
    // }
    {
        int v = lson[u];
        mms(h[cur], 0);
        lld sp = 0;
        fup(j, 1, mxdep[v] - dep[u]) fup(s, 0, ss) {
            // ++tot;
            int p = 1ll * f[lson[u]][j] * h[!cur][s] % P * pp[j][s+j] % P;
            (tmp[j+1] += p);
            // (ans += 1ll * p * (siz[u] - siz[lson[u]] - 1) % P);
            // sp += p;
            (h[cur][j+s] += 1ll * h[!cur][s] * f[v][j]) %= P;
        }
        fup(j, 1, mxdep[v] - dep[u] + 1) sp += tmp[j];
        (ans += sp % P * (siz[u] - siz[lson[u]] - 1) % P);

        ss += mxdep[v] - dep[u];
        cur ^= 1;
    }
    reverse(e[u].begin(), e[u].end());
    for(int v : e[u]) if(v != fa && v != lson[u]) {
        // memcpy(h[cur], h[!cur], sizeof h[cur]);
        // mms(h[cur], 0);
        fup(s, 0, ss) h[cur][s] = 0;
        // fup(s, 0, ss) fup(j, 1, mxdep[v] - dep[u]) if(s >= j) {
        //     (h[cur][s] += P - 1ll * h[cur][s-j] * f[v][j] % P) %= P;
        // }
        int mxd = mxdep[v] - dep[u], iv = qpow(f[v][mxd]);
        fdn(s, ss-mxd, 0) {
            h[cur][s] = h[!cur][s+mxd];
            fup(j, 1, mxd-1) {
                (h[cur][s] -= 1ll * h[cur][s+mxd-j] * f[v][j]) %= P;
            } 
            if(h[cur][s] < 0) h[cur][s] += P;
            h[cur][s] = 1ll * h[cur][s] * iv % P;
        }
    // clk -= clock();
        // cerr << v << "\n";
        // fup(s, 0, ss) cerr << h[cur][s] << " \n"[s==ss];
        lld sp = 0;
        fup(i, 1, mxdep[v] - dep[u]) fup(s, 0, ss-mxd) {
            int p = 1ll * f[v][i] * h[cur][s] % P * pp[i][s+i] % P;
            (tmp[i+1] += p);
            // (ans += 1ll * p * (siz[u] - siz[v] - 1) % P);
            sp += p;
        }
        (ans += sp % P * (siz[u] - siz[v] - 1) % P);
    // clk += clock();
        // fup(i, 1, mxdep[v] - dep[u]) fup(s1, 0, n) fup(s2, 0, n) {
        //     int p = 1ll * f[v][i] * g[son[v]][s1] % P * h[!cur][s2] % P * i % P * inv[s1+s2+i] % P;
        //     // if(p) cerr << p << " " << v << " " << i << " " << s1 << " " << g[son[v]][s1] << " " << s2 << " " << h[!cur][s2] << "\n";
        //     (tmp[i+1] += p) %= P;
        //     (ans += 1ll * p * (siz[u] - siz[v] - 1) % P) %= P;
        // }
        // mms(h[cur], 0);
        // fup(j, 1, mxdep[v] - dep[u]) fup(s, 0, n) {
        //     (h[cur][j+s] += 1ll * h[!cur][s] * f[v][j] % P) %= P;
        // }
        // cur ^= 1;
    }
    fup(j, 1, mxdep[u] - dep[u] + 1) f[u][j] = tmp[j] % P;
}

void slv() {
    ans = 0;
    fup(i, 1, n) e[i].clear();
    mms(dep, 0);
    mms(mxdep, 0);
    mms(lson, 0);
    mms(siz, 0);
    mms(f, 0);
    cin >> n;
    for(int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        e[u].emplace_back(v);
        e[v].emplace_back(u);
    }
    pre(1, 0);
    dfs(1, 0);
    // fup(i, 1, n) {
    //     int s = 0;
    //     fup(j, 1, n) if(f[i][j]) {
    //         (s += f[i][j]) %= P;
    //         fprintf(stderr, "f[%d][%d] = %d\n", i, j, f[i][j]);
    //     }
    //     cerr << s << "\n";
    // }
    cout << ans % P << "\n";
    cout.flush();
}

main() {
    for(int i = 1; i < N; i++) inv[i] = qpow(i);
    for(int i = 0; i < N; i++) for(int j = i; j < N; j++) pp[i][j] = 1ll * i * inv[j] % P;
    cin >> cid >> T;
    fup(tc, 1, T) slv();
    // cerr << "Timer: " << clk * 1000. / CLOCKS_PER_SEC << "ms" << endl;
    // cerr << tot << endl;
}