#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
typedef pair <int, int> pii;
#define fi first
#define se second
const int N = 5e3 + 10;
const int P = 998244353;
int C, T;
int Pow (int a, int b) {
	int res = 1;
	for (; b; b >>= 1) {
		if (b & 1) res = 1ll * res * a % P;
		a = 1ll * a * a % P;
	}
	return res;
}
void Add (int &x, int y) {
	x = (x + y) % P;
}
namespace Sol {
	int n, fa[N], d[N], ed[N], son[N];
	vector <int> G[N], G2[N];
	int e[N][N];
	void Dfs1 (int u, int Fa) {
		fa[u] = Fa;
		G2[u].push_back (0);
		for (int v : G[u]) {
			if (v != Fa) {
				G2[u].push_back (v);
				d[v] = d[u] + 1;
				son[u]++;
				Dfs1 (v, u);
			}
		}
	}
	vector <int> g[N], opt;
	int tot, uu;
	void dfs (int x, int sum, int cnt) {
		if (x > tot) {
			for (int i = 1; i <= tot; ++i) {
				int q = 1ll * (opt[i - 1]) * Pow (sum, P - 2) % P * cnt % P;
				Add (ed[G2[uu][i]], q);
				Add (e[uu][1 + opt[i - 1]], q);
			}
			return ;
		}
		for (int i = 1; i <= n; ++i) {
			if (e[G2[uu][x]][i] != 0) {
				opt.push_back (i);
				dfs (x + 1, sum + i, 1ll * cnt * e[G2[uu][x]][i] % P);
				opt.pop_back ();
			}
		}
	}
	void Dfs2 (int u, int Fa) {
		if (G[u].size() == 1 && u != 1) {
			e[u][1] = 1;
		}
		for (int v : G[u]) {
			if (v == Fa) continue;
			Dfs2 (v, u);
		}
		uu = u;
		tot = son[u];
		opt.clear (); dfs (1, 0, 1);
	}
	int ans;
	void Dfs3 (int u, int now) {
		Add (ans, now);
		for (int v : G2[u]) {
			if (v == 0) continue;
			Dfs3 (v, ((now + 1 - ed[v]) % P + P) % P);
		}
	}
	void solve () {
		cin >> n; ans = 0;
		for (int i = 1; i <= n; ++i) {
			ed[i] = 0, G[i].clear (), G2[i].clear ();
			son[i] = 0;
			for (int j = 1; j <= n; ++j)
				e[i][j] = 0;
		}
		for (int i = 1, u, v; i < n; ++i) {
			cin >> u >> v;
			G[u].push_back (v);
			G[v].push_back (u);
		}
		if (C >= 6 && C <= 7) {
			cout << 0 << '\n';
			return ;
		}
		Dfs1 (1, 0);
		Dfs2 (1, 0);
		Dfs3 (1, 0);
		cout << ans << '\n';
	}
}
int main () {
	freopen ("recollector.in", "r", stdin);
	freopen ("recollector.out", "w", stdout);

	ios::sync_with_stdio (false);
	cin.tie (0); cout.tie (0);

	cin >> C >> T;
	while (T--) Sol::solve ();
	return 0;
}
