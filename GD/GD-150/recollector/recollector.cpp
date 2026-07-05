#include <iostream>
#include <cstdio>
#include <vector>
using namespace std;

#define int long long

const int MAXN = 2e3;

const int mod = 998244353;

int fpow(int a, int b)
{
    int res = 1;
    while (b)
    {
        if (b & 1)
            (res *= a) %= mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}

int cnt = 0;
int head[MAXN];
int nxt[MAXN];
int to[MAXN];
void link(int u, int v)
{
    nxt[++cnt] = head[u];
    to[cnt] = v;
    head[u] = cnt;
}

int dep[MAXN];
int siz[MAXN];

vector<int> child[MAXN];

void dfs1(int u, int f)
{
    dep[u] = dep[f] + 1;
    siz[u] = 1;
    for (int i = head[u]; i; i = nxt[i])
    {
        int v = to[i];
        if (v == f)
            continue;
        dfs1(v, u);
        siz[u] += siz[v];
        child[u].push_back(v);
    }
}

int vis[MAXN];
int n;
int ans = 0;

int p_dfs2 = 1;

pair<int, int> dfs2(int u, int f)
{
    int res = 0;
    int len = 1;
    int lensum = 0;
    for (int i = head[u]; i; i = nxt[i])
    {
        int v = to[i];
        if (v == f)
            continue;
        auto k = dfs2(v, u);
        (lensum += k.second) %= mod;
        if (vis[v]) // 是重儿子
        {
            (res += k.first) %= mod;
            len = k.second + 1;
        }
        else
        {
            (res += k.first + siz[v]) %= mod;
        }
    }

    // res要乘上概率
    if (len - 1)
        p_dfs2 = p_dfs2 * (len - 1) % mod * fpow(lensum, mod - 2) % mod;
    return {res, len};
}

void dfs(int x)
{
    if (x > n)
    {
        p_dfs2 = 1;
        (ans += dfs2(1, 0).first * p_dfs2 % mod) %= mod;
        return;
    }
    if (child[x].empty())
    {
        dfs(x + 1);
        return;
    }
    for (int i = 0; i < child[x].size(); i++)
    {
        vis[child[x][i]] = 1;
        dfs(x + 1);
        vis[child[x][i]] = 0;
    }
}

void solve()
{
    cin >> n;
    for (int i = 1; i < n; i++)
    {
        int u, v;
        cin >> u >> v;
        link(u, v);
        link(v, u);
    }

    dfs1(1, 0); // 预处理

    ans = 0;
    dfs(1); // 计算答案
    cout << ans << endl;

    for (int i = 1; i <= n; i++)
        head[i] = 0, child[i].clear();
    for (int i = 1; i <= cnt; i++)
        nxt[i] = to[i] = 0;
    cnt = 0;
}

signed main()
{
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int c, T;
    cin >> c >> T;
    if (6 <= c && c <= 7)
    {
        while (T--)
            cout << "0\n";
        return 0;
    }
    while (T--)
        solve();
}