#include <bits/stdc++.h>
using namespace std;

const long long mod = 998244353;

int ID, T, n, m;
vector<int> g[5005];
long long f[5005], h[5005];
long long sz[5005];

long long qpow(long long x, long long y)
{
    long long res = 1;
    while (y)
    {
        if (y & 1)
            res = res * x % mod;
        x = x * x % mod;
        y >>= 1;
    }
    return res;
}

void dp(int u, int pre)
{
    sz[u] = h[u] = 1;
    f[u] = 0;
    long long sum = 0, cnt = 0;
    for (auto v : g[u])
    {
        if (v == pre)
            continue;
        cnt++;
        dp(v, u);
        f[u] = (f[u] + f[v]) % mod;
        sum = (sum + h[v]) % mod;
        sz[u] += sz[v];
    }
    if (cnt == 0)
    {
        // h[u] = 1;
        return ;
    }
    sum = qpow(sum, mod - 2);
    for (auto v : g[u])
    {
        if (v == pre)
            continue;
        long long p = h[v] * sum % mod;
        f[u] = (f[u] + (sz[u] - 1 - sz[v]) * (cnt - 1) % mod * p % mod) % mod;
        h[u] = (h[u] + h[v] * p % mod) % mod;
        // cout << p << " " << h[v] << "\n";
    }
    // cout << h[u] << "\n";
}
int main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    // cout << 117 * qpow(20, mod - 2) % mod << "\n";
    // cout << 11 * qpow(20, mod - 2) << "\n";

    cin >> ID >> T;
    while (T--)
    {
        cin >> n;
        for (int i = 1; i <= n; i++)
            g[i].clear();
        for (int i = 1; i < n; i++)
        {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        dp(1, 0);
        // cout << "h = :\n";
        // for (int i = 1; i <= n; i++)
        //     cout << h[i] << " ";
        // cout << "\n";
        // cout << "  " << h[2] << "  \n";
        cout << f[1] << "\n";
    }
}