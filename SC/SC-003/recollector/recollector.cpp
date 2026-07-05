#include <bits/stdc++.h>

using namespace std;

typedef long long lnt;

const int N = 5007, M = 998244353;

int Tid;

int n;
vector<int> e[N];

int f[N][N];
int siz[N];
int ans;
int g[N];
int h[N];

int inv[N];

int ksm(int x, int y = M - 2, int res = 1) {
    for (; y; x = (lnt) x * x % M, y /= 2) {
        if (y & 1) {
            res = (lnt) res * x % M;
        }
    }
    return res;
}

//void line_inv(int n, int *a, int *iv) {
//    iv[0] = 1;
//    for (int i = 1; i <= n; ++ i) {
//        iv[i] = (lnt) iv[i - 1] * a[i] % M;
//    }
//    int pw = kms(iv[n]);
//    for (int i = n; i >= 1; -- i) {
//        iv[i] = (lnt) pw * iv[i - 1] % M;
//        pw = (lnt) pw * a[i] % M;
//    }
//}

inline void Am(int &x) {
    if (x >= M) {
        x -= M;
    }
}

inline void Dm(int &x) {
    if (x < 0) {
        x += M;
    }
}

void dfs(int u, int fa) {
    u[siz] = 0;
    if (u[e].size() == 1 && fa) {
        u[siz] = 1;
        f[u][1] = 1;
        return;
    }
    for (int v : e[u]) {
        if (v == fa) {
            continue;
        }
        dfs(v, u);
    }
    g[0] = 1;
    for (int v : e[u]) {
        if (v == fa) {
            continue;
        }
        for (int i = u[siz]; i >= 0; -- i) {
            for (int j = 1; j <= v[siz]; ++ j) {
                //cerr << ' ' << i << ' ' << j << ' ' << g[i] << ' ' << f[v][j] << '\n';
                g[i + j] = (g[i + j] + (lnt) g[i] * f[v][j]) % M;
            }
            g[i] = 0;
        }
        u[siz] += v[siz];
    }
    //cerr << u << ' ' << u[siz] << '\n';
    //for (int i = 0; i <= u[siz]; ++ i) {
    //    cerr << g[i] << ' ';
    //}
    //cerr << '\n';
    ans += u[siz];
    for (int v : e[u]) {
        if (v == fa) {
            continue;
        }
        int si = u[siz] - v[siz];
        int l = 1;
        while (l <= v[siz] && !f[v][l]) {
            ++ l;
        }
        if (!f[v][l]) {
            continue;
        }
        memcpy(h, g, sizeof(int) * (u[siz] + 3));
        for (int i = 0; i <= si; ++ i) {
            if (h[i + l]) {
                h[i] = ksm(f[v][l], M - 2, h[i + l]);
                for (int j = l; j <= v[siz]; ++ j) {
                    int p = (lnt) h[i] * f[v][j] % M; 
                    Dm(h[i + j] -= p);
                    p = (lnt) p * j % M * inv[i + j] % M;
                    Am(f[u][j + 1] += p);
                    ans = (
                        ans -
                        (lnt) v[siz] * p
                    ) % M;
                }
            }
        }
    }
    ++ u[siz];
    memset(g, 0, sizeof(int) * u[siz]);
    //cerr << "- " << ans << '\n';
}

void INIT() {
    inv[0] = 1;
    for (int i = 1; i < N; ++ i) {
        inv[i] = ksm(i);
    }
}

void WORK() {
    cin >> n;
    ans = 0;
    memset(f, 0, sizeof(f));
    for (int i = 1; i <= n; ++ i) {
        e[i].clear();
    }
    for (int i = 2; i <= n; ++ i) {
        int x, y;
        cin >> x >> y;
        e[x].emplace_back(y);
        e[y].emplace_back(x);
    }
    dfs(1, 0);
    if (ans < 0) {
        ans += M;
    }
    cout << ans << '\n';
}

#define filename "recollector"

int main() {
    #ifdef filename
    freopen(filename ".in", "r", stdin);
    freopen(filename ".out", "w", stdout);
    #endif
    cin.tie(0)->sync_with_stdio(0);
    
    int Turn = 1;
    cin >> Tid;
    cin >> Turn;
    INIT();
    while (Turn -- ) {
        WORK();
    }
    return 0;
}
/*

0 1
19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12

*/