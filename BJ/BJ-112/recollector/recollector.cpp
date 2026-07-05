#include <bits/stdc++.h>
#define int long long
#define ll long long
#define ull unsigned long long
#define i128 __int128
#define ld long double
#define pii pair<int, int>
#define vi vector<int>
#define vpii vector<pair<int, int>
#define pb push_back
#define m_p make_pair
#define fi first
#define se second
#define pcnt __builtin_popcountll
using namespace std;
const int inf = (sizeof(int) == 4 ? 0x3f3f3f3f : 0x3f3f3f3f3f3f3f3f);
const int mod = 998244353;
const ld eps = 1e-9;
void inc(int &x, int y) { x = (x + y >= mod ? x + y - mod : x + y); }
void dec(int &x, int y) { x = (x < y ? x + mod - y : x - y); }
ll ksm(ll a, int b)
{
    ll t = 1;
    while (b)
    {
        if (b & 1) t = t * a % mod;
        a = a * a % mod, b >>= 1;
    }
    return t;
}
int fac[5010], invfac[5010];
void init(int n)
{
    fac[0] = 1;
    for (int i = 1; i <= n; i++) fac[i] = fac[i - 1] * i % mod;
    invfac[n] = ksm(fac[n], mod - 2);
    for (int i = n - 1; i >= 0; i--) invfac[i] = invfac[i + 1] * (i + 1) % mod;
}
int inv_fast(int n) { return fac[n - 1] * invfac[n] % mod; }
vi v[5010];
int n, ans, siz[5010], mx[5010], son[5010], dp[5010][5010], f[5010], g[5010], h[5010];
void dfs(int x, int fa)
{
    siz[x] = 1, mx[x] = 1;
    vi vec;
    for (auto i : v[x])
    {
        if (i == fa) continue;
        dfs(i, x);
        siz[x] += siz[i];
        mx[x] = max(mx[x], mx[i] + 1);
        vec.pb(i);
    }
    if (vec.empty())
    {
        dp[x][1] = 1;
        return;
    }
    int sum = 0;
    f[0] = 1;
    for (auto i : vec)
    {
        for (int j = 0; j <= sum; j++) for (int k = 0; k <= mx[i]; k++) g[j + k] = (g[j + k] + f[j] * dp[i][k]) % mod;
        sum += mx[i];
        for (int j = 0; j <= sum; j++) f[j] = g[j], g[j] = 0;
    }
    for (auto i : vec)
    {
        for (int j = 0; j <= sum; j++) g[j] = f[j], h[j] = 0;
        int iv = ksm(dp[i][mx[i]], mod - 2);
        for (int j = sum; j >= mx[i]; j--)
        {
            int t = g[j] * iv % mod;
            for (int k = 0; k <= mx[i]; k++) dec(g[j - mx[i] + k], t * dp[i][k] % mod);
            inc(h[j - mx[i]], t);
        }
        int p = 1;
        for (int j = 0; j <= sum - mx[i]; j++) for (int k = 0; k <= mx[i]; k++)
        {
            int w = h[j] * dp[i][k] % mod * k % mod * inv_fast(j + k) % mod;
            inc(dp[x][k + 1], w);
            dec(p, w);
        }
        inc(ans, p * siz[i] % mod);
    }
}
signed main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    init(5000);
    int c, T;
    cin >> c >> T;
    while (T--)
    {
        cin >> n;
        for (int i = 1; i <= n; i++) v[i].clear();
        for (int i = 1; i < n; i++)
        {
            int x, y;
            cin >> x >> y;
            v[x].pb(y), v[y].pb(x);
        }
        for (int i = 1; i <= n; i++) for (int j = 0; j <= n; j++) dp[i][j] = 0;
        ans = 0;
        dfs(1, 0);
        cout << ans << '\n';
    }
    return 0;
}