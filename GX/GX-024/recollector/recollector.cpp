#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 5005;
const int Mod = 998244353;
vector<int> e[N];
int n, T, u, v, w, C, sz[N], dep[N];
long double l[N], sum[N], wgt[N], ans[N], anss, p[N], f[N], g[N]; // f[i] = p[i] * p[fa] * ... , g[i] = (1 - p[i]) * (1 - p[fa]) * ...
void dfs1(int u, int fa)
{
    sz[u] = 1;
    for (int v : e[u])
    {
        if (v == fa) continue;
        dep[v] = dep[u] + 1;
        dfs1(v, u);
        sz[u] += sz[v];
    }
    return;
}
void dfs2(int u, int fa)
{
    if (sz[u] == 1)
    {
        l[u] = 1, sum[u] = 0;
        return;
    }
    l[u] = 0, sum[u] = 0;
    for (int v : e[u])
    {
        if (v == fa) continue;
        dfs2(v, u);
        sum[u] += l[v];
        l[u] += (l[v] + 1) * l[v];
    }
    l[u] /= sum[u];
    return;
}
void dfs3(int u, int fa)
{
    if (sz[u] == 1)
        return;
    for (int v : e[u])
    {
        if (v == fa) continue;
        p[v] = l[v] / sum[u];
        f[v] = p[v] * f[u];
        g[v] = (1 - p[v]) * g[u];
        if (sum[fa] != 0)
            ans[v] = p[v] * ans[u] + (1 - p[v]) * (1 / sum[fa] + ans[u]);
        else
            ans[v] = p[v] * ans[u] + (1 - p[v]) * (1 + ans[u]);
        dfs3(v, u);
    }
    return;
}
int main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> C >> T;
    while (T--)
    {
        cin >> n;
        dep[1] = 1;
        for (int i = 1; i <= n; i++)
            e[i].clear();
        for (int i = 1; i < n; i++)
        {
            cin >> u >> v;
            e[u].push_back(v);
            e[v].push_back(u);
        }
        dfs1(1, 0);
        dfs2(1, 0);
        dfs3(1, 0);
        anss = 0;
        for (int i = 1; i <= n; i++)
        {
            cout << ans[i] << " ";
            anss += ans[i];
        }
        cout << "\n";
        cout << (ll)(anss * Mod) % Mod << "\n";
    }
    return 0;
}
