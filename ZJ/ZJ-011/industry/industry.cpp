#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5, M = 19;

int n, m;

int nxt[N << 1], to[N << 1], hd[N], edc;
void adde(int x, int y) {
	++edc;
	nxt[edc] = hd[x];
	to[edc] = y;
	hd[x] = edc;
}

int d[N];

namespace case1 {
	int rt;
	int chk(int u, int v, int r) {
		if (u == v) {
			return 1;
		}
		if (u == rt || v == rt) {
			return (r >= 2);
		}
		return (r >= 3);
	}
	void solve() {
		rt = max_element(d + 1, d + n + 1) - d;
		for (int i = 1; i <= m; ++i) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			vector<int> X, Y;
			if (ox) {
				X.push_back(s);
				if (s != t) {
					X.push_back(t);
					if (s != rt && t != rt) {
						X.push_back(rt);	
					}
				}
			}
			else {
				X.push_back(s);
			}
			if (oy) {
				Y.push_back(s);
				if (s != t) {
					Y.push_back(t);
					if (s != rt && t != rt) {
						Y.push_back(rt);	
					}
				}
			}
			else {
				Y.push_back(t);
			}
			int res = 0;
			for (int x : X) {
				for (int y : Y) {
					res += chk(x, y, r);
				}
			}
			cout << res << '\n';
		}
	}
}

namespace case2 {
	int st[M][N], dfc, dfn[N], idfn[N], dep[N];
	void dfs(int u, int fa) {
		idfn[dfn[u] = ++dfc] = u;
		st[0][dfc] = dfn[fa];
		dep[dfc] = dep[dfn[fa]] + 1;
		for (int i = hd[u]; i; i = nxt[i]) {
			int v = to[i];
			if (v == fa) {
				continue;
			}
			dfs(v, u);
		}
	}
	void init() {
		dfs(1, 0);
		for (int i = 1; i < M; ++i) {
			for (int j = 1; j + (1 << i) - 1 <= n; ++j) {
				st[i][j] = min(st[i - 1][j], st[i - 1][j + (1 << (i - 1))]);
			}
		}
	}
	int lca(int u, int v) {
		if (u == v) {
			return u;
		}
		if (u > v) {
			swap(u, v);
		}
		int t = 31 - __builtin_clz(v - u++);
		return min(st[t][u], st[t][v - (1 << t) + 1]);
	}
	void solve() {
		init();
		for (int i = 1; i <= m; ++i) {
			int s, t, ox, oy, r;
			cin >> s >> t >> ox >> oy >> r;
			s = dfn[s], t = dfn[t];
			if (!ox && !oy) {
				cout << (s == t) << '\n';
			}
			else if (!ox || !oy) {
				cout << 1 << '\n';
			}
			else {
				cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << '\n';
			}
		}
	}
}

signed main() {
	assert(freopen("industry.in", "r", stdin));
	assert(freopen("industry.out", "w", stdout));

	cin.tie(0), cout.tie(0);
	ios::sync_with_stdio(0);

	int c;
	cin >> c;
	cin >> n;
	for (int i = 1, x, y; i < n; ++i) {
		cin >> x >> y;
		adde(x, y);
		adde(y, x);
		++d[x], ++d[y];
	}
	cin >> m;
	if (*max_element(d + 1, d + n + 1) == n - 1) {
		case1::solve();
	}
	else {
		case2::solve();
	}
	return 0;
}
