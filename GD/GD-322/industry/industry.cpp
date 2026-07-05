#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;
const int MAXN = 1e5 + 5;
int n, f[MAXN];
vector<int> g[MAXN];
inline void dfs(const int &u, const int &fa)
{
    f[u] = 1;
    for (const auto &v : g[u])
    {
        if (v == fa)
            continue;
        dfs(v, u);
        f[u] += f[v];
    }
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    int c;
    cin >> c >> n;
    do
    {
        int u, v;
        for (int i = 1; i < n; ++i)
        {
            cin >> u >> v;
            g[u].emplace_back(v);
            g[v].emplace_back(u);
        }
    } while (0);
    int m, s, t, ox, oy, r;
    cin >> m;
    while (m--)
    {
        cin >> s >> t >> ox >> oy >> r;
        dfs(s, 0);
        int tmp = f[t], cnt = 1;
        for (int i = 1; i <= n; ++i)
            cnt += f[i] > tmp;
        cout << (cnt <= r) << '\n';
    }
    return 0;
}