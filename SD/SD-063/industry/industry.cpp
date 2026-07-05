#include <iostream>
#include <vector>
using namespace std;
namespace SOLVE1 {
	const int N = 1e5 + 10;
	int cnt[N];
	inline void solve() {
		int n, ct = 1;
		cin >> n;
		for (int i = 1; i < n; i++) {
			int u, v;
			cin >> u >> v;
			cnt[u]++, cnt[v]++;
			if (cnt[u] > 1) ct = u;
			if (cnt[v] > 1) ct = v;
		}
		int q;
		cin >> q;
		while (q--) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			
			if (s == t) {
				cout << 1 << endl;
				continue;
			}
			if (ox + oy == 0) {
				if (t == ct || s == ct) cout << (r >= 2) << endl;
				else cout << (r >= 3) << endl;
			} else if (ox + oy == 1) {
				if (s == ct) cout << (r >= 2 ? 2 : 1) << endl;
				else if (t == ct) {
					if (r >= 2) cout << 2 << endl;
					else cout << 1 << endl;
				}
				else cout << min(r, 3) << endl;
			} else {
				if (s == ct || t == ct) cout << min(r, 2) * 2 << endl;
				else {
					if (r == 1) cout << 3 << endl;
					else if (r == 2) cout << 7 << endl;
					else cout << 9 << endl;
				}
			}
		}
	}
}
namespace SOLVE2 {
	const int N = 1e5 + 10;
	int fa[N][20], dep[N];
	inline void Init(int n) {
		for (int j = 1; j < 20; j++) {
			for (int i = 1; i <= n; i++) fa[i][j] = fa[fa[i][j - 1]][j - 1];
		}
	}
	inline int LCA(int x, int y) {
		if (dep[x] < dep[y]) swap(x, y);
		for (int i = 19; i >= 0; i--) if (dep[fa[x][i]] >= dep[y]) x = fa[x][i];
		if (x == y) return x;
		for (int i = 19; i >= 0; i--) if (fa[x][i] != fa[y][i]) x = fa[x][i], y = fa[y][i];
		return fa[x][0];
	}
	vector<int> e[N];
	inline void dfs(int u, int f) {
		fa[u][0] = f;
		dep[u] = dep[f] + 1;
		for (auto v : e[u]) {
			if (v == f) continue;
			dfs(v, u);
		}
	}
	inline void solve() {
		int n;
		cin >> n;
		for (int i = 1; i < n; i++) {
			int u, v;
			cin >> u >> v;
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs(1, 0);
		Init(n);
		int q;
		cin >> q;
		while (q--) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if (ox + oy == 0) cout << (s == t) << endl;
			else if (ox + oy == 1) cout << 1 << endl;
			else {
				int l = LCA(s, t);
				cout << -2 * dep[l] + dep[s] + dep[t] + 1 << endl;
			}
		}
	}
}
int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	int c;
	cin >> c;
	if (c == 1) SOLVE1::solve();
	if (c == 2) SOLVE2::solve();
	
}
