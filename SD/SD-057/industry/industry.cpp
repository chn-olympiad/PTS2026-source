#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 10;
vector<int> g[N], gg[30][30];
int dep[N], f[21][N];
inline void init(int x, int fa)
{
	dep[x] = dep[fa] + 1, f[0][x] = fa;
	for (int i = 1; i <= 20; i++) f[i][x] = f[i - 1][f[i - 1][x]];
	for (int y : g[x]) if (y ^ fa) init(y, x);
}
inline int LCA(int x, int y)
{
	if (dep[x] < dep[y]) swap(x, y);
	for (int i = 20; i >= 0; i--) if (dep[f[i][x]] >= dep[y]) x = f[i][x];
	if (x == y) return x;
	for (int i = 20; i >= 0; i--) if (f[i][x] ^ f[i][y]) x = f[i][x], y = f[i][y];
	return f[0][x];
}
inline int dist(int x, int y) { return dep[x] + dep[y] - dep[LCA(x, y)] * 2; }
inline void solver1()
{
	int n;
	cin >> n;
	for (int i = 1; i < n; i++)
	{
		int u, v;
		cin >> u >> v, g[u].emplace_back(v), g[v].emplace_back(u);
	}
	init(1, 0);
	int q;
	cin >> q;
	while (q--)
	{
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		if (ox && oy) cout << dist(s, t) + 1 << "\n";
		else if (ox || oy) cout << 1 << "\n";
		else cout << (s == t) << "\n";
	}
}
int deg[N], cent = 1;
inline bool check(int x, int y, int r)
{
	if (x == y) return true;
	if (x == cent) return r >= 2;
	if (y == cent) return r >= 2;
	return r >= 3;
}
inline void solveA()
{
	int n;
	cin >> n;
	for (int i = 1; i < n; i++) 
	{
		int u, v;
		cin >> u >> v, g[u].emplace_back(v), g[v].emplace_back(u), deg[u]++, deg[v]++;
	}
	for (int i = 1; i <= n; i++) 
		if (deg[i] > 1)
		{
			cent = i;
			break;
		}
	int q;
	cin >> q;
	vector<int> temp;
	while (q--)
	{
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		int ans = 0;
		temp.clear();
		if (s == t) temp.emplace_back(s);
		else if (s == cent || t == cent) temp.emplace_back(s), temp.emplace_back(t);
		else temp.emplace_back(s), temp.emplace_back(cent), temp.emplace_back(t);
		if (ox && oy)
			for (int i : temp) for (int j : temp) ans += check(i, j, r);
		else if (ox) for (int i : temp) ans += check(i, t, r);
		else if (oy) for (int j : temp) ans += check(s, j, r);
		else ans = check(s, t, r);
		cout << ans << "\n";
	}
}
int rem[30][30][30], root;
inline int comp(int x, int y)
{
	if (x == y) return 0;
	if (rem[root][x][y] != 0x3f3f3f3f) return rem[root][x][y];
	if (!gg[root][x].size())
	{
		if (!gg[root][y].size() == 1) 
		{
			rem[root][x][y] = 0, rem[root][y][x] = 0;
			return 0;
		}
		rem[root][x][y] = -1, rem[root][y][x] = 1;
		return -1;
	}
	if (!gg[root][y].size()) 
	{
		rem[root][x][y] = 1, rem[root][y][x] = -1;
		return 1;
	 } 
	sort(gg[root][x].begin(), gg[root][x].end(), [](int A, int B) { return comp(A, B) >= 0; });
	sort(gg[root][y].begin(), gg[root][y].end(), [](int A, int B) { return comp(A, B) >= 0; });
	for (int i = 0; i < min(gg[root][x].size(), gg[root][y].size()); i++)
	{
		int a = gg[root][x][i], b = gg[root][y][i];
		int t = comp(a, b);
		if (t != 0) 
		{
			rem[root][x][y] = t, rem[root][y][x] = -t;
			return t;
		}
	}
	if (gg[root][x].size() > gg[root][y].size()) 
	{
		rem[root][x][y] = 1, rem[root][y][x] = -1;
		return 1;
	}
	if (gg[root][x].size() == gg[root][y].size())
	{
		rem[root][x][y] = 0, rem[root][y][x] = 0;
		return 0;
	}
	rem[root][x][y] = -1, rem[root][y][x] = 1;
	return -1;
}
inline void predo(int x, int fa) { for (int y : g[x]) if (y ^ fa) gg[root][x].emplace_back(y), predo(y, x); }
inline void solve()
{
	int n;
	cin >> n;
	memset(rem, 0x3f, sizeof(rem));
	for (int i = 1; i < n; i++)
	{
		int u, v;
		cin >> u >> v, g[u].emplace_back(v), g[v].emplace_back(u);
	}
	for (root = 1; root <= n; root++) predo(root, 0);
//	root = 2, cout << comp(1, 2) << "!!!!\n";
	int q;
	cin >> q;
	while (q--)
	{
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		int rank = 1;
		root = s;
		for (int i = 1; i <= n; i++) if (i != t) rank += comp(i, t) > 0;
//		cout << rank << "\n";
		cout << (rank <= r) << "\n";
	}
//	for (root = 1; root <= n; root++) for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) cout << root << " " << i << " " << j << " " << comp(i, j) << "\n";
}
int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c;
	cin >> c;
	if (c == 2) solver1();
	else if (c == 1) solveA();
	else solve();
	return 0;
}
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2
*/
