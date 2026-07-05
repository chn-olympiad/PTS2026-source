bool stamem;

#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

#define MAXN 5005
#define MOD 998244353ll

using ll = long long;

ll qpow(ll b, ll p)
{
    ll r = 1;
    while (p)
    {
        if (p & 1)
        {
            r = r * b % MOD;
        }
        b = b * b % MOD;
        p >>= 1;
    }
    return r;
}

ll inv[MAXN];

int n;

vector<int> e[MAXN];

// f_{i, x}: prob of i with a hl of len x
ll f[MAXN][MAXN];

ll cp[MAXN][MAXN];
ll cf[MAXN], lf[MAXN];

int md[MAXN], sd[MAXN], sz[MAXN];

ll res = 0;

void dfs(int p, int fa)
{
    if (fa)
    {
        e[p].erase(find(e[p].begin(), e[p].end(), fa));
    }
    for (int i = 0; i <= md[p]; i++) // clear
    {
        f[p][i] = 0;
    }
    md[p] = 1;
    // sd[p] = 0;
    sz[p] = 1;
    if (e[p].empty())
    {
        f[p][1] = 1;
        return;
    }
    for (int u : e[p])
    {
        dfs(u, p);
        md[p] = max(md[p], md[u] + 1);
        // sd[p] += md[u];
        sz[p] += sz[u];
    }
    cp[0][0] = 1;
    int cs = 0;
    for (int x = 0; x < e[p].size(); x++)
    {
        int u = e[p][x];
        for (int i = 0; i <= cs + md[u]; i++)   
        {
            cp[x + 1][i] = 0;
        }
        for (int i = 0; i <= cs; i++)
        {
            for (int j = 1; j <= md[u]; j++)
            {
                cp[x + 1][i + j] = (cp[x + 1][i + j] + cp[x][i] * f[u][j]) % MOD;
            }
        }
        cs += md[u];
    }
    for (int i = 0; i <= cs; i++)
    {
        lf[i] = 0;
        cf[i] = 1;
    }
    for (int x = e[p].size() - 1; ~x; x--)
    {
        int u = e[p][x];
        for (int i = 0; i <= cs; i++)
        {
            swap(lf[i], cf[i]);
            cf[i] = 0;
        }
        cs -= md[u];
        for (int j = 1; j <= md[u]; j++)
        {
            ll wp = 0;
            for (int i = 0; i <= cs; i++)
            {
                // P of u winning
                // lf[i]
                // j / (i + j) * cp[x][i] * f[u][j]
                ll H = lf[i + j] * f[u][j] % MOD;
                ll P = H * i % MOD * inv[i + j] % MOD;
                cf[i] = (cf[i] + P) % MOD;
                wp = (wp + (MOD + H - P) * cp[x][i]) % MOD;
                f[p][j + 1] = (f[p][j + 1] + (MOD + H - P) * cp[x][i]) % MOD;
            }
            res = (res + (f[u][j] + MOD - wp) * sz[u]) % MOD;
        }
    }
}

void solve()
{
    cin >> n;
    for (int i = 1; i <= n; i++)
    {
        e[i].clear();
    }
    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    res = 0;
    dfs(1, 0);
    cout << res << '\n';
}

bool endmem;
int main()
{
    #ifdef OFFLINE
    fprintf(stderr, "%.3fMiB\n", abs(&stamem - &endmem) / 1048576.);
    #endif
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    for (int i = 1; i < MAXN; i++)
    {
        inv[i] = qpow(i, MOD - 2);
    }
    int Tid, t;
    cin >> Tid >> t;
    while (t--)
    {
        solve();
    }
    return 0;
}
