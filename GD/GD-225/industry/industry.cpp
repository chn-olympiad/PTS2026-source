#include <bits/stdc++.h>
using namespace std;

const int N = 100000, B = 20;

int _c, n, m;
vector<int> e[N + 10], g[N + 10];
int fa[N + 10], rk[N + 10], f[N + 10], deg[N + 10];
int ord[N + 10], dep[N + 10], fa2[B + 1][N + 10];

void dfs1(int l, int u) {
	fa[u] = l;
	for (int v : e[u]) {
		if (v == l) continue;
		dfs1(u, v); ++deg[u], g[u].push_back(v);
	}
}

void dfs2(int l, int u) {
	fa[u] = l, fa2[0][u] = l;
	for (int i = 1; i <= B; ++i) fa2[i][u] = fa2[i - 1][fa2[i - 1][u]];
	for (int v : e[u]) {
		if (v == l) continue;
		dep[v] = dep[u] + 1;
		dfs2(u, v); ++deg[u], g[u].push_back(v);
	}
}

int LCA(int u, int v) {
	if (dep[u] < dep[v]) swap(u, v);
	for (int i = B; i >= 0; --i) {
		if (dep[fa2[i][u]] >= dep[v]) u = fa2[i][u];
	}
	if (u == v) return u;
	for (int i = B; i >= 0; --i) {
		if (fa2[i][u] != fa2[i][v]) u = fa2[i][u], v = fa2[i][v];
	}
	return fa2[0][u];
}

int cmp(vector<int> &u, vector<int> &v) {
	int len = min(u.size(), v.size());
	for (int i = 0; i < len; ++i) {
		if (rk[u[i]] != rk[v[i]]) return rk[u[i]] > rk[v[i]] ? 1 : -1;
	}
	if (u.size() == v.size()) return 0;
	return u.size() < v.size() ? 1 : -1;
}

bool sort_cmp(int u, int v) {
	return rk[u] < rk[v];
}

struct heap_cmp {
	bool operator()(int u, int v) {
		return cmp(g[u], g[v]) < 0;
	}
};
priority_queue<int, vector<int>, heap_cmp> heap;

int cmp2(int u1, int l, int u2) {
	int p = 0, q = 0;
	while (true) {
		while (p < (int)e[u1].size()) {
			if (e[u1][p] != l) break;
			else ++p;
		}
		while (q < (int)g[u2].size()) ++q;
		if (p > (int)e[u1].size() && q > (int)e[u2].size()) return 0;
		if (p > (int)e[u1].size()) return -1;
		if (q > (int)e[u2].size()) return 1;
		int res = cmp2(e[u1][p], u1, e[u2][q]);
		if (res != 0) return res;
		++p, ++q;
	}
}

int main() {
	freopen("industry10.in", "r", stdin); freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	cin >> _c >> n;
	for (int i = 1; i < n; ++i) {
		int u, v; cin >> u >> v;
		e[u].push_back(v); e[v].push_back(u);
	}
	cin >> m;
	if (_c == 1) {
		int pos;
		for (int i = 1; i <= n; ++i) {
			if ((int)e[i].size() == n - 1) pos = i;
		}
		while (m--) {
			int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
			vector<int> st, ed; int ans = 0;
			if (s == t) ox = oy = 0;
			if (!ox) st.push_back(s);
			else {
				st.push_back(s);
				if (s != pos) st.push_back(pos);
				if (t != pos) st.push_back(t);
			}
			if (!oy) ed.push_back(t);
			else {
				ed.push_back(t);
				if (t != pos) ed.push_back(pos);
				if (s != pos) ed.push_back(s);
			}
			// cout << s << ' ' << t << ' ' << ox << ' ' << oy << ' ' << pos << ' ';
			for (int x : st) {
				for (int y : ed) {
					// cout << "check " << x << ' ' << y << ' ';
					if (x == y) {
						++ans; continue;
					}
					if (x == pos || y == pos) ans += (r >= 2 ? 1 : 0);
					else ans += (r >= 3 ? 1 : 0);
				}
			}
			cout << ans << '\n';
		}
		return 0;
	}
	if (_c == 2) {
		dfs2(0, 1);
		while (m--) {
			int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
			if (s == t) {
				cout << 1 << '\n'; continue;
			}
			if (!ox && !oy) cout << 0 << '\n';
			else if (ox && oy) cout << dep[s] + dep[t] - 2 * dep[LCA(s, t)] + 1 << '\n';
			else cout << 1 << '\n';
		}
		return 0;
	}
	if (_c <= 8 && n <= 2000 && m <= 2000) {
		for (int _ = 1; _ <= m; ++_) {
			int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
			for (int i = 1; i <= n; ++i) g[i].clear();
			dfs1(0, s);
			for (int i = 1; i <= n; ++i) {
				if (!deg[i]) heap.push(i);
			}
			int lst = 0, cnt = n;
			for (int i = n; i >= 1; --i) {
				int u = heap.top(); heap.pop(); ord[cnt--] = u;
				if (lst && cmp(g[u], g[lst]) == 0) rk[u] = rk[lst];
				else rk[u] = i;
				// cout << u << ' ' << rk[u] << '\n'; 
				if (!fa[u]) continue;
				lst = u, --deg[fa[u]];
				if (!deg[fa[u]]) {
					sort(g[fa[u]].begin(), g[fa[u]].end(), sort_cmp);
					heap.push(fa[u]); 
				}
			}
			f[ord[1]] = 1;
			for (int i = 1; i < n; ++i) {
				if (cmp(g[ord[i]], g[ord[i + 1]]) == 0) f[ord[i + 1]] = f[ord[i]];
				else f[ord[i + 1]] = i + 1;
			}			
			if (f[t] <= r) cout << 1 << '\n';
			else cout << 0 << '\n';
		}
		return 0;
	}
	if (3 <= _c && _c <= 4) {
		for (int i = 1; i <= n; ++i) g[i].clear();
		dfs1(0, 1); dfs2(0, 1);
		for (int i = 1; i <= n; ++i) {
			if (!deg[i]) heap.push(i);
		}
		int lst = 0, cnt = n;
		for (int i = n; i >= 1; --i) {
			int u = heap.top(); heap.pop(); ord[cnt--] = u;
			if (lst && cmp(g[u], g[lst]) == 0) rk[u] = rk[lst];
			else rk[u] = i;
				// cout << u << ' ' << rk[u] << '\n'; 
			if (!fa[u]) continue;
			lst = u, --deg[fa[u]];
			if (!deg[fa[u]]) {
				sort(g[fa[u]].begin(), g[fa[u]].end(), sort_cmp);
				heap.push(fa[u]); 
			}
		}
		f[ord[1]] = 1;
		for (int i = 1; i < n; ++i) {
			if (cmp(g[ord[i]], g[ord[i + 1]]) == 0) f[ord[i + 1]] = f[ord[i]];
			else f[ord[i + 1]] = i + 1;
		}
		while (m--) {
			int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
			if (s == t) {
				cout << 1 << '\n'; continue;
			}
			if (s == 1) {
				if (f[t] <= 2) cout << 1 << '\n';
				else cout << 0 << '\n';
				continue;
			}
			if (fa[s] == t) {
				if (g[s].empty()) cout << 1 << '\n';
				else if (cmp2(fa[s], s, g[s][0]) >= 0) cout << 1 << '\n';
				else cout << 0 << '\n';
				continue;
			}
			if (LCA(s, t) != s) cout << 0 << '\n';
			else {
				if (f[t] <= 2) cout << 1 << '\n';
				else cout << 0 << '\n';
			}
		}
	}
	while (m--) cout << 0 << '\n';
//	for (int i = 1; i <= m; ++i) {
//		int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
//		ask[s].push_back({t, ox, oy, r, i});
//	}
//	dfs2(1);
//	for (int i = 1; i <= m; ++i) cout << ans[i] << '\n';
	return 0;
}

/*
5
3
1 2
2 3
1
3 1 0 0 2
*/

/*
1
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

/*
5
10
8 9
4 5
2 9
10 3
7 6
4 9
4 3
1 6
10 7
1
4 9 0 0 2
*/
