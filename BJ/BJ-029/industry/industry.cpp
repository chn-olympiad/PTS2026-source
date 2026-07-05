#include <bits/stdc++.h>
using namespace std;

const int N = (int)1e5 + 5;

int subid, n, m, eof, fa[N], h[N], pos[N], f[2005][2005];
vector<int> e[N], id[N];

void dfs(int u) {
	h[u] = 1;
	for (int v : e[u]) {
		if (v == fa[u]) {
			continue;
		}
		fa[v] = u;
		dfs(v);
		h[u] = max(h[u], h[v] + 1);
	}
	id[h[u]].emplace_back(u);
}

int nd, sz[N], top[N], dep[N], dfn[N];

void dfs2(int u) {
	sz[u] = 1;
	for (int v : e[u]) {
		if (v == fa[u]) {
			continue;
		}
		dep[v] = dep[u] + 1;
		fa[v] = u;
		dfs2(v);
		sz[u] += sz[v];
	}
}

void hld(int u, int t) {
	dfn[u] = ++nd;
	top[u] = t;
	int hs = -1;
	for (int v : e[u]) {
		if (v == fa[u]) {
			continue;
		}
		if (hs == -1 || sz[v] > sz[hs]) {
			hs = v;
		}
	}
	if (hs != -1) {
		hld(hs, t);
	}
	for (int v : e[u]) {
		if (v == fa[u] || v == hs) {
			continue;
		}
		hld(v, v);
	}
}

int LCA(int x, int y) {
	while (top[x] != top[y]) {
		if (dfn[x] < dfn[y]) {
			swap(x, y);
		}
		x = fa[top[x]];
	}
	return dfn[x] <= dfn[y] ? x : y;
}

int tot, tb, ti, a[N], b[N], rk[N], sa[N], cnt[N], ork[N], ni[N], lg[N], ht[N], st[18][N];

int qmn(int l, int r) {
	int k = lg[r - l + 1];
	return min(st[k][l], st[k][r - (1 << k) + 1]);
}

int LCP(int x, int y) {
	int l = rk[x], r = rk[y];
	if (l > r) {
		swap(l, r);
	}
	return qmn(l + 1, r);
}

void SA() {
	int m = eof;
	for (int i = 1; i <= m; i++) {
		cnt[i] = 0;
	}
	for (int i = 1; i <= tot; i++) {
		cnt[a[i]]++;
	}
	for (int i = 1; i <= m; i++) {
		cnt[i] += cnt[i - 1];
	}
	for (int i = 1; i <= tot; i++) {
		sa[cnt[a[i]]--] = i;
	}
	m = 0;
	for (int i = 1; i <= tot; i++) {
		if (i == 1 || a[sa[i]] != a[sa[i - 1]]) {
			m++;
		}
		rk[sa[i]] = m;
	}
	// cerr << "a\n";
	// for (int i = 1; i <= tot; i++) {
	// 	cerr << a[i] << ' ';
	// }
	// cerr << '\n';
	for (int w = 1; m != tot; w <<= 1) {
		assert(w <= tot);
		for (int i = 1; i <= m; i++) {
			cnt[i] = 0;
		}
		for (int i = 1; i <= tot; i++) {
			cnt[rk[i]]++;
		}
		for (int i = 1; i <= m; i++) {
			cnt[i] += cnt[i - 1];
		}
		ti = 0;
		for (int i = tot; i >= 1; i--) {
			if (sa[i] > w) {
				ni[++ti] = sa[i] - w;
			}
		}
		for (int i = tot - w + 1; i <= tot; i++) {
			ni[++ti] = i;
		}
		for (int x = 1; x <= tot; x++) {
			int i = ni[x];
			sa[cnt[rk[i]]--] = i;
		}
		for (int i = 1; i <= tot; i++) {
			ork[i] = rk[i];
		}
		m = 0;
		for (int i = 1; i <= tot; i++) {
			if (i == 1 || ork[sa[i]] != ork[sa[i - 1]] || ork[sa[i] + w] != ork[sa[i - 1] + w]) {
				m++;
			}
			rk[sa[i]] = m;
		}
		// cerr << "w " << w << '\n';
		// for (int i = 1; i <= tot; i++) {
		// 	cerr << rk[i] << ' ';
		// }
		// cerr << '\n';
	}
	for (int i = 1, k = 0; i <= tot; i++) {
		if (k) {
			k--;
		}
		if (rk[i] == 1) {
			continue;
		}
		int j = sa[rk[i] - 1];
		while (i + k <= tot && j + k <= tot && a[i + k] == a[j + k]) {
			k++;
		}
		ht[rk[i]] = k;
	}
	for (int i = 2; i <= tot; i++) {
		st[0][i] = ht[i];
	}
	for (int j = 1; 1 << j <= tot - 1; j++) {
		for (int i = 2; i + (1 << j) - 1 <= tot; i++) {
			st[j][i] = min(st[j - 1][i], st[j - 1][i + (1 << j - 1)]);
		}
	}
}

int cs[N];

bool cmp2(int i, int j) {
	int si = pos[i], sj = pos[j];
	int len = LCP(si, sj);
	if (len == min(cs[i], cs[j])) {
		return cs[i] > cs[j];
	}
	return a[si + len] < a[sj + len];
}

int chk(int rt, int s, int t, int r) {
	if (s == t) {
		return 1 <= r;
	} else if (s == rt) {
		return 2 <= r;
	} else if (t == rt) {
		return 2 <= r;
	} else {
		return 3 <= r;
	}
}

int main() {
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	n = 1e5;
	for (int i = 2; i <= n; i++) {
		lg[i] = lg[i >> 1] + 1;
	}
	cin >> subid >> n;
	for (int i = 1; i < n; i++) {
		int u, v;
		cin >> u >> v;
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
	if (subid >= 5 && subid <= 8) {
		for (int rt = 1; rt <= n; rt++) {
			for (int i = 1; i <= n; i++) {
				id[i].clear();
			}
			fa[rt] = 0;
			dfs(rt);
			int sr = n;
			for (int i = 1; i <= n; i++) {
				if (!id[i].size()) {
					break;
				}
				sr -= id[i].size();
				if (i == 1) {
					for (int u : id[i]) {
						f[rt][u] = sr + 1;
					}
					continue;
				}
				tot = 0;
				eof = n + 1;
				for (int u : id[i]) {
					pos[u] = tot + 1;
					tb = 0;
					for (int v : e[u]) {
						if (v == fa[u]) {
							continue;
						}
						b[++tb] = f[rt][v];
					}
					cs[u] = tb;
					sort(b + 1, b + tb + 1);
					for (int j = 1; j <= tb; j++) {
						a[++tot] = b[j];
					}
					a[++tot] = eof++;
				}
				SA();
				sort(id[i].begin(), id[i].end(), cmp2);
				for (int x = 0; x < id[i].size(); x++) {
					int u = id[i][x];
					if (x == 0 || cmp2(id[i][x - 1], u)) {
						f[rt][u] = sr + x + 1;
					} else {
						f[rt][u] = f[rt][id[i][x - 1]];
					}
				}
			}
		}
		cin >> m;
		for (int i = 1; i <= m; i++) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if (ox == 0 && oy == 0) {
				cout << (f[s][t] <= r) << '\n';
			}
		}
		return 0;
	}
	if (subid == 1) {
		int rt = -1;
		for (int i = 1; i <= n; i++) {
			if (e[i].size() == n - 1) {
				rt = i;
				break;
			}
		}
		cin >> m;
		for (int i = 1; i <= m; i++) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			int ans = 0;
			vector<int> X, Y;
			if (!ox) {
				X = {s};
			} else {
				if (s == t) {
					X = {s};
				} else if (s == rt || t == rt) {
					X = {s, t};
				} else {
					X = {s, t, rt};
				}
			}
			if (!oy) {
				Y = {t};
			} else {
				if (s == t) {
					Y = {s};
				} else if (s == rt || t == rt) {
					Y = {s, t};
				} else {
					Y = {s, t, rt};
				}
			}
			for (int i : X) {
				for (int j : Y) {
					ans += chk(rt, i, j, r);
				}
			}
			cout << ans << '\n';
		}
	}
	if (subid == 2) {
		dfs2(1);
		hld(1, 1);
		cin >> m;
		for (int i = 1; i <= m; i++) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			if (ox && oy) {
				int u = LCA(s, t);
				cout << dep[s] + dep[t] - 2 * dep[u] + 1 << '\n';
			} else if (!ox && !oy) {
				cout << (s == t) << '\n';
			} else {
				cout << "1\n";
			}
		}
		return 0;
	}

	return 0;
}