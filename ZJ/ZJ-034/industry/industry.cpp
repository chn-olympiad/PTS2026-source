#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector < int >;
using pii = pair < int, int >;
#define pb push_back
#define sz(x) ((int)(x).size())
#define all(x) (x).begin(), (x).end()
#define qio() cin.tie(0) -> sync_with_stdio(0)
#define L(i, l, r) for (int i = l; i <= (int)(r); i++)
#define R(i, r, l) for (int i = r; i >= (int)(l); i--)

void FileIO() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
}

int testid;
const int N = 1e5 + 5;

int n, m;
vi G[N];

namespace test56 {
	string str[N];
	void dfs(int u, int f) {
		vector < string > pool;
		for (auto v : G[u]) if (v != f) {
			dfs(v, u);
			pool.pb(str[v]);
		}
		sort(all(pool), greater < string >());
		str[u] = "1";
		for (auto x : pool) str[u] += x;
		str[u] += '0';
	}
	int solve(int s, int t, int r) {
		dfs(s, 0);
		int rnk = 1;
		L(i, 1, n) rnk += str[i] > str[t];
		return rnk <= r;
	}
}

const int LG = 17;
int dep[N], fa[N];
namespace LCA {
	int dfn[N], dfc, rmq[LG][N];
	int get(int x, int y) {
		return dfn[x] < dfn[y] ? x : y;
	}
	void dfs(int u, int f) {
		dep[u] = dep[f] + 1;
		fa[u] = f;
		rmq[0][dfn[u] = ++dfc] = f;
		for (auto v : G[u]) if (v != f) {
			dfs(v, u);
		}
	}
	void init() {
		dfs(1, 0);
		L(i, 1, LG - 1) L(j, 1, n - (1 << i) + 1) {
			rmq[i][j] = get(rmq[i - 1][j], rmq[i - 1][j + (1 << (i - 1))]);
		}
	}
	int lca(int x, int y) {
		if (x == y) return x;
		if ((x = dfn[x]) > (y = dfn[y])) swap(x, y);
		int w = __lg(y - x++);
		return get(rmq[w][x], rmq[w][y - (1 << w) + 1]);
	}
}
int dist(int x, int y) {
	int lc = LCA::lca(x, y);
	return dep[x] + dep[y] - dep[lc] - dep[fa[lc]];
}

namespace N2000 {
	string str[N];
	vector < array < int, 3 > > Q[N];
	int Ans[N];
	void dfs(int u, int f) {
		vector < string > pool;
		for (auto v : G[u]) if (v != f) {
			dfs(v, u);
			pool.pb(str[v]);
		}
		sort(all(pool), greater < string >());
		str[u] = "1";
		for (auto x : pool) str[u] += x;
		str[u] += '0';
	}
	void Dfs(int u, int f) {
		string o = str[u]; {
			vector < string > pool;
			for (auto v : G[u]) {
				pool.pb(str[v]);
			}
			sort(all(pool), greater < string >());
			str[u] = "1";
			for (auto x : pool) str[u] += x;
			str[u] += '0';
		}
		for (auto [v, r, id] : Q[u]) {
			int rnk = 1;
			L(i, 1, n) rnk += str[i] > str[v];
			Ans[id] = rnk <= r;
		}
		for (auto v : G[u]) if (v != f) {
			vector < string > pool;
			for (auto w : G[u]) if (w != v && w != f) {
				pool.pb(str[w]);
			}
			sort(all(pool), greater < string >());
			str[u] = "1";
			for (auto x : pool) str[u] += x;
			str[u] += '0';
			Dfs(v, u);
		}
		str[u] = o;
	}
	void solve() {
		L(i, 1, m) {
			int s, t, o0, o1, r;
			cin >> s >> t >> o0 >> o1 >> r;
			Q[s].pb({t, r, i});
		}
		dfs(1, 0);
		Dfs(1, 0);
		L(i, 1, m) cout << Ans[i] << '\n';
	}
}

int main() {
	FileIO();
	qio(), cin >> testid >> n;
	L(i, 1, n - 1) {
		int u, v;
		cin >> u >> v;
		G[u].pb(v);
		G[v].pb(u);
	}
	cin >> m;
	LCA::init();
	int core = -1;
	L(i, 1, n) {
		if (sz(G[i]) == n - 1) {
			core = i;
			break;
		}
	}
//	if (testid >= 7 && testid <= 8) {
//		N2000::solve();
//		return 0;
//	}
	for (int s, t, o0, o1, r; m--; ) {
		cin >> s >> t >> o0 >> o1 >> r;
		if (testid <= 8 && testid >= 5) {
			cout << test56::solve(s, t, r) << '\n';
			continue;
		} else if (r == 1) {
			if (o0 && o1) cout << dist(s, t) << '\n';
			else if (o0 + o1 == 1) cout << 1 << '\n';
			else cout << (s == t) << '\n';
		} else if (testid == 1) {
			if (s == t) cout << "1\n";
			else if (s == core && t != core) {
				if (!o0 && !o1) cout << (r >= 2) << '\n';
				if (!o0 && o1) cout << 1 + (r >= 2) << '\n';
				if (o0 && !o1) cout << (r >= 2) + 1 << '\n';
				if (o0 && o1) cout << 1 + 1 + (r >= 2) + (r >= 2) << '\n';
			} else if (s != core && t == core) {
				if (!o0 && !o1) cout << (r >= 2) << '\n';
				else if (!o0 && o1) cout << 1 + (r >= 2) << '\n';
				else if (o0 && !o1) cout << 1 + (r >= 2) << '\n';
				else cout << 1 + 1 + (r >= 2) + (r >= 2) << '\n';
			} else {
				if (!o0 && !o1) cout << (r >= 3) << '\n';
				else if (!o0 && o1) cout << 1 + (r >= 2) + (r >= 3) << '\n';
				else if (o0 && !o1) cout << 1 + (r >= 2) + (r >= 3) << '\n';
				else {
					int ans = 1 + 2 * (r >= 2);
					ans += 2 * (1 + (r >= 2) + (r >= 3));
					cout << ans << '\n';
				}
			}
		} else {
			cout << test56::solve(s, t, r) << '\n';
		}
	}
	return 0;
}
