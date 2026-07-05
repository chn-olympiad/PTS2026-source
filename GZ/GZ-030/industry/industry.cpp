// GZ-030 云城中学 幸进尧
#include <bits/stdc++.h>
using namespace std;

namespace IO
{
	constexpr int S = 1 << 20;
	char b1[S], *p1, *p2;
	#define G (p1 == p2 && (p2 = (p1 = b1) + fread(b1, 1, S, stdin), p1 == p2) ? EOF : *p1 ++)
	
	int R()
	{
		int x = 0, c = G;
		while (!isdigit(c)) c = G;
		while (isdigit(c)) x = x * 10 + (c & 15), c = G;
		return x;
	}
}
using IO::R;

constexpr int N = 1e5 + 5;

int n;
vector <int> gra[N];

namespace sub1
{
	void solve()
	{
		int rt = 0;
		while (gra[rt].size() < n - 1) ++rt;
		
		int q = R();
		while (q --)
		{
			int s = R(), t = R(), ox = R(), oy = R(), r = R();
			int res = 0;
			if (s == t) ++res;
			else if ((s == rt) ^ (t == rt))
			{
				if (r >= 2) ++res;
				if (ox) ++res;
				if (oy) ++res;
				if (ox && oy) res += r >= 2;
			}
			else
			{
				if (r >= 3) ++res;
				if (ox) res += (r >= 2) + 1;
				if (oy) res += (r >= 2) + 1;
				if (ox && oy) res += (r >= 3) + 2 * (r >= 2) + 1;
			}
			printf("%d\n", res);
		}
	}
}

namespace sub2
{
	int par[N][20], dep[N];
	
	void dfs(int u, int f)
	{
		par[u][0] = f, dep[u] = dep[f] + 1;
		for (int i = 1; i < 20; i ++) par[u][i] = par[par[u][i - 1]][i - 1];
		for (int v : gra[u])
			if (v != f) dfs(v, u);
	}
	
	int lca(int u, int v)
	{
		if (dep[u] < dep[v]) swap(u, v);
		for (int i = 19; ~i; i --)
			if (dep[par[u][i]] >= dep[v]) u = par[u][i];
		if (u == v) return u;
		for (int i = 19; ~i; i --)
			if (par[u][i] != par[v][i]) u = par[u][i], v = par[v][i];
		return par[u][0];
	}
	
	void solve()
	{
		dfs(1, 0);
		int q = R();
		while (q --)
		{
			int s = R(), t = R(), ox = R(), oy = R(), r = R();
			int res = 0;
			if (!ox && !oy) res = s == t;
			else if (ox ^ oy) res = 1;
			else res = dep[s] + dep[t] - dep[lca(s, t)] * 2 + 1;
			printf("%d\n", res);
		}
	}
}

namespace sub3
{
//	constexpr int BASE1 = 131, MOD1 = 1e9 + 7;
//	constexpr int BASE2 = 133, MOD2 = 1e9 + 9;
//	
//	struct HASH
//	{
//		int v1, v2, p1, p2;
//		HASH(int _v1 = 0, int _v2 = 0, int _p1 = 1, int p2 = 1)
//			: v1(_v1), v2(_v2), p1(_p1), p2(_p2) {}
//		HASH operator+(const HASH &h) const
//			{return HASH((1ll * v1 * h.p1 + h.v1) % MOD1, 1ll * v2 * h.p2 + h.v2) % MOD2,
//							1ll * p1 * h.p1 % MOD, 1ll * p2 * h.p2 % MOD);}
//		bool operator==(const HASH &h) const
//			{return v1 == h.v1 && v2 == h.v2 && p1 == h.p1 && p2 == h.p2;}
//	}
//	
//	struct SUB
//	{
//		int u, v, len;
//		HASH hash;
//		vector <int> son;
//	}
//	sub[N << 1];
	
	void solve()
	{
		
	}
}

int main()
{
//	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	
	int c = R(); n = R();
	for (int i = 1; i < n; i ++)
	{
		int a = R(), b = R();
		gra[a].push_back(b);
		gra[b].push_back(a);
	}
	if (c == 1) sub1::solve();
	else if (c == 2) sub2::solve();
	else sub3::solve();
	
	return 0;
}
