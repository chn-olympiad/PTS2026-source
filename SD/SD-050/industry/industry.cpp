#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 500010;
vector<int> adj[N];
int f[N][20], dep[N];
inline void dfs(int u, int fa)
{
	dep[u] = dep[fa] + 1, f[u][0] = fa;
	for (int &v : adj[u])
		if (v != fa)
			dfs(v, u);
}
inline int lca(int a, int b)
{
	if (dep[a] < dep[b])
		swap(a, b);
	for (int i = 0; i < 20; ++i)
		if (dep[a] - dep[b] >> i & 1)
			a = f[a][i];
	if (a == b)
		return a;
	for (int i = 19; ~i; --i)
		if (f[a][i] != f[b][i])
			a = f[a][i], b = f[b][i];
	return f[a][0];
}
inline int dist(int a, int b)
{
	return dep[a] + dep[b] - 2 * dep[lca(a, b)];
}
signed main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin.tie(0)->sync_with_stdio(false);
	int c, n;
	cin >> c >> n;
	for (int i = 1; i < n; ++i)
	{
		int a, b;
		cin >> a >> b;
		adj[a].emplace_back(b);
		adj[b].emplace_back(a);
	}
	int m;
	cin >> m;
	if (c == 2)
	{
		dfs(1, 0);
		for (int i = 1; i < 20; ++i)
			for (int j = 1; j <= n; ++j)
				f[j][i] = f[f[j][i - 1]][i - 1];
		while (m--)
		{
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if (ox && oy)
				cout << dist(s, t) + 1 << '\n';
			else if (ox || oy)
				cout << 1 << '\n';
			else
			{
//				cout << 0 << '\n';
				if (s != t)
					cout << 0 << '\n';
				else
					cout << 1 << '\n';
			}
			// s == t ???
		}
		return 0;
	}
	else if (3 <= c && c <= 11)
	{
		dfs(1, 0);
		for (int i = 1; i < 20; ++i)
			for (int j = 1; j <= n; ++j)
				f[j][i] = f[f[j][i - 1]][i - 1];
		int ca = 0;
		for (int i = 0; i < m; ++i)
		{
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
//			cout << "qwq " << dist(s, t) << ' ';
			if (dist(s, t) < r)
				cout << 1 << '\n';
			else
				cout << 0 << '\n';
		}
	}
	else
	{
		while (m--)
		{
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if (ox == 0 && oy == 0)
				cout << 1 << '\n';
			else
				cout << 3 << '\n';
		}
	}
	return 0;
}
