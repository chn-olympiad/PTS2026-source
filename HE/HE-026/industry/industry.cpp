#include <bits/stdc++.h>
#define _for(i,a,b) for (int i = a; i <= b; ++i)
#define for_(i,a,b) for (int i = a; i >= b; --i)
typedef unsigned long long ull;
typedef long double ldb;
typedef long long ll;
typedef double db;
typedef std::pair <int, int> pii;
typedef std::pair <ll, ll> pll;
const int N = 1e5 + 10, _N = 2010;
namespace IO {
	int rnt () {
		int x = 0, w = 1; char c = getchar ();
		while (!isdigit (c)) { if (c == '-') w = -1; c = getchar (); }
		while (isdigit (c)) x = x * 10 + (c - '0'), c = getchar ();
		return x * w;
	}
}
namespace SOLVE {
	using namespace IO;
	int ID, n, q, R;
	std::vector <int> G[N];
	int dep[N], fa[N][20];
	int tot, dfn[N][2];
	void DFS (int u) {
		dep[u] = dep[fa[u][0]] + 1;
		_for (k, 1, 19)
			fa[u][k] = fa[fa[u][k - 1]][k - 1];
		for (auto v : G[u]) if (v != fa[u][0])
			fa[v][0] = u, DFS (v);
		return;
	}
	ull F[N];
	int vis[_N][_N];
	std::vector <ull> f[N];
	ull Rand (ull x) {
		x ^= (x << 17);
		x |= (x >> 5);
		x ^= (x << 13);
		return x;
	}
	bool comp (int u, int v) {
		if (dfn[u][0] < dfn[v][0] && dfn[v][1] <= dfn[u][1]) return 1;
		if (dfn[v][0] < dfn[u][0] && dfn[u][1] <= dfn[v][1]) return 0;
		if (vis[u][v] != -1) return vis[u][v];
		int p = 0, q = 0;
		while (p < G[u].size () && q < G[v].size ()) {
			if (G[u][p] == fa[u][0]) ++p;
			if (G[v][q] == fa[v][0]) ++q;
			if (p == G[u].size () || q == G[v].size ()) break;
			if (F[G[u][p]] != F[G[v][q]])
				return vis[u][v] = comp (G[u][p], G[v][q]);
			++p, ++q;
		}
		return vis[u][v] = (G[u].size () > G[v].size ());
	}
	void DFS2 (int u) {
		dfn[u][0] = ++tot, dfn[u][1] = n;
		F[u] = 0, f[u].clear (), f[u].emplace_back (1);
		for (auto v : G[u]) if (v != fa[u][0])
			fa[v][0] = u, DFS2 (v), f[u].emplace_back (F[v]);
		dfn[u][1] = tot;
		std::sort (f[u].begin (), f[u].end ()); int p = 0;
		while (p < f[u].size ()) F[u] ^= Rand (f[u][p] + p), ++p;
		std::sort (G[u].begin (), G[u].end (), comp);
		return;
	}
	int LCA (int u, int v) {
		if (dep[u] < dep[v]) std::swap (u, v);
		for_ (k, 19, 0) if (dep[fa[u][k]] >= dep[v]) u = fa[u][k];
		for_ (k, 19, 0) if (fa[u][k] != fa[v][k]) u = fa[u][k], v = fa[v][k];
		return (u == v) ? u : fa[u][0];
	}
	void Main () {
		ID = rnt (), n = rnt ();
		_for (i, 1, n - 1) {
			int u = rnt (), v = rnt ();
			G[u].emplace_back (v);
			G[v].emplace_back (u);
		}
		q =	rnt ();
		R = -1;
		_for (i, 1, n) if (G[i].size () == n - 1)
			R = i;
		if (R != -1) {
			_for (i, 1, q) {
				int s = rnt (), t = rnt (), ox = rnt (), oy = rnt (), r = rnt ();
				std::set <int> S ({ s }), T ({ t });
				if (ox && s != t) S.insert (t), S.insert (R);
				if (oy && s != t) T.insert (s), T.insert (R);
				int ans = 0;
				for (auto p : S) for (auto q : T) {
					if (p == q) 
						ans += (r >= 1);
					else {
						if (p == R)
							ans += (r >= 2);
						else {
							if (q == R)
								ans += (r >= 2);
							else
								ans += (r > 2);
						}
					}
				}
				printf ("%d\n", ans);
			}
			return;
		}
		memset (vis, -1, sizeof (vis));
		DFS (1);
		_for (i, 1, q) {
			int s = rnt (), t = rnt (), ox = rnt (), oy = rnt (), r = rnt ();
			int ans = 0;
			if (r == 1) {
				if (!ox && !oy)
					ans = (s == t);
				else if (ox && oy)
					ans = dep[s] + dep[t] - dep[LCA (s, t)] * 2 + 1;
				else
					ans = 1;
			}
			else {
				tot = 0, fa[s][0] = 0, DFS2 (s);
				int cnt = 0;
				_for (u, 1, n)
					cnt += comp (u, t);
				ans = (cnt < r);
			}
			printf ("%d\n", ans);
		}
		return;
	}
}
int main () {
	freopen ("industry.in", "r", stdin);
	freopen ("industry.out", "w", stdout);
	SOLVE::Main ();
	return 0;
}