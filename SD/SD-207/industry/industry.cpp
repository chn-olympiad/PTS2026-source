#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int N = 1E5 + 10;

int c, n, m;
vector<int> tree[N];

namespace test1 {
	void solve() {
		int rt;
		for (int i = 1; i <= n; i ++)
			if (tree[i].size() >= 2)
				rt = i;
		cin >> m;
		while (m -- ) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			
			vector<int> sx, sy;
			if (!ox) sx = {s};
			else {
				if (s == t) sx = {s};
				else if (tree[s].size() == 1 && tree[t].size() == 1) sx = {s, t, rt};
				else sx = {s, t};
			}
			if (!oy) sy = {t};
			else {
				if (s == t) sy = {s};
				else if (tree[s].size() == 1 && tree[t].size() == 1) sy = {s, t, rt};
				else sy = {s, t};
			}
			
			int res = 0;
			for (int x : sx)
				for (int y : sy) {
					if (tree[x].size() == 1) {
						if (x == y) res += r >= 1;
						else if (tree[y].size() == 1) res += r >= 3;
						else res += r >= 2;
					} else {
						if (tree[y].size() == 1) res += r >= 2;
						else res += r >= 1;
					}
				}
				
			cout << res << '\n';
		}
	}
}

namespace test2 {
	int dep[N], fa[N];
	void dfs(int u) {
		for (int v : tree[u]) {
			if (v == fa[u]) continue;
			dep[v] = dep[u] + 1;
			fa[v] = u, dfs(v);
		}
	}
	
	void solve() {
		cin >> m;
		dfs(1);
		
		while (m -- ) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			
			int u = s, v = t;
			vector<int> pid;
			while (u != v) {
				if (dep[u] < dep[v]) swap(u, v);
				pid.push_back(u), u = fa[u];
			}
			pid.push_back(u);
			assert(pid.size() <= 1000);
			if (ox && oy) cout << pid.size() << '\n';
			else {
				vector<int> sx, sy;
				if (ox) sx = pid;
				else sx = {s};
				if (oy) sy = pid;
				else sy = {t};
				int res = 0;
				for (int x : sx)
					for (int y : sy)
						if (x == y) res ++;
						
				cout << res << '\n';
			}
		}
	}
}

namespace test56 {
	int fa[N], rnk[15][15];
	vector<int> a[15];
	void dfs2(int u, int t) {
		for (int v : a[u])
			a[t].push_back(v + 1);
		for (int v : tree[u]) {
			if (v == fa[u]) continue;
			dfs2(v, t);
		}
	}
	void dfs1(int u) {
		for (int v : tree[u]) {
			if (v == fa[u]) continue;
			fa[v] = u, dfs1(v);
		}
		dfs2(u, u);
		if (!a[u].size()) a[u].push_back(0);
		sort(a[u].begin(), a[u].end(), greater<int>());
	}
	void solve() {
		for (int i = 1; i <= n; i ++) {
			for (int j = 1; j <= n; j ++)
				a[j].clear();
			fa[i] = 0, dfs1(i);
			for (int j = 1; j <= n; j ++)
				for (int k = 1; k <= n; k ++)
					rnk[i][j] += a[k] > a[j];
		}
		cin >> m;
		while (m -- ) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			
			if (rnk[s][t] + 1 <= r) cout << 1 << '\n';
			else cout << 0 << '\n';
		}
	}
}

int main() {
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);

	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);

	cin >> c >> n;
	
	for (int i = 1; i < n; i ++) {
		int u, v;
		cin >> u >> v;
		tree[u].push_back(v);
		tree[v].push_back(u);
	}
	
	if (c == 1) test1::solve();
	else if (c == 2) test2::solve();
	else if (c == 5 || c == 6) test56::solve();

	return 0;
}
