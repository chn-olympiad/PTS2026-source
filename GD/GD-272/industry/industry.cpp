#include <bits/stdc++.h>
using namespace std;

signed main()
{
#ifndef QWQ
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
#endif
    cin.tie(0)->sync_with_stdio(0);

    int c, n;
    cin >> c >> n;
    vector<vector<int>> g(n + 1);
    for (int i = 1, u, v; i < n; ++i)
    {
        cin >> u >> v, g[u].push_back(v), g[v].push_back(u);
    }
    vector<vector<int>> ans(n + 1, vector<int>(n + 1));
    for (int rt = 1; rt <= n; ++rt)
    {
        vector<vector<string>> f(n + 1);
        auto dfs = [&](auto &&dfs, int u, int ft) -> void
        {
            for (int v : g[u])
            {
                if (v != ft)
                {
                    dfs(dfs, v, u);
                    vector<string> g;
                    g.reserve(f[u].size() + f[v].size());
                    merge(f[u].begin(), f[u].end(), f[v].begin(), f[v].end(), back_inserter(g), greater<>());
                    f[u].swap(g);
                }
            }
            int siz = f[u].size();
            if (siz == 0)
            {
                f[u].push_back("1");
                return;
            }
            string all = "3";
            for (int i = 0; i < siz; ++i)
            {
                all += f[u][i];
            }
            all += '2';
            f[u].insert(f[u].begin(), all);
        };
        dfs(dfs, rt, 0);
        vector<vector<string>> b(f.begin() + 1, f.end());
        sort(b.begin(), b.end());
        for (int i = 1; i <= n; ++i)
        {
            ans[rt][i] = b.end() - upper_bound(b.begin(), b.end(), f[i]) + 1;
            // cerr << ans[rt][i] << " \n"[i == n];
        }
    }

    int q;
    cin >> q;
    for (int i = 0, s, t, ox, oy, r; i < q; ++i)
    {
        cin >> s >> t >> ox >> oy >> r;
        cout << (ans[s][t] <= r) << '\n';
    }

    return 0;
}