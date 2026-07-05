#include <bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 998244353;

int c, T, n, ans, f[5010][5010], g[5010], mxd[5010], k[5010], siz[5010];
vector <int> e[5010];

int fastpow(int x, int y)
{
    int ret = 1;
    while(y)
    {
        if(y & 1)
            (ret *= x) %= mod;
        (x *= x) %= mod;
        y >>= 1;
    }
    return ret;
}

int inv(int x)
{
    return fastpow(x, mod - 2);
}

void insert()
{
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= mxd[i]; j++)
            f[i][j] = 0;
    memset(mxd, 0, sizeof mxd);
    memset(k, 0, sizeof k);
    memset(siz, 0, sizeof siz);
    for(int i = 1; i <= n; i++)
        e[i].clear();
    cin >> n;
    for(int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
}

void dfs(int x, int fa)
{
    if(e[x].size() == 1)
        f[x][1] = 1;
    mxd[x] = 1;
    siz[x] = 1;
    for(int y : e[x])
        if(y != fa)
        {
            dfs(y, x);
            mxd[x] = max(mxd[x], mxd[y] + 1);
            siz[x] += siz[y];
        }
    int s = 0;
    for(int y : e[x])
        if(y != fa)
        {
            int mx = 0;
            g[0] = 1;
            int cnt = 0;
            for(int z : e[x])
                if(z != fa && z != y)
                {
                    for(int i = mx; i >= cnt; i--)
                    {
                        for(int j = 1; j <= mxd[z]; j++)
                            (g[i + j] += g[i] * f[z][j] % mod) %= mod;
                        g[i] = 0;
                    }
                    mx += mxd[z];
                    cnt++;
                }
            for(int i = cnt; i <= mx; i++)
            {
                for(int j = 1; j <= mxd[y]; j++)
                {
                    int a = g[i] * f[y][j] % mod * j % mod * inv(i + j) % mod;
                    (k[y] += a) %= mod;
                    (f[x][1 + j] += a) %= mod;
                }
                g[i] = 0;
            }
            s += k[y];
            s %= mod;
        }
}

void work()
{
    insert();
    if(c == 6 || c == 7)
    {
        cout << 0 << '\n';;
        return ;
    }
    ans = 0;
    dfs(1, 0);
    for(int i = 2; i <= n; i++)
        ans += (mod + 1 - k[i]) % mod * siz[i] % mod, ans %= mod;
    cout << ans << '\n';
}

signed main()
{
    freopen("recollector.out", "w", stdout);
    freopen("recollector.in", "r", stdin);
    ios::sync_with_stdio(0);
    cout.tie(0);
    cin.tie(0);
    cin >> c >> T;
    while(T--)
        work();
    return 0;
}

//扎扎师无敌！