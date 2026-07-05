#include <bits/stdc++.h>
using namespace std;
#define eb emplace_back
#define ep emplace
#define fi first
#define se second
#define lbd lower_bound
#define ubd upper_bound
#define all(a) (a).begin(), (a).end()
typedef long long ll; typedef pair<int, int> pii;
template <typename T, typename U> T ckmx(const T &x, U &y) { return x = max(x, (T)y); }
template <typename T, typename U> T ckmn(const T &x, U &y) { return x = min(x, (T)y); }

#define file(a) freopen(#a ".in", "r", stdin), freopen(#a ".out", "w", stdout)

const int N = 1e5 + 5;
int n, q;
vector<int> G[N];

namespace Solve1 { 
	void solve() {
		int R = 0;
		for(int i = 1; i <= n; i++) if((int)G[i].size() == n - 1) R = i;
		for(int i = 1, u, v, o1, o2, r; i <= q; i++) {
			cin >> u >> v >> o1 >> o2 >> r;
			vector<int> P, X, Y;
			if(u == R || v == R) { P.eb(u); if(u != v) P.eb(v); }
			else if(u == v) P.eb(u);
			else P.eb(R), P.eb(u), P.eb(v);
			if(o1) X = P; else X.eb(u);
			if(o2) Y = P; else Y.eb(v);
			int cnt = 0;
			for(int x : X) for(int y : Y) {
				int res = x == y ? 1 : x == R ? 2 - (y == R) : y == R ? 2 : 3;
				if(res <= r) cnt++;
			} cout << cnt << '\n';
		}
	}
} 

namespace Solve2 {
	static const int LG = 18;
	int tim, dfn[N], mi[LG][N], dep[N];
	void dfs(int u, int fa) {
		mi[0][dfn[u] = ++tim] = fa, dep[u] = dep[fa] + 1;
		for(int v : G[u]) if(v != fa) dfs(v, u);
	}
	#define chs(u, v) (dfn[u] < dfn[v] ? (u) : (v))
	int lca(int u, int v) {
		if(u == v) return u;
		if((u = dfn[u]) > (v = dfn[v])) swap(u, v);
		int p = __lg(v - u++);
		return chs(mi[p][u], mi[p][v - (1 << p) + 1]);
	}
	
	void solve() {
		dfs(1, 0);
		for(int i = 1; i <= __lg(n); i++) for(int j = 1; j + (1 << i) - 1 <= n; j++)
			mi[i][j] = chs(mi[i - 1][j], mi[i - 1][j + (1 << i - 1)]);
		for(int i = 1, u, v, o1, o2, r; i <= q; i++) {
			cin >> u >> v >> o1 >> o2 >> r;
			if(!o1 && !o2) cout << (u == v) << '\n';
			else if(!o1 || !o2) cout << 1 << '\n';
			else cout << dep[u] + dep[v] - 2 * dep[lca(u, v)] + 1 << '\n';
		}
	}
}

int main() {
	file(industry);
	ios::sync_with_stdio(false), cin.tie(0), cout.tie(0);
	int Sub; cin >> Sub >> n;
	for(int i = 1, u, v; i < n; i++) cin >> u >> v, G[u].eb(v), G[v].eb(u);
	cin >> q;
	if(Sub == 1) Solve1::solve();
	else if(Sub == 2) Solve2::solve();
	return 0;	
}
