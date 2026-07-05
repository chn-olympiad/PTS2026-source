#include <bits/stdc++.h>
auto ckmin = [](auto& lhs, const auto& rhs) {
	return rhs < lhs ? lhs = rhs, true : false;
};
auto ckmax = [](auto& lhs, const auto& rhs) {
	return lhs < rhs ? lhs = rhs, true : false;
};
auto binarySearch = [](auto lo, auto up, auto&& pred) {
	lo--, up++;
	while (lo + 1 < up) {
		auto mid = (lo + up) >> 1;
		(pred(mid) ? up : lo) = mid;
	}
	return up;
};
#define F(i, j, k) for (int i = (j); i <= (k); i++)
#define DF(i, j, k) for (int i = (j); i >= (k); i--)
#define fir(i, j, k) for (int i = (j); i < (k); i++)
#define all(x) begin(x), end(x)
#define all1(x) begin(x) + 1, end(x)
#define Range(x, l, r) begin(x) + l, begin(x) + r + 1
#define MP(...) make_pair(__VA_ARGS__)
#define sz(x) int(x.size())
using namespace std;
using i64 = long long;
using u64 = unsigned long long;
using uint = unsigned;
using lf = double;
using i128 = __int128_t;
using u128 = unsigned __int128_t;
using pii = pair<int, int>;
using vi = vector<int>;
#define vla vector
#define pb emplace_back
template <typename T1, typename T2>
ostream& operator << (ostream& os, pair<T1, T2> a) {
	return os << "(" << a.first << ", " << a.second << ")";
}
template <typename T>
ostream& operator << (ostream& os, vla<T> a) {
	os << "{";
	fir (i, 0, sz(a)) {
		os << (i == 0 ? "" : ", ");
		os << a[i];
	}
	return os << "}";
}
#ifdef LOCAL
void debugg(auto&& ... x) {
	int tot = 0;
	((cerr << (tot++ ? ", " : "") << x), ...);
}
#define debug(...) cerr << "#" << __LINE__ << ": {", debugg(#__VA_ARGS__), cerr << "} = {", debugg(__VA_ARGS__), cerr << "}\n"
#else
#define debug(...) void(0)
#endif

constexpr int MAXN = 1e5 + 10;
vi adj[MAXN];
int st[18][MAXN], dfn[MAXN], dfn_tot, fa0[MAXN], dep[MAXN];
int Min(int x, int y) {
	return dfn[x] < dfn[y] ? x : y;
}
int lca(int x, int y) {
	if (x == y) return x;
	tie(x, y) = minmax(dfn[x], dfn[y]);
	int d = __lg(y - x++);
	return Min(st[d][x], st[d][y - (1 << d) + 1]);
}
void dfs0(int u) {
	dep[u] = dep[fa0[u]] + 1;
	dfn[u] = ++dfn_tot;
	st[0][dfn_tot] = fa0[u];
	for (int v : adj[u]) {
		if (v == fa0[u]) continue;
		fa0[v] = u;
		dfs0(v);
	}
}
int dis(int x, int y) {
	return dep[x] + dep[y] - 2 * dep[lca(x, y)] + 1;
}
vi get_path(int x, int y) {
	int o = lca(x, y);
	vi h;
	while (x != o) {
		h.pb(x);
		x = fa0[x];
	}
	h.pb(o);
	int cur_sz = sz(h);
	while (y != o) {
		h.pb(y);
		y = fa0[y];
	}
	reverse(h.begin() + cur_sz, h.end());
	return h;
}
int test_id, n, Q;
namespace bf {
constexpr int MAXN = 2000 + 10;
vi son[MAXN];
int rk[MAXN][MAXN];
int dep[MAXN], ord[MAXN], mx_dep[MAXN];
void dfs(int u, int fa) {
	dep[u] = dep[fa] + 1;
	mx_dep[u] = 1;
	son[u].clear();
	for (int v : adj[u]) {
		if (v != fa) son[u].pb(v);
	}
	for (int v : son[u]) {
		dfs(v, u);
		ckmax(mx_dep[u], mx_dep[v] + 1);
	}
}
void solve(int rt) {
	dfs(rt, 0);
	iota(Range(ord, 1, n), 1);
	sort(Range(ord, 1, n), [&](auto& l, auto& r) {
		return mx_dep[l] < mx_dep[r];
	});
	F (i, 1, n) {
		int j = i;
		while (j <= n && mx_dep[ord[j]] == mx_dep[ord[i]]) j++;
		F (_, i, j - 1) { int p = ord[_];
			for (auto& v : son[p]) v = rk[rt][v];
			sort(all(son[p]), greater<>());
		}
		sort(Range(ord, i, j - 1), [&](int x, int y) {
			return son[x] < son[y];
		});
		F (_, i, j - 1) {
			int k = _;
			while (k <= j - 1 && son[ord[_]] == son[ord[k]]) k++;
			F (t, _, k - 1) { int p = ord[t];
				debug(p);
				rk[rt][p] = k - 1;
			}
		}
		debug("");
		i = j - 1;
		// [i, j - 1]
	}
}
void solve() {
	F (rt, 1, n) {
		solve(rt);
	}
	// F (rt, 1, n) {
	// 	F (i, 1, n) {
	// 		cerr << n - rk[rt][i] + 1 << " \n"[i == n];
	// 	}
	// }
	while (Q--) {
		int s, t, ox, oy, qr; cin >> s >> t >> ox >> oy >> qr;
		vi L, R;
		if (ox) L = get_path(s, t);
		else L = {s};
		if (oy) R = get_path(s, t);
		else R = {t};
		int ans = 0;
		for (int x : L) for (int y : R) {
			if (n - rk[x][y] + 1 <= qr) ans++;
		}
		// debug(L, R);
		cout << ans << "\n";
		// exit(0);
	}	
}
}
namespace A {
	int deg[MAXN];
	void solve() {
		F (u, 1, n) {
			for (int v : adj[u]) {
				deg[v]++;
				deg[u]++;
			}
		}
		int rt = max_element(all(deg)) - deg;
		auto f = [&](int x, int y) {
			if (x == rt) {
				return 1 + (y != rt);
			}
			if (y == x) return 1;
			else if (y == rt) return 2;
			else return 3;
		};
		while (Q--) {
			int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
			vi L, R;
			if (ox) {
				if (s == t) L = {s};
				else if (s == rt || t == rt) L = {s ^ t ^ rt, rt};
				else L = {s, t, rt};
			} else L = {s};
			if (oy) {
				if (s == t) R = {s};
				else if (s == rt || t == rt) R = {s ^ t ^ rt, rt};
				else R = {s, t, rt};	
			} else R = {t};
			int ans = 0;
			for (int x : L) for (int y : R) {
				if (f(x, y) <= r) ans++;
			}
			cout << ans << "\n";
		}
	}
}
namespace task2 {
	void solve() {
		while (Q--) {
			int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
			#ifdef LOCAL
				assert(r == 1);
			#endif
			if (!ox && !oy) {
				cout << (s == t) << "\n";
			} else if (ox + oy == 1) {
				cout << "1\n";
			} else {
				cout << dis(s, t) << "\n";
			}
		}
	}
}
namespace task3 {
	int sz[MAXN];
	int mx_dep[MAXN];
	vla<pair<vi, int>> qwq[MAXN];
	pair<vi, int> mx[MAXN];
	void get_sz(int u, int fa) {
		sz[u] = 1;
		mx_dep[u] = 1;
		for (int v : adj[u]) {
			if (v == fa) continue;
			get_sz(v, u);
			sz[u] += sz[v];
			ckmax(mx_dep[u], mx_dep[v] + 1);
		}
	}
	void dfs2(int u, int fa, int other_mx_dep) {
		vi pre(sz(adj[u]), -1), suf(sz(adj[u]), -1);
		fir (i, 0, sz(adj[u])) {
			if (adj[u][i] != fa) {
				pre[i] = suf[i] = mx_dep[adj[u][i]];
			}
		}
		fir (i, 1, sz(adj[u])) {
			ckmax(pre[i], pre[i - 1]);
		}
		DF (i, sz(adj[u]) - 2, 0) {
			ckmax(suf[i], suf[i + 1]);
		}
		int i = -1;
		for (int v : adj[u]) {
			i++;
			if (v == fa) {
				qwq[u].pb(vi{mx_dep[v]}, sz[v]);
				ckmax(mx[v], MP(vi{mx_dep[v]}, sz[v]));
			} else {
				vi tmp;
				if (i != 0) tmp.pb(pre[i - 1]);
				if (i != sz(adj[u]) - 1) tmp.pb(suf[i + 1]);
				tmp.pb(other_mx_dep);
				sort(all(tmp), greater<>());
				// int tmp = -5;
				// if (i != 0) ckmax(tmp, pre[i - 1]);
				// if (i != sz(adj[u]) - 1) ckmax(tmp, suf[i + 1]);
				// ckmax(tmp, other_mx_dep);
				qwq[u].push_back(MP(tmp, n - sz[v]));
				ckmax(mx[v], MP(tmp, n - sz[v]));
				dfs2(v, u, tmp.front() + 1);
			}
		}
	}
	void solve() {
		F (i, 1, n) {
			sort(all(adj[i]));
		}
		get_sz(1, 0);
		dfs2(1, 0, -1);
		while (Q--) {
			int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
			#ifdef LOCAL
				assert(r == 2);
				assert(!ox && !oy);
			#endif
			if (s == t) {
				cout << "1\n";
			} else {
				auto it = lower_bound(all(adj[t]), s);
				if (it == adj[t].end() || *it != s) {
					cout << "0\n";
				} else {
					int p = it - adj[t].begin();
					if (qwq[t][p] == mx[s]) {
						cout << "1\n";
					} else {
						cout << "0\n";
					}
				}
			}
		}
	}
}
int main() {
	freopen("industry.in", "r", stdin); freopen("industry.out", "w", stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> test_id;
	cin >> n;
	F (i, 1, n - 1) {
		int u, v; cin >> u >> v;
		adj[u].pb(v);
		adj[v].pb(u);
	}
	cin >> Q;
	dfs0(1);
	F (i, 1, __lg(n)) F (j, 1, n - (1 << i) + 1) {
		st[i][j] = Min(st[i - 1][j], st[i - 1][j + (1 << (i - 1))]);
	}
	if (test_id == 1) {
		A::solve(); return 0;
	}
	if (test_id == 2) {
		task2::solve(); return 0;
	}
	if (test_id == 3 || test_id == 4) {
		task3::solve(); return 0;
	}
	bf::solve();
	return 0;
}