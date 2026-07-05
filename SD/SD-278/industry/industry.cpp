#include <iostream>
#include <vector>
using namespace std;
const int NN = 2010;
const int N = 1e5 + 10;
int c, n, m;
vector<int> g[N];
vector<int> lea;
int fa[N], dp[N], h[N];
int a[NN][NN];
void dfs (int u, int f, int rt)
{
	fa[u] = f, dp[u] = dp[f] + 1;
	if (g[u].size() == 1) lea.push_back(u), a[rt][u] = 1, h[u] = 0;
	for (auto v:g[u])
		if (v != f) 
		{
			dfs (v, u, rt);
			if (h[v] == 0) h[u] += g[u].size() - 1;
			else h[u] += h[v];
		}
}
int bijiao (vector<int> a, vector<int> b)
{
	for (int i = 0; i < min(a.size(), b.size()); i++)
	{
		if (a[i] > b[i]) return 1;
		else if (a[i] < b[i]) return -1; 
	}
	if (a.size() == b.size()) return 0; 
	if (a.size() > b.size()) return 1;
	return -1;
}
bool f[N];
int main()
{
	ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
	freopen ("industry.in", "r", stdin);
	freopen ("industry.out", "w", stdout);
	cin >> c >> n;
	for (int i = 1; i <= n - 1; i++)
	{
		int u, v;
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin >> m;
	vector<int> x, y;
	if (c == 2)
	{
		while (m--)
		{
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if (ox)
		}
	}
	if (3 <= c && c <= 11)
//	if (1)
	{
		
		while (m--)
		{
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if (ox == 0)
				x.push_back(s);
			if (oy == 0)
				y.push_back(t);
			lea.clear();
//			if (!f[s])
				dfs (s, 0, s), f[s] = 1;
			for (int i = 1; i <= n; i++)
			{
				for (auto v:lea)
				{
					a[s][i] += dp[v] - dp[i];
				}
			}
			int ans = 1;
			for (int i = 1; i <= n; i++)
			{
//				cout << h[i];
				if (h[i] > h[t]) ans ++;
			} 
			
			if (ans <= r) cout << "1\n";
			else cout << "0\n";
			for (int i = 1; i <= n; i++) h[i] = 0;
		}
	}
	return 0;
}


