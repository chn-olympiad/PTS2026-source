#include <bits/stdc++.h>

using namespace std;

const int N = 5005;
const int mod = 998244353;

int id, t, n, ans;
int siz[N], f[N][N], g[N][N], inv[N]; // f[i][j] 表示从 i 结点往下走重链长度为 j 的概率
vector < int > e[N];

inline int fast_pow ( int a, int b ) {
    int res = 1;
    while ( b ) {
        if ( b & 1 ) {
            res = 1ll * res * a % mod;
        }
        b >>= 1;
        a = 1ll * a * a % mod;
    }
    return res;
}

void dfs ( int x, int fa ) {
    siz[x] = 1;
    g[x][0] = 1;
    int son = 0;
    for ( int v : e[x] ) {
        if ( v != fa ) {
            dfs ( v, x );
            for ( int i = siz[x]; i >= 0; -- i ) {
                for ( int j = siz[v]; j >= 1; -- j ) {
                    g[x][i + j] += 1ll * g[x][i] * f[v][j] % mod;
                    g[x][i + j] %= mod;
                }
                g[x][i] = 0;
            }
            son ++;
            siz[x] += siz[v];
        }
    }
    if ( !son ) {
        f[x][1] = 1;
        return ;
    }
    for ( int v : e[x] ) {
        if ( v != fa ) {
            int lim = 0;
            for ( int i = 0; i <= siz[v]; ++ i ) {
                if ( f[v][i] ) {
                    lim = i;
                    break;
                }
            }
            for ( int i = lim; i <= siz[x] - siz[v] + lim; ++ i ) {
                if ( g[x][i] ) {
                    g[x][i - lim] = 1ll * g[x][i] * fast_pow ( f[v][lim], mod - 2 ) % mod;
                    for ( int j = lim; j <= siz[v]; ++ j ) {
                        g[x][i - lim + j] -= 1ll * g[x][i - lim] * f[v][j] % mod;
                        g[x][i - lim + j] %= mod;
                    }
                }
            }
            // 扣掉 v 之后的 DP 数组
            for ( int i = 0; i <= siz[x] - siz[v]; ++ i ) {
                if ( g[x][i] ) {
                    for ( int j = lim; j <= siz[v]; ++ j ) {
                        int tmp = 1ll * f[v][j] * g[x][i] % mod * inv[i + j] % mod;
                        f[x][j + 1] += 1ll * j * tmp % mod; // 选择 x -> v 这条边作为重边
                        f[x][j + 1] %= mod;
                        ans += 1ll * i * tmp % mod * siz[v] % mod; // x -> v 是轻边，则子树内每个点都会被这条边贡献
                        ans %= mod;
                    }
                }
            }
            // 补充回去
            for ( int i = siz[x] - siz[v]; i >= 0; -- i ) {
                for ( int j = siz[v]; j >= lim; -- j ) {
                    g[x][i + j] += 1ll * g[x][i] * f[v][j] % mod;
                    g[x][i + j] %= mod;
                }
                g[x][i] = 0;
            }
        }
    }
}

signed main () {
    freopen ( "recollector.in", "r", stdin );
    freopen ( "recollector.out", "w", stdout );
    ios :: sync_with_stdio ( false );
    cin.tie ( 0 ), cout.tie ( 0 );
    inv[0] = 1;
    for ( int i = 1; i < N; ++ i ) {
        inv[i] = fast_pow ( i, mod - 2 );
    }
    cin >> id >> t;
    while ( t -- ) {
        ans = 0;
        cin >> n;
        memset ( f, 0, sizeof ( f ) );
        memset ( g, 0, sizeof ( g ) );
        for ( int i = 1; i <= n; ++ i ) {
            e[i].clear ();
        }
        for ( int i = 1; i < n; ++ i ) {
            int u, v;
            cin >> u >> v;
            e[u].push_back ( v ), e[v].push_back ( u );
        }
        dfs ( 1, 0 );
        cout << ( ans % mod + mod ) % mod << '\n';
    }
    return 0;
}