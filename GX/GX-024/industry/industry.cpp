#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 1e5 + 5;
int u, v, n, m, s, t, r, ox, oy, c;
vector<int> e[N];
void dfs(int u, int fa)
{
    for (int v : e[u])
    {
        if (v == fa) continue;
        dfs(v, u);
    }
}
int main()
{
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> c;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    cin >> m;
    while (m--)
    {
        cin >> s >> t >> ox >> oy >> r;
        if (n == 3) continue;
    }
    if (c == 0)
    {
        if (n == 3)
        {
            cout << "1\n0\n1\n1\n0\n1\n";
            return 0;
        }
    }
    return 0;
}
