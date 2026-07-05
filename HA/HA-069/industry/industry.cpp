// CHECK IO!!!!!!!
// CHECK IO!!!!!!!
// CHECK IO!!!!!!!

#include <bits/stdc++.h>

using namespace std;

ifstream fin("industry.in");
ofstream fout("industry.out");
#define cin fin
#define cout fout

const int N = 1e5 + 10;

int c, n;
vector<int> adj[N];

int fa[N], dep[N];
void dfs(int x)
{
    for (int y : adj[x])
    {
        if (y == fa[x]) continue;
        fa[y] = x, dep[y] = dep[x] + 1, dfs(y);
    }
}

signed main()
{
    cin >> c >> n;
    for (int i = 1, u, v; i <= n - 1; i++) cin >> u >> v, adj[u].push_back(v), adj[v].push_back(u);
    int q; cin >> q;
    if (c == 1)
    {
        int rt = 0;
        for (int i = 1; i <= n; i++)
            if (adj[i].size() == n - 1) rt = i;
        while (q--)
        {
            int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
            vector<int> px, py, path;
            if (s == t) path = {s};
            else if (s == rt) path = {s, t};
            else if (t == rt) path = {s, t};
            else path = {s, rt, t};
            if (ox) px = path;
            else px = {s};
            if (oy) py = path;
            else py = {t};
            int ans = 0;
            for (int a : px)
                for (int b : py)
                {
                    if (a == rt)
                    {
                        if (b == a) ans += (1 <= r);
                        else ans += (2 <= r);
                    }
                    else
                    {
                        if (b == a) ans += (1 <= r);
                        else if (b == adj[a][0]) ans += (2 <= r);
                        else ans += (3 <= r);
                    }
                }
            cout << ans << '\n';
        }
    }
    else if (c == 0 || c == 2)
    {
        dfs(1);
        while (q--)
        {
            int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
            if (ox && oy)
            {
                int a = s, b = t, c = 0;
                if (dep[a] < dep[b]) swap(a, b);
                while (dep[a] > dep[b]) a = fa[a], c++;
                while (a != b) a = fa[a], b = fa[b], c += 2;
                cout << c + 1 << '\n';
            }
            else if (!ox && !oy)
            {
                cout << (s == t) << '\n';
            }
            else
            {
                cout << "1\n";
            }
        }
    }
}
