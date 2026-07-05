#include <bits/stdc++.h>
using namespace std;
template<typename T>
void _db(T x) { cerr << " {" << x << "}"; }
template<typename T, typename ...args>
void _db(T x, args ...tmp) { _db(x), _db(tmp...); }
#define de(...) cerr << "(" << __LINE__ << ") " << #__VA_ARGS__ << " =", _db(__VA_ARGS__), cerr << endl
#define endl '\n'
const int N = 5e3 + 5;
const int mod = 998244353;
typedef long long ll;

int qpow(int x, int y)
{
    int res = 1;
    while (y)
    {
        if (y & 1)
            res = 1ll * res * x % mod;
        x = 1ll * x * x % mod;
        y >>= 1;
    }
    return res;
}

int n, f[N][N], dp[N][N], dr[N][N], totp[N], totr[N], a[N], b[N], tmp[N << 1], siz[N], dep[N];
int ans, inv[N << 1], fac[N << 1];
vector<int> g[N];

void init(const int M = 10002)
{
    fac[0] = fac[1] = 1;
    for (int i = 2; i <= M; i++)
        fac[i] = 1ll * fac[i - 1] * i % mod;
    int ifac = qpow(fac[M], mod - 2);
    for (int i = M; i > 0; i--)
    {
        inv[i] = 1ll * ifac * fac[i - 1] % mod;
        ifac = 1ll * ifac * i % mod;
    }
}

const int phi = 998244352;
int M, tr[N << 1];
void ntt_init(int len)
{
    int pw = 0;
    M = 1;
    while (M <= len)
        M <<= 1, ++pw;
    for (int i = 0; i < M; i++)
        tr[i] = (tr[i >> 1] >> 1) | ((i & 1) << (pw - 1));
}

void NTT(int *f)
{
    for (int i = 0; i < M; i++)
        if (i < tr[i])
            swap(f[i], f[tr[i]]);
    for (int k = 1; k < M; k <<= 1)
    {
        int wb = qpow(3, phi / (k << 1));
        for (int i = 0; i < M; i += (k << 1))
        {
            int w = 1;
            for (int j = 0; j < k; j++, w = 1ll * w * wb % mod)
            {
                int u = f[i + j];
                int v = 1ll * w * f[i + j + k] % mod;
                f[i + j] = (u + v) % mod;
                f[i + j + k] = (u - v + mod) % mod;
            }
        }
    }
}

void INTT(int *f)
{
    for (int i = 0; i < M; i++)
        if (i < tr[i])
            swap(f[i], f[tr[i]]);
    for (int k = 1; k < M; k <<= 1)
    {
        int wb = qpow(inv[3], phi / (k << 1));
        for (int i = 0; i < M; i += (k << 1))
        {
            int w = 1;
            for (int j = 0; j < k; j++, w = 1ll * w * wb % mod)
            {
                int u = f[i + j];
                int v = 1ll * w * f[i + j + k] % mod;
                f[i + j] = (u + v) % mod;
                f[i + j + k] = (u - v + mod) % mod;
            }
        }
    }
    for (int i = 0; i < M; i++)
        f[i] = 1ll * f[i] * inv[M] % mod;
}

void dfs(int x, int fa)
{
    siz[x] = 1;
    dep[x] = 0;
    if (fa)
        g[x].erase(find(g[x].begin(), g[x].end(), fa));
    if (g[x].empty())
    {
        f[x][0] = 1;
        return;
    }
    for (auto y : g[x])
    {
        dfs(y, x);
        dep[x] = max(dep[x], dep[y] + 1);
        siz[x] += siz[y];
    }
    int len = g[x].size();
    if (len == 1)
    {
        int y = g[x].back();
        for (int i = 0; i <= dep[y]; i++)
        {
            f[x][i + 1] = f[y][i];
        }
        return;
    }
    dp[0][0] = dr[len + 1][0] = 1;
    totp[0] = totr[len + 1] = 0;
    for (int i = 1; i <= len; i++)
    {
        int y = g[x][i - 1];
        totp[i] = totp[i - 1] + dep[y] + 1;
        for (int j = 0; j <= dep[y]; j++)
        {
            for (int k = totp[i]; k > j; k--)
            {
                dp[i][k] = (dp[i][k] + 1ll * dp[i - 1][k - j - 1] * f[y][j]) % mod;
            }
        }
        // for (int k = totp[i]; k >= 0; k--)
        // {
        //     de(x, y, k, dp[i][k]);
        // }
    }
    for (int i = len; i > 0; i--)
    {
        int y = g[x][i - 1];
        totr[i] = totr[i + 1] + dep[y] + 1;
        for (int j = 0; j <= dep[y]; j++)
        {
            for (int k = totr[i]; k > j; k--)
            {
                dr[i][k] = (dr[i][k] + 1ll * dr[i + 1][k - j - 1] * f[y][j]) % mod;
            }
        }
    }
    for (int id = 1; id <= len; id++)
    {
        int y = g[x][id - 1];
        int m = totp[id - 1] + totr[id + 1] + 1;
        // fill(tmp, tmp + m + 2, 0);
        // for (int i = 0; i <= totp[id - 1]; i++)
        // {
        //     for (int j = 0; j <= totr[id + 1]; j++)
        //     {
        //         tmp[i + j] = (tmp[i + j] + 1ll * dp[id - 1][i] * dr[id + 1][j]) % mod;
        //     }
        // }
        ntt_init(m);
        for (int i = 0; i < M; i++)
            a[i] = b[i] = 0;
        for (int i = 0; i <= totp[id - 1]; i++)
            a[i] = dp[id - 1][i];
        for (int i = 0; i <= totr[id + 1]; i++)
            b[i] = dr[id + 1][i];
        NTT(a), NTT(b);
        for (int i = 0; i < M; i++)
            tmp[i] = 1ll * a[i] * b[i] % mod;
        INTT(tmp);
        // for (int i = 0; i <= m; i++)
        //     cerr << tmp[i] << ' ';
        // cerr << endl;
        for (int i = 0; i <= dep[y]; i++)
        {
            for (int j = m; j >= 0; j--)
            {
                ans = (ans + 1ll * siz[y] * tmp[j] % mod * f[y][i] % mod * j % mod * inv[j + i + 1] % mod) % mod;
                f[x][i + 1] = (f[x][i + 1] + 1ll * tmp[j] * f[y][i] % mod * (i + 1) % mod * inv[j + i + 1] % mod) % mod;
            }
        }
    }
    // for (int i = 0; i <= dep[x]; i++)
    //     de(x, i, f[x][i]);
    for (int i = 0; i <= len + 1; i++)
    {
        fill(dp[i], dp[i] + totp[i] + 1, 0);
        fill(dr[i], dr[i] + totr[i] + 1, 0);
        totp[i] = totr[i] = 0;
    }
}

void Main()
{
    cin >> n;
    for (int i = 1; i <= n; i++)
    {
        g[i].clear();
        fill(f[i], f[i] + n + 1, 0);
    }
    for (int i = 1, x, y; i < n; i++)
    {
        cin >> x >> y;
        g[x].push_back(y);
        g[y].push_back(x);
    }
    ans = 0;
    dfs(1, 0);
    cout << ans << endl;
}

signed main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    init();
    int TID = 0, TaskCnt = 1;
    cin >> TID >> TaskCnt;
    while (TaskCnt--)
        Main();
    return 0;
}