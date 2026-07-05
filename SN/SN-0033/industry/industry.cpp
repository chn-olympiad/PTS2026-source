// SN-0033 ZhangJiaNing XiAnJiaoTongDaXueFuShuZhongXue
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
const int N = 100000;
vector<int> Tree[N + 17];
int Height[N + 17];
int Depth[N + 17];
int Dfn[N + 17];
int Deg[N + 17];
int Par[N + 17];
int tot;
namespace LCA
{
	int ST[17][N + 17];
	int Get(int u, int v) { return Dfn[u] <= Dfn[v] ? u : v; }
	void Init(int n)
	{
		for (int i = 1; 1 << i <= n; i++)
			for (int j = 1; j + (1 << i) <= n + 1; j++)
				ST[i][j] = Get(ST[i - 1][j], ST[i - 1][j + (1 << (i - 1))]);
	}
	int Lca(int u, int v)
	{
		if (u == v) return u;
		if (Dfn[u] > Dfn[v]) swap(u, v);
		int k = __lg(Dfn[v] - Dfn[u]);
		return Get(ST[k][Dfn[u] + 1], ST[k][Dfn[v] - (1 << k) + 1]);
	}
}
void DFS(int u, int p)
{
	using namespace LCA;
	Height[u] = 0;
	Dfn[u] = ++tot;
	Par[u] = ST[0][tot] = p;
	for (int v : Tree[u])
	{
		if (v == p) continue;
		Depth[v] = 1 + Depth[u];
		DFS(v, u);
		Height[u] = max(Height[u], 1 + Height[v]);
	}
}
int main()
{
	using namespace LCA;
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int c, n, q;
	cin >> c >> n;
	c = 2;
	for (int i = 1, u, v; i <= n - 1; i++)
	{
		cin >> u >> v;
		Tree[u].push_back(v);
		Tree[v].push_back(u);
		Deg[u]++, Deg[v]++;
	}
	DFS(1, 0);
	Init(n);
	cin >> q;
	if (c <= 1)
	{
		int root = 0;
		for (int i = 1; i <= n; i++)
			if (Deg[i] == n - 1)
			{
				root = i;
				break;
			}
		for (int i = 1, s, t, o1, o2, r; i <= q; i++)
		{
			cin >> s >> t >> o1 >> o2 >> r;
			if (s == root)
			{
				if (t == root)
					cout << "1\n";
				else
					cout << (r >= 2) + o1 + o2 + o1 * o2 * (r >= 2) << "\n";
			}
			else if (t == root)
				cout << (r >= 2) + o1 + o2 + o1 * o2 * (r >= 2) << "\n";
			else
				cout << (r >= 3) + o1 * (1 + (r >= 2)) + o2 * (1 + (r >= 2)) + o1 * o2 * (1 + 2 * (r >= 2) + (r >= 3)) << "\n";
		}
	}
	else if (c <= 2)
	{
		for (int i = 1, s, t, o1, o2, r; i <= q; i++)
		{
			cin >> s >> t >> o1 >> o2 >> r;
			if (o1 == 0)
			{
				if (o2 == 0)
					cout << (s == t) << "\n";
				else
					cout << "1\n";
			}
			else if (o2 == 0)
				cout << "1\n";
			else
				cout << Depth[s] + Depth[t] - 2 * Depth[Lca(s, t)] + 1 << "\n";
		}
	}
	return 0;
}
