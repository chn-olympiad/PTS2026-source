#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e5 + 5;
int n, m, mx[N], o[N]; vector <int> g[N]; int val[2005][2005];
struct A { int x, o; } a[N];
void dfs(int u, int fa) {
	mx[u] = 0;
	for (int v : g[u]) if (v != fa) dfs(v, u), mx[u] = max(mx[u], mx[v] + 1);
}
namespace S {
	int dep[N], f[N][20];
	void dfs(int u, int fa) {
		dep[u] = dep[f[u][0] = fa] + 1;
		for (int i = 1; i <= 19; i++) f[u][i] = f[f[u][i - 1]][i - 1];
		for (int v : g[u]) if (v != fa) dfs(v, u);
	}
	int lca(int x, int y) {
		if (dep[x] < dep[y]) swap(x, y);
		while (dep[x] > dep[y]) x = f[x][__lg(dep[x] - dep[y])];
		if (x == y) return x;
		for (int i = 19; i >= 0; i--) if (f[x][i] != f[y][i]) x = f[x][i], y = f[y][i];
		return f[x][0];
	}
	int dis(int x, int y) {
		return dep[x] + dep[y] - 2 * dep[lca(x, y)];
	}
}

signed main() {
	freopen("industry.in", "r", stdin); freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(false); cin.tie(nullptr);
	int _; cin >> _ >> n;
	for (int i = 1, x, y; i < n; i++) {
		cin >> x >> y;
		g[x].push_back(y); g[y].push_back(x);
	}
	if (_ == 2) {
		S::dfs(1, 0);
		cin >> m;
		for (int a, b, c, d, e; m--; ){
			cin >> a >> b >> c >> d >> e;
			if (c == 1 && d == 1) cout << S::dis(a, b) + 1 << '\n';
			else if (c == 1 || d == 1) cout << "1\n";
			else cout << (a == b) << '\n';
		}
	}
	else {
		for (int i = 1; i <= n; i++) {
			dfs(i, 0);
			for (int i = 1; i <= n; i++) a[i] = {mx[i], i};
			sort(a + 1, a + n + 1, [](A x, A y) { return x.x > y.x; });
			int now = 0;
			for (int j = 1; j <= n; j++) {
				if (a[j].x != a[j - 1].x) now = j;
				val[i][a[j].o] = now;
			}
//			for (int j = 1; j <= n; j++) cout << i << ' ' << j << ' ' << val[i][j] << '\n';
		}
		cin >> m;
		for (int a, b, c, d, e; m--; ) {
			cin >> a >> b >> c >> d >> e;
			cout << (val[a][b] <= e) << '\n';
		}
	}
	return 0;
}
/*
5
6
4 2
6 3
3 4
5 1
1 3
0
*/
