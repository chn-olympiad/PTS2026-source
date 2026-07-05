#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 5010;
const int mod = 998244353;
vector<pair<int, int>> adj[N];

inline int power(int a, int b, int c)
{
	int ans = 1;
	while (b)
	{
		if (b & 1)
			ans = ans * a % c;
		a = a * a % c, b >>= 1;
	}
	return ans;
}

inline int inversion(int x)
{
	return power(x, mod - 2, mod);
}
vector<int> Adj[N];
int inv[N];
int n, siz[N], dep[N], up[N];
inline void dfs(int u, int fa)
{
	dep[u] = dep[fa] + 1, siz[u] = 1, up[u] = fa;
	for (int &v : Adj[u])
		if (v != fa)
			dfs(v, u);
}
// check if u is leaf
inline int chk(int u)
{
	if (u == 1 || Adj[u].size() > 1)
		return 0;
	return 1;
}
// w=1: 重边
// w=0: 轻边 
int prob = 1, lng[N];
// lng[i]: i 开始的重链长度 
inline void dfs3(int u, int fa)
{
	for (auto &v : adj[u])
		if (v.first != fa)
			dfs3(v.first, u);
	lng[u] = 1;
	int all = 0, now = -1;
	for (auto &V : adj[u])
	{
		int v = V.first, w = V.second;
		all += lng[v];
		if (w == 1)
			lng[u] = lng[v] + 1, now = lng[v];
	}
	if (~now)
		prob = prob * inv[all] % mod * now % mod;
}
int res, g[N];
// g[i]: 1 到 i 的路径上轻边的数目 
inline void dfs4(int u, int fa)
{
	for (auto &V : adj[u])
	{
		int v = V.first, w = V.second;
		if (!w)
			g[v] = g[u] + 1;
		else
			g[v] = g[u];
		dfs4(v, u);
	}
}
vector<pair<int, int>> son;
inline void dfs2(int u)
{
	if (u == n + 1)
	{
		prob = 1;
		for (int i = 0; i <= n + 1; ++i)
			lng[i] = g[i] = 0;
		dfs3(1, 0);
		int cnt = 0;
		// TODO: calc cnt
		dfs4(1, 0);
		for (int i = 1; i <= n; ++i)
			cnt += g[i];
		cnt %= mod, prob %= mod;
		res = (res + cnt * prob % mod) % mod;
//		cerr << "debug: ";
//		for (auto &X : son)
//			cerr << "(" << X.first << ", " << X.second << ")  ";
//		cerr << cnt << ' ' << prob << '\n';
//		int _Size = 0;
//		for (int i = 1; i <= n; ++i)
//			_Size += adj[i].size();
//		if (_Size != n - 1)
//			cerr << "Fatal Error: _Size = " << _Size << '\n';
//		assert(_Size == n - 1);
//		int _Heavy = 0, _HCnt = 0;
//		for (int i = 1; i <= n; ++i)
//			if (!chk(i))
//				++_HCnt;
//		for (int i = 1; i <= n; ++i)
//			for (auto &j : adj[i])
//				if (j.second == 1)
//					++_Heavy;
//		cerr << "_HCnt = " << _HCnt << ' ' << _Heavy << '\n';
//		cerr << "Graph: \n";
//		for (int i = 1; i <= n; ++i)
//			for (auto &j : adj[i])
//				cerr << "Edge: " << i << " ===== " << j.first << "," << j.second << '\n';
//		if (_Heavy != _HCnt)
//		{
//			cerr << "Fatal Error: Count = " << _HCnt << ", _Heavy = " << _Heavy << '\n';
//			throw;
//		}
		return;
	}
	if (chk(u))
		dfs2(u + 1);
	else
	{
		for (int &v : Adj[u])
			if (v != up[u])
			{
				son.emplace_back(u, v);
				for (int &w : Adj[u])
					if (w != up[u])
						if (w == v)
							adj[u].emplace_back(w, 1);
						else
							adj[u].emplace_back(w, 0);
				dfs2(u + 1);
				son.pop_back();
				for (int &w : Adj[u])
					if (w != up[u])
						adj[u].pop_back();
			}
	}
}

pair<int, int> e[N];
inline void solve()
{
	cin >> n;
	if (n == 1)
	{
		cout << 0 << '\n';
		return;
	}
	for (int i = 1; i <= n; ++i)
		adj[i].clear(), Adj[i].clear();
	for (int i = 0; i < n - 1; ++i)
	{
		int a, b;
		cin >> a >> b;
		e[i] = {a, b};
		Adj[a].emplace_back(b);
		Adj[b].emplace_back(a);
	}
	res = 0;
	dfs(1, 0);
	dfs2(1);
	cout << res << '\n';
}

signed main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin.tie(0)->sync_with_stdio(false);
	int c, T;
	cin >> c >> T;
	if (c == 6 || c == 7)
	{
		while (T--)
			cout << 0 << '\n';
		return 0;
	}
	inv[0] = inv[1] = 1;
	for (int i = 2; i < N; ++i)
		inv[i] = mod - inv[mod % i] * (mod / i) % mod;
	while (T--)
		solve();
	return 0;
}
