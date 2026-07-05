#include<bits/stdc++.h>
using namespace std;
#define int long long
#define P emplace_back
#define pii pair<int, int>
#define fi first
#define se second
#define rep(i, a, b) for(int i = (a); i <= (b); i++)
#define per(i, a, b) for(int i = (a); i >= (b); i--)
#define all(a) a.begin(), a.end()
#define CLEAR(a, v) memset(a, (v), sizeof(a))
bool MBE;
namespace SOLVER {
const int N = 5005, M = 998244353;
int qpow(int x, int y = M - 2) {int s = 1; for(; y; y >>= 1, x = x * x % M) if(y & 1) s = s * x % M; return s;}
int n, inv[N], sum[N], mxd[N], f[N][N], res[N], f0[2][N], f1[2][N], ans; vector<int> g[N];
void dfs(int u, int p, int dep) {
    int sz = g[u].size(), cur = 0; sum[u] = 1, mxd[u] = 1; ans += dep; 
    if(g[u].size() == 1) {f[u][1] = 1; return;}
    for(int v : g[u]) if(v != p) dfs(v, u, dep + 1); 
    CLEAR(f0, 0), CLEAR(f1, 0); f0[0][0] = 1;
    for(int v : g[u]) if(v != p) {
        sum[u] += sum[v]; if(mxd[v] + 1 > mxd[u]) mxd[u] = mxd[v] + 1;
        rep(i, 0, cur) rep(j, 1, mxd[v]) if(f[v][j]) {
            (f0[1][i + j] += f0[0][i] * f[v][j]) %= M;
            (f1[1][i + j] += f1[0][i] * f[v][j] + f0[0][i] * f[v][j] % M * j * sum[v]) %= M;
        }
        cur += mxd[v]; 
        rep(i, 0, cur) f0[0][i] = f0[1][i], f1[0][i] = f1[1][i], f0[1][i] = f1[1][i] = 0;
    }
    // cerr << u << " -------------" << endl;
    // rep(i, 0, cur) cerr << f0[0][i] << ' '; cerr << endl;
    // rep(i, 0, cur) cerr << f1[0][i] << ' '; cerr << endl;
    rep(i, 1, cur) (ans -= f1[0][i] * inv[i]) %= M;
    // for(int w : g[u]) if(w != p) {
    //     CLEAR(f0, 0); f0[0][0] = 1; cur = 0;
    //     for(int v : g[u]) if(v != p && v != w) {
    //         rep(i, 0, cur) rep(j, 1, mxd[v]) {
    //             (f0[1][i + j] += f0[0][i] * f[v][j]) %= M;
    //         }
    //         cur += mxd[v]; 
    //         rep(i, 0, cur) f0[0][i] = f0[1][i], f0[1][i] = 0;
    //     }
    //     rep(i, 0, cur) rep(j, 1, mxd[w]) 
    //         (f[u][j + 1] += f0[0][i] * f[w][j] % M * j % M * inv[i + j]) %= M;
    // }
    for(int v : g[u]) if(v != p) {
        int q = -1; rep(i, 0, mxd[v]) if(f[v][i]) {q = i; break;} int iv = qpow(f[v][q]);
        rep(i, 0, cur - mxd[v]) {
            res[i] = f0[0][i + q]; 
            per(j, i - 1, 0) {
                if(i + q - j > mxd[v]) break;
                (res[i] -= res[j] * f[v][i + q - j]) %= M;
            }
            res[i] = res[i] * iv % M;
        }
        // rep(i, 0, cur) {
        //     int sum = 0;
        //     rep(j, 0, cur) (sum += res[j] * f[v][i - j]) %= M;
        //     assert((sum - f0[0][i]) % M == 0);
        // }
        rep(i, 0, cur - mxd[v]) rep(j, 1, mxd[v]) 
            (f[u][j + 1] += res[i] * f[v][j] % M * j % M * inv[i + j]) %= M;
    }
    // cerr << u << " : ";
    // rep(i, 1, mxd[u]) cerr << f[u][i] << ", "; cerr << endl;
}
void MAIN() {
    cin >> n; ans = 0; CLEAR(f, 0); rep(i, 1, n) g[i].clear(); g[1].P(0);
    inv[1] = 1; rep(i, 2, n) inv[i] = M - M / i * inv[M % i] % M;
    // rep(i, 1, n) cerr << inv[i] << ' '; cerr << endl;
    rep(i, 2, n) {int u, v; cin >> u >> v; g[u].P(v), g[v].P(u);}
    dfs(1, 0, 0); cout << (ans % M + M) % M << endl;
}
}
bool MED;
signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin.tie(0), cout.tie(0), ios::sync_with_stdio(0);
    int id, T = 1; cin >> id >> T; while(T--) SOLVER::MAIN();
    cerr << (&MBE - &MED) / 1024 << " kb, " << clock() * 1000 / CLOCKS_PER_SEC << " ms" << endl;
} 