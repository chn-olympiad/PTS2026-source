#include <bits/stdc++.h>
#define filename "recollector"
using namespace std;

#define inf 0x3f3f3f3f
#define Linf 0x3f3f3f3f3f3f3f3fll
#define upw(i, a, b) for(int i = (a); i <= (b); ++i)
#define dnw(i, a, b) for(int i = (a); i >= (b); --i)
#define pii pair<int, int>
#define all(v) v.begin(), v.end()

template<class T> bool vmin(T &a, T b) { return b < a ? (a = b, 1) : 0; }
template<class T> bool vmax(T &a, T b) { return b > a ? (a = b, 1) : 0; }
template<class T> void clear(T &a) { T().swap(a); }

const int N = 5005;

int Type;

const int P = 998244353;
void vadd(int &a, int b) { a += b; if(a >= P) a -= P; }
int qpow(int a, int b) {
    int res = 1;
    while(b) {
        if(b & 1) res = 1ll * res * a % P;
        a = 1ll * a * a % P, b >>= 1;
    }
    return res;
}

int n;
vector<int> G[N];

int inv[N];

int mxd[N];
int tot[N], sz[N];
int f[N][N], g[N][N], tg[N][N];
int ans, h[2][N], th[2][N];
void DFS(int u, int fa) {
    mxd[u] = 1;
    sz[u] = 1;
    int leaf = 1;
    for(auto v : G[u]) if(v != fa) {
        DFS(v, u);
        sz[u] += sz[v];
        vmax(mxd[u], mxd[v] + 1);
        leaf = 0;
    }
    if(leaf) {
        tot[u] = 1;
        f[u][1] = 1;
        return;
    }
    sort(all(G[u]), [&] (int x, int y) { return mxd[x] < mxd[y]; });
    g[0][0] = 1;
    h[0][0] = 1;
    int d = 0;
    for(auto v : G[u]) if(v != fa) {
        upw(i, 0, d) {
            upw(j, 0, tot[u]) tg[i][j] = g[i][j];
            upw(j, 0, tot[u] + mxd[v]) g[i][j] = 0;
        }
        upw(i, 0, 1) {
            upw(j, 0, tot[u]) th[i][j] = h[i][j];
            upw(j, 0, tot[u] + mxd[v]) h[i][j] = 0;
        }
        upw(i, 0, d) {
            upw(j, 0, tot[u]) {
                upw(k, 1, mxd[v]) {
                    vadd(g[i][j + k], 1ll * tg[i][j] * f[v][k] % P);
                }
            }
        }
        upw(i, 0, 1) {
            upw(j, 0, tot[u]) {
                upw(k, 1, mxd[v]) {
                    vadd(h[i][j + k], 1ll * th[i][j] * f[v][k] % P);
                    //cerr << "meow " << i << ' ' << j + k << ' ' << h[i][j + k] << '\n';
                }
            }
        }

        upw(j, 0, tot[u]) {
            upw(k, 1, mxd[v]) {
                vadd(g[k][j + k], 1ll * tg[0][j] * f[v][k] % P * k % P);
                vadd(h[1][j + k], 1ll * th[0][j] * f[v][k] % P * (P - k) % P * sz[v] % P);
            }
        }
        tot[u] += mxd[v];
        vmax(d, mxd[v]);
    }
    tot[u] += 1;
    upw(i, 2, mxd[u]) {
        int sum = 0;
        upw(j, 1, tot[u]) {
            vadd(sum, 1ll * g[i - 1][j] * inv[j] % P);
        }
        f[u][i] = sum;
    }

    int res = 0;
    upw(j, 1, sz[u]) vadd(res, 1ll * h[1][j] * inv[j] % P);
    //cerr << u << ":\n";
    //upw(j, 1, sz[u]) cerr << (P - h[1][j]) % P << ' ';
    //cerr << '\n';
    //cerr << res << '\n';
    vadd(ans, sz[u] - 1);
    vadd(ans, res);
    upw(i, 0, mxd[u]) upw(j, 0, tot[u]) g[i][j] = 0;
    upw(i, 0, 1) upw(j, 0, tot[u]) h[i][j] = 0;
}

void WaterM() {
    cin >> n;
    upw(i, 1, n - 1) {
        int u, v; scanf("%d%d", &u, &v);
        G[u].push_back(v), G[v].push_back(u);
    }
    ans = 0;
    DFS(1, 0);
    /*
    upw(i, 1, n) {
        cerr << i << ": ";
        upw(j, 0, n) cerr << f[i][j] << ' ';
        cerr << '\n';
    }
    cerr << '\n';
    */
    //cerr << ans << '\n';
    cout << ans << '\n';

    upw(i, 1, n) upw(j, 0, n) f[i][j] = 0;
    upw(i, 1, n) clear(G[i]), mxd[i] = sz[i] = tot[i] = 0;
}

signed main() {
    freopen(filename".in", "r", stdin), freopen(filename".out", "w", stdout);
    signed _ = 1;
    cin >> Type;
    scanf("%d", &_);
    upw(i, 1, 5000) inv[i] = qpow(i, P - 2);
    upw(round, 1, _) WaterM();
    return 0;
}
