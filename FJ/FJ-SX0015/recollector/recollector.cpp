#include<bits/stdc++.h>
#define rep(i, s, t) for(int i = (s); i <= (t); i ++)
#define per(i, s, t) for(int i = (s); i >= (t); i --)
using namespace std;
template<typename T> void chmin(T& x, T y) { x = min(x, y); }
template<typename T> void chmax(T& x, T y) { x = max(x, y); }
typedef long long ll;

const int N = 5005, p = 998244353;
int n;
vector<int> e[N];

int inv[N];
int f[N][N], g[N][N], sz[N], w[N];

ll qpow(ll a, ll b)
{
    if(!b) return 1;
    return ((b & 1) ? a : 1ll) * qpow(a * a % p, b >> 1) % p;
}

inline void add(int &x, ll y) { x = (x + y) % p; }

// pair<int, int> getfrac(int x)
// {
//     x = (x % p + p) % p;
//     rep(i, 1, 100) if(1ll * x * i % p <= 1e5)
//         return {1ll * x * i % p, i};
//     return {-1, -1};
// }

int fa[N];
void dfs(int x, int fa)
{
    ::fa[x] = fa;
    sz[x] = 1;
    g[x][0] = 1;
    bool leaf = 1;
    int son = 0;
    for(int i : e[x]) if(i != fa)
    {
        dfs(i, x);
        if(sz[i] > sz[son]) son = i;
        leaf = 0;
    }
    if(leaf)
    {
        w[x] = 0, f[x][0] = 1;
        goto F;
    }
    
    e[x].erase(find(e[x].begin(), e[x].end(), son));
    e[x].push_back(son);

    for(int i : e[x]) if(i != fa)
    {
        if(i == son)
        {
            rep(j, 1, sz[i])
            {
                int w0 = 0;
                rep(s, 0, sz[x])
                    add(w0, 1ll * f[i][j] * g[x][s] % p * j % p * inv[s + j]);
                add(w[i], w0);
                add(f[x][j], w0);
            }
            w[i] = 1 - w[i];
        }

        static int h[N];
        rep(j, 0, n) h[j] = 0;
        rep(j, 0, sz[x]) rep(k, 0, sz[i])
        {
            add(h[j + k], 1ll * g[x][j] * f[i][k]);
        }
        sz[x] += sz[i];
        rep(j, 0, sz[x]) g[x][j] = h[j];
    }
    
    for(int i : e[x]) if(i != fa && i != son)
    {
        static int h[N];
        
        int mn = 1e9;
        per(j, sz[i], 0) if(f[i][j]) mn = j;
        assert(mn < 1e9);

        int fi = qpow(f[i][mn], p - 2);
        rep(j, mn, sz[x])
        {
            h[j] = g[x][j];
            rep(k, mn + 1, min(j, sz[i]))
                add(h[j], -1ll * h[j - k] * f[i][k]);
            h[j - mn] = 1ll * h[j] * fi % p;
        }
        rep(j, sz[x] - mn + 1, sz[x]) h[j] = 0;
        
        rep(j, 1, sz[i])
        {
            // cerr << "+ " << i << " " << j << " " << s << " " << f[i][j] << " " << h[s] << endl;
            int w0 = 0;
            rep(s, 0, sz[x] - sz[i])
                add(w0, 1ll * f[i][j] * h[s] % p * j % p * inv[s + j]);
            add(w[i], w0);
            add(f[x][j], w0);
        }
        w[i] = 1 - w[i];
        // cerr << "+++ " << i << " " << w0 << " " << w1 << " " << (w0 + w1) % p << endl;
    }
    F:;
    per(i, sz[x], 1)
        f[x][i] = f[x][i - 1];
    f[x][0] = 0;

    // rep(i, 1, sz[x])
        // cerr << x << " " << i << " " << f[x][i] << " " << g[x][i] << endl;
}

void dfs2(int x, int fa)
{
    // cerr << x << " " << (accumulate(f[x] + 1, f[x] + sz[x] + 1, 0ll) + 1ll * w[x] * sz[x]) % p << "\n";
    add(w[x], w[fa]);
    for(int i : e[x]) if(i != fa)
        dfs2(i, x);
}

void solve()
{
    cin >> n;
    rep(i, 1, n) e[i].clear(), w[i] = 0;
    rep(i, 0, n) rep(j, 0, n) f[i][j] = g[i][j] = 0;
    rep(i, 1, n - 1)
    {
        int x, y; cin >> x >> y;
        e[x].push_back(y);
        e[y].push_back(x);
    }
    dfs(1, 0);
    dfs2(1, 0);
    int ans = 0;
    
    // rep(i, 1, n) 
    // {
    //     rep(j, 1, sz[i])
    //         add(ans, 1ll * f[i][j] * (sz[i] - j));
    //     for(int k : e[i]) if(k != fa[i])
    //         rep(j, 1, sz[i])
    //             add(ans, -1ll * f[k][j - 1] * (sz[k] - j + 1));
    // }
    // {auto [x, y] = getfrac(ans); cerr << x << " "<< y << endl;}
    // cerr << ans << endl; ans = 0;

    rep(i, 1, n) add(ans, w[i]);
    cout << (ans + p) % p << "\n";
}

signed main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    inv[0] = 1; rep(i, 1, N - 1) inv[i] = qpow(i, p - 2);
    ios::sync_with_stdio(0);cin.tie(0);
    int c, t; cin >> c >> t;
    while(t --) solve();

    return 0;
}