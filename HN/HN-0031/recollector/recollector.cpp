#include <iostream>
#include <vector>

using namespace std;

// #define int long long

const int N = 5005, mod = 998244353;

inline int pls(int x, int y) {return ((x + y >= mod) ? x + y - mod : x + y);}
inline int sub(int x, int y) {return ((x >= y) ? x - y : x - y + mod);}
inline int mul(int x, int y) {return 1ll * x * y % mod;}

// bool BE;
int n, f[N][N], p[N][N], tmp[N], dis[N], inv[N], siz[N], ans;
vector<int> g[N];
// bool ED;

int qpow(int x, int y) {
    int res = 1;

    for(; y; y >>= 1, x = mul(x, x)) {
        if(y & 1) {
            res = mul(res, x);
        }
    }

    return res;
}

void init() {
    for(int i = 1; i <= 5000; i++) {
        inv[i] = qpow(i, mod - 2);
    }
}

void clear() {
    ans = 0;
    for(int i = 1; i <= n; i++) {
        g[i].clear();
    }
}

void dfs(int u, int fa) {
    int mx = 0;

    dis[u] = siz[u] = 1;

    for(int v : g[u]) {
        if(v == fa) {
            continue;
        }

        dfs(v, u);
        dis[u] = max(dis[u], dis[v] + 1);
        siz[u] += siz[v];

        if(mx == 0) {
            mx = dis[v];
            for(int i = 1; i <= dis[v]; i++) {
                p[u][i] = f[v][i];
            }
            continue;
        }

        for(int i = 1; i <= mx; i++) {
            tmp[i] = p[u][i];
            p[u][i] = 0;
        }
        for(int i = 1; i <= mx; i++) {
            for(int j = 1; j <= dis[v]; j++) {
                p[u][i + j] = pls(p[u][i + j], mul(tmp[i], f[v][j]));
            }
        }

        mx += dis[v];
    }

    // if(u == 1) {
    //     int s = 0;

    //     for(int i = 1; i <= 5; i++) {
    //         cout << p[u][i] << ' ';
    //         s = pls(s, p[u][i]);
    //     }
    //     cout << '\n';
    //     cout << s << '\n';
    // }

    for(int i = 1; i <= dis[u]; i++) {
        f[u][i] = 0;
    }

    if(mx == 0) {
        f[u][1] = 1;
        return ;
    }

    for(int v : g[u]) {
        if(v == fa) {
            continue;
        }

        for(int i = 1; i <= mx; i++) {
            tmp[i] = p[u][i];
            p[u][i] = 0;
        }
        mx -= dis[v];
        for(int i = mx; i; i--) {
            p[u][i] = mul(tmp[i + dis[v]], qpow(f[v][dis[v]], mod - 2));
            for(int j = 1; j <= dis[v]; j++) {
                tmp[i + j] = sub(tmp[i + j], mul(p[u][i], f[v][j]));
            }
        }

        if(mx == 0) {
            for(int i = 1; i <= dis[v]; i++) {
                f[u][i + 1] = f[v][i];
            }

            continue;
        }

        int s = 0;

        for(int i = 1; i <= dis[v]; i++) {
            for(int j = 1; j <= mx; j++) {
                int sum = mul(mul(i, inv[i + j]), mul(p[u][j], f[v][i]));

                f[u][i + 1] = pls(f[u][i + 1], sum);
                s = pls(s, sum);
            }

        }
        ans = pls(ans, mul(siz[v], sub(1, s)));
        // cout << u << ' ' << v << ' ' << mul(18, s) << '\n';

        for(int i = 1; i <= mx; i++) {
            tmp[i] = p[u][i];
            p[u][i] = 0;
        }
        for(int i = 1; i <= mx; i++) {
            for(int j = 1; j <= dis[v]; j++) {
                p[u][i + j] = pls(p[u][i + j], mul(tmp[i], f[v][j]));
            }
        }
        mx += dis[v];
    }

    for(int i = 1; i <= mx; i++) {
        p[u][i] = 0;
    }
}

void solve() {
    cin >> n;

    clear();

    for(int i = 1; i < n; i++) {
        int x, y;

        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }

    dfs(1, 1);

    cout << ans << '\n';
}

signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);

    // cerr << (&BE - &ED) / 1048576.0 << '\n';

    init();

    int _C, _T;
    
    cin >> _C >> _T;

    while(_T--) {
        solve();
    }
}